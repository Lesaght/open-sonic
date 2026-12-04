#include "SDL.h"

#include "../MegaDrive.h"
#include "../Sound.h"

#include <stdio.h>
#include <stdlib.h>

//System interface
int System_Init(const MD_Header *header)
{
	(void)header;
	
	//Initialize SDL2
	if (SDL_Init(SDL_INIT_VIDEO) < 0)
	{
		printf("System_Init: %s\n", SDL_GetError());
		return -1;
	}
	if (SDL_InitSubSystem(SDL_INIT_AUDIO) < 0 || Sound_Init(NULL) != 0)
		printf("Sound_Init: audio unavailable: %s\n", SDL_GetError());
	
	return 0;
}

void System_Quit()
{
	Sound_Quit();
	//Quit SDL2
	SDL_Quit();
}
