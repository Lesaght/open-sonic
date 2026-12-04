#include "Render.h"
#include "Menu.h"
#include "SDL_timer.h"

#include "../VDP.h"

#include <stdio.h>
#include <string.h>

//Render compile options
//#define DISPLAY_PADDING //Displays the internal VDP padding

#ifdef DISPLAY_PADDING
	#define TEXTURE_WIDTH  (SCREEN_WIDTH  + (VDP_INTERNAL_PAD * 2))
	#define TEXTURE_HEIGHT SCREEN_HEIGHT
#else
	#define TEXTURE_WIDTH  SCREEN_WIDTH
	#define TEXTURE_HEIGHT SCREEN_HEIGHT
#endif

//Icon
static uint8_t icon_data[] = {
	#include "Resource/Icon.h"
};

//Window and renderer
static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
static SDL_Texture *texture = NULL;

//Render state
static int vsync;

ScreenLayout screen_layout;

static void UpdateLayout(void)
{
	int w, h;
	if (SDL_GetRendererOutputSize(renderer, &w, &h) || w <= 0 || h <= 0) return;
	float scale = SDL_min((float)w / TEXTURE_WIDTH, (float)h / TEXTURE_HEIGHT);
	SDL_RenderSetScale(renderer, scale, scale);
	screen_layout.width = w / scale;
	screen_layout.height = h / scale;
	float edges[4] = {0};
#ifdef __IPHONEOS__
	extern void UIKit_SafeFractions(SDL_Window *, float[4]);
	UIKit_SafeFractions(window, edges);
#endif
	float width = screen_layout.width, height = screen_layout.height;
	screen_layout.safe = (SDL_FRect){edges[0]*width, edges[1]*height,
		(1-edges[0]-edges[2])*width, (1-edges[1]-edges[3])*height};
}

//Backend render interface
int Render_Init(const MD_Header *header)
{
	// Match the native game aspect ratio at startup.
	int win_w = TEXTURE_WIDTH * SCREEN_SCALE;
	int win_h = TEXTURE_HEIGHT * SCREEN_SCALE;
	Uint32 flags = SDL_WINDOW_HIDDEN | SDL_WINDOW_ALLOW_HIGHDPI;
#if SCP_TOUCH_UI
	flags |= SDL_WINDOW_FULLSCREEN_DESKTOP;
	SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
#else
	flags |= SDL_WINDOW_RESIZABLE;
#endif
	if ((window = SDL_CreateWindow(header->title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, win_w, win_h, flags)) == NULL)
	{
		printf("Render_Init: %s\n", SDL_GetError());
		return -1;
	}
	
	//Load icon
	SDL_Surface *icon_surface;
	if ((icon_surface = SDL_CreateRGBSurfaceWithFormatFrom((void*)icon_data, 16, 16, 24, 16*3, SDL_PIXELFORMAT_RGB24)) == NULL)
	{
		printf("Render_Init: %s\n", SDL_GetError());
	}
	else
	{
		SDL_SetWindowIcon(window, icon_surface);
		SDL_FreeSurface(icon_surface);
	}
	
	//Show window now that the icon's been loaded
	SDL_ShowWindow(window);
	
	//Check if VSync should be used
	SDL_DisplayMode display_mode = {0};
	SDL_GetWindowDisplayMode(window, &display_mode);
	if (display_mode.refresh_rate > 0 && (display_mode.refresh_rate % 60) == 0)
		vsync = display_mode.refresh_rate / 60;
	else
		vsync = 0;
	
	//Create renderer
	if ((renderer = SDL_CreateRenderer(window, -1, vsync ? SDL_RENDERER_PRESENTVSYNC : 0)) == NULL)
	{
		printf("Render_Init: %s\n", SDL_GetError());
		return -1;
	}
	UpdateLayout();
	Menu_LoadSettings();
	
	//Create screen texture
	if ((texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, TEXTURE_WIDTH, TEXTURE_HEIGHT)) == NULL)
	{
		printf("Render_Init: %s\n", SDL_GetError());
		return -1;
	}
	
	SDL_SetTextureScaleMode(texture, SDL_ScaleModeNearest);
	return 0;
}

void Render_Quit()
{
	//Destroy screen texture
	if (texture != NULL)
		SDL_DestroyTexture(texture);
	
	//Destroy window and renderer
	if (renderer != NULL)
		SDL_DestroyRenderer(renderer);
	if (window != NULL)
		SDL_DestroyWindow(window);
}

//This takes in the internal VDP screen buffer positioned after the padding
void Render_Screen(const uint32_t *screen)
{
	//Framerate limiter (when VSync is unavailable)
	if (!vsync)
	{
		static const unsigned int delays[3] = {17, 16, 17};
		static unsigned int counter;
		
		static uint32_t time_prev;
		const uint32_t time_now = SDL_GetTicks();
		const uint32_t time_next = time_prev + delays[counter % 3];
		
		if (time_now >= time_prev + 100)
		{
			time_prev = time_now;
		}
		else
		{
			if (time_now < time_next)
				SDL_Delay(time_next - time_now);
			time_prev += delays[counter % 3];
		}
		
		counter++;
	}
	
	//Lock screen texture
	uint8_t *to;
	int pitch;
	if (SDL_LockTexture(texture, NULL, (void**)&to, &pitch) != 0) return;
	
	//Copy screen
	#ifdef DISPLAY_PADDING
		screen -= VDP_INTERNAL_PAD;
	#endif
	for (size_t i = 0; i < TEXTURE_HEIGHT; i++)
	{
		memcpy(to, screen, TEXTURE_WIDTH << 2);
		to += pitch;
		screen += SCREEN_WIDTH + (VDP_INTERNAL_PAD * 2);
	}
	
	//Unlock screen texture and draw to window
	SDL_UnlockTexture(texture);
	
	UpdateLayout();
	SDL_FRect dst = {(screen_layout.width - TEXTURE_WIDTH) / 2,
		(screen_layout.height - TEXTURE_HEIGHT) / 2, TEXTURE_WIDTH, TEXTURE_HEIGHT};
	for (int i = 0; i < (vsync == 0 ? 1 : vsync); i++)
	{
		SDL_SetRenderDrawColor(renderer, 5, 14, 33, 255);
		SDL_RenderClear(renderer);
		SDL_RenderCopyF(renderer, texture, NULL, &dst);
		SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
		if (menu_page != MenuClosed)
			Menu_Draw(renderer);
#if SCP_TOUCH_UI
		else
			Input_DrawControls(renderer);
#endif
		SDL_RenderPresent(renderer);
	}
}
