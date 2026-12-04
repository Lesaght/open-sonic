#include "Backend/MegaDrive.h"

#include "Game.h"

/*
 * SDL redefines main() to SDL_main, and libSDL2main hands control back to it
 * from inside the UIKit application run loop. SDL.h must be included before
 * any check for __IPHONEOS__ (that macro lives in SDL_platform.h).
 */
#if defined(__ANDROID__) || defined(__APPLE__)
#include <SDL.h>
#endif

//Sonic 1 ROM header
static const MD_Header s1_header = {
	//Vectors
	/* Start of program     */ EntryPoint,
	/* Horizontal interrupt */ HBlank,
	/* Vertical interrupt   */ VBlank,
	
	//Game information
	/* Game title           */ "SONIC THE HEDGEHOG",
};

//MegaDrive entry point
int main(int argc, char *argv[])
{
	(void)argc;
	(void)argv;
	
	//Start MegaDrive
	return MegaDrive_Start(&s1_header);
}
