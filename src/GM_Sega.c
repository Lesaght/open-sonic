#include "GM_Sega.h"

#include "Game.h"
#include "Level.h"
#include "Video.h"
#include "Palette.h"
#include "PaletteCycle.h"
#include "PLC.h"
#include "Nemesis.h"

#include "Backend/VDP.h"
#include "Backend/Sound.h"

//SEGA art
static const uint8_t art_sega[] = {
	#include RES_REV(Art/Sega)
	,0,
};
static ALIGNED2 const uint8_t map_sega[] = {
	#include RES_REV(Tilemap/Sega)
};

//SEGA gamemode
void GM_Sega()
{
	//Stop music
	Sound_PlayMusic(0xE4);
	
	//Clear the pattern load queue and fade out
	ClearPLC();
	PaletteFadeOut();
	
	//Set VDP state
	VDP_SetPlaneALocation(VRAM_FG);
	VDP_SetPlaneBLocation(VRAM_BG);
	VDP_SetBackgroundColour(0);
	
	wtr_state = 0;
	
	//Clear screen and load SEGA graphics
	ClearScreen();
	
	VDP_SeekVRAM(0x0000);
	// SEGA art is Nemesis-compressed; decode it before writing to VRAM.
	NemDec(art_sega);
	
	CopyTilemap(&map_sega[0x0000], MAP_PLANE(VRAM_BG, 8, 10) + PLANE_WIDEADD + PLANE_TALLADD, 24, 8);
	CopyTilemap(&map_sega[0x0180], MAP_PLANE(VRAM_FG, 0, 0) + PLANE_WIDEADD + PLANE_TALLADD, 40, 28);
	#ifdef SCP_JP
		CopyTilemap(&map_sega[0x0A40], MAP_PLANE(VRAM_FG, 29, 10) + PLANE_WIDEADD + PLANE_TALLADD, 3, 2); //Hide trademark symbol
	#endif
	
	//Load palette and initialize the classic SEGA palette cycle.
	PalLoad2(PalId_SegaBG);
	pcyc_num = -10;
	pcyc_time = 0x0000;
	pcyc_buffer[6] = 0;
	pcyc_buffer[5] = 0;
	do
	{
		vbla_routine = 0x02;
		WaitForVBla();
		if ((gamemode & 0x7F) != GameMode_Sega)
			return;
	}
	while (PCycle_Sega());
	
	//Play "SEGA" sound
	Sound_PlayMusic(0xE1);
	vbla_routine = 0x14;
	WaitForVBla();
	if ((gamemode & 0x7F) != GameMode_Sega)
		return;
	
	//Wait a bit before resuming
	demo_length = 30;
	do
	{
		vbla_routine = 0x02;
		WaitForVBla();
		if ((gamemode & 0x7F) != GameMode_Sega)
			return;
		if (!demo_length)
			break;
	} while (!(jpad1_press1 & JPAD_START));
	
	//Start title gamemode
	#ifdef SCP_SPLASH
		gamemode = GameMode_SSRG;
	#else
		gamemode = GameMode_Title;
	#endif
}
