#pragma once

#include "SDL.h"

#if defined(__ANDROID__) || defined(__IPHONEOS__)
#define SCP_TOUCH_UI 1
#else
#define SCP_TOUCH_UI 0
#endif

// All overlay geometry uses these scaled, full-window coordinates.
typedef struct {
	float width, height;
	SDL_FRect safe;
} ScreenLayout;

extern ScreenLayout screen_layout;
void Menu_Draw(SDL_Renderer *renderer);
void Menu_Pointer(float x, float y);
void Menu_Back(void);
void Input_ClearTouch(void);
void Input_DrawControls(SDL_Renderer *renderer);
