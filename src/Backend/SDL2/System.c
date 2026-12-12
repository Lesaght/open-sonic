#include "SDL.h"

#include "../MegaDrive.h"
#include "../Sound.h"
#include "Feedback.h"
#include "Gamepad.h"

#include <stdio.h>
#include <stdlib.h>

//System interface
int System_Init(const MD_Header *header)
{
	(void)header;
	
	// Stable window class/app_id so launchers and docks resolve
	// SoniCPort.desktop (and its icon) no matter the executable's file name.
	SDL_setenv("SDL_VIDEO_X11_WMCLASS", "SoniCPort", 0);
	SDL_setenv("SDL_VIDEO_WAYLAND_WMCLASS", "SoniCPort", 0);

	// On phones SDL otherwise exposes the accelerometer as joystick 0, which
	// can produce phantom input (and delays the first frame on some devices).
	SDL_setenv("SDL_ACCELEROMETER_AS_JOYSTICK", "0", 0);

	// Only video is required to start the game. Gamepads and haptics are
	// initialised separately and must never turn a launch into a black screen.
	if (SDL_Init(SDL_INIT_VIDEO) < 0)
	{
		printf("System_Init: %s\n", SDL_GetError());
		return -1;
	}
	// Gamepad/haptic init happens in Render_Init, after the window exists.
	// On iOS doing it earlier can delay or break the first frame.
	if (SDL_InitSubSystem(SDL_INIT_AUDIO) < 0 || Sound_Init(NULL) != 0)
		printf("Sound_Init: audio unavailable: %s\n", SDL_GetError());
	
	return 0;
}

void System_Quit()
{
	Sound_Quit();
	Feedback_Quit();
	Gamepad_Quit();
	//Quit SDL2
	SDL_Quit();
}
