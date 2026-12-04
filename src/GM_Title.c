#include "GM_Title.h"
#include "SaveGame.h"

#include "Game.h"
#include "Video.h"
#include "Palette.h"
#include "PaletteCycle.h"
#include "Level.h"
#include "LevelDraw.h"
#include "LevelScroll.h"
#include "SpecialStage.h"
#include "PLC.h"
#include "Nemesis.h"

#include "Backend/VDP.h"
#include "Backend/Sound.h"
#include "Backend/SDL2/Menu.h"

#include <string.h>

uint8_t demo_num;

//Title screen demo list
static const uint16_t title_demos[] = {
	LEVEL_ID(ZoneId_GHZ, 0),
	LEVEL_ID(ZoneId_MZ,  0),
	LEVEL_ID(ZoneId_SYZ, 0),
	LEVEL_ID(6, 0), //Special stage
};

//Japanese credits
static const uint8_t art_japanese_credits[] = {
	#include "Resource/Art/JapaneseCredits.h"
	,0,
};
static ALIGNED2 const uint8_t map_japanese_credits[] = {
	#include "Resource/Tilemap/JapaneseCredits.h"
};

//Credits font
static const uint8_t art_credits_font[] = {
	#include "Resource/Art/CreditsFont.h"
	,0,
};

//Title
static const uint8_t art_title_fg[] = {
	#include "Resource/Art/TitleFG.h"
	,0,
};
static const uint8_t art_title_sonic[] = {
	#include "Resource/Art/TitleSonic.h"
	,0,
};
static const uint8_t art_title_tm[] = {
	#include "Resource/Art/TitleTM.h"
	,0,
};
static ALIGNED2 const uint8_t map_title_fg[] = {
	#include "Resource/Tilemap/TitleFG.h"
};

static void PlayLevel(MenuAction action)
{
	SaveGame_NewRun();
	int zone = ZoneId_GHZ, act = 0;
	if (action == MenuPlayStage) Menu_GetStage(&zone, &act);
	int special = zone == 6 || ((jpad1_hold1 & (JPAD_A | JPAD_START)) == (JPAD_A | JPAD_START));
	gamemode = special ? GameMode_Special : GameMode_Level;
	level_id = special ? LEVEL_ID(ZoneId_GHZ, 0) : LEVEL_ID(zone, act);
	lives = 3;
	rings = 0;
	level_time.pad = level_time.min = level_time.sec = level_time.frame = 0;
	score = 0;
	last_special = zone == 6 ? act : 0;
	emeralds = 0;
	memset(emerald_list, 0, sizeof(emerald_list));
	continues = 0;
	#ifndef SCP_REV00
		score_life = 5000;
	#endif
	Sound_PlayMusic(0xE0);
}

//Title gamemode
void GM_Title()
{
	SaveGame_SetActive(false);
	//Stop music
	Sound_PlayMusic(0xE4);
	
	//Clear the pattern load queue and fade out
	ClearPLC();
	PaletteFadeOut();
	
	//Set VDP state
	VDP_SetPlaneSize(PLANE_WIDTH, PLANE_HEIGHT);
	VDP_SetPlaneALocation(VRAM_FG);
	VDP_SetPlaneBLocation(VRAM_BG);
	VDP_SetBackgroundColour(0x20); //Line 2, entry 0
	
	wtr_state = 0;
	
	//Clear screen
	ClearScreen();
	
	//Clear object memory
	memset(objects, 0, sizeof(objects));
	
	//Load Japanese credits
	VDP_SeekVRAM(0x0000);
	NemDec(art_japanese_credits);
	VDP_SeekVRAM(0x14C0);
	NemDec(art_credits_font);
	
	CopyTilemap(map_japanese_credits, VRAM_FG + PLANE_WIDEADD + PLANE_TALLADD, 40, 24);
	
	//Clear palette
	memset(dry_palette_dup, 0, sizeof(dry_palette_dup));
	PalLoad1(PalId_Sonic);
	
	//Load "SONIC TEAM PRESENTS" object
	objects[2].type = ObjId_Credits;
	
	ExecuteObjects();
	BuildSprites(NULL);
	
	//Fade in
	PaletteFadeIn();
	
	//Load title art
	VDP_SeekVRAM(0x4000);
	NemDec(art_title_fg);
	VDP_SeekVRAM(0x6000);
	NemDec(art_title_sonic);
	VDP_SeekVRAM(0xA200);
	NemDec(art_title_tm);
	
	//Reset game state
	last_lamp = 0;
	debug_use = false;
	demo = 0;
	Menu_ResetStage();
	
	//Load GHZ
	level_id = LEVEL_ID(ZoneId_GHZ, 0);
	pcyc_time = 0;
	
	LevelSizeLoad();
	DeformLayers();
	LoadLevelMaps();
	LoadLevelLayout();
	player->pos.l.x.f.u += SCREEN_WIDEADD2; //For widescreen so the title starts scrolling at the correct time
	
	//Fade out
	PaletteFadeOut();
	
	//Draw background
	ClearScreen();
	DrawChunks(bg_scrpos_x.f.u, bg_scrpos_y.f.u, level_layout[0][1], VRAM_BG);
	
	//Load title mappings
	CopyTilemap(&map_title_fg[0x0000], MAP_PLANE(VRAM_FG, 3, 4 - TITLE_LIFT / 8) + PLANE_WIDEADD + PLANE_TALLADD, 34, 22);
	
	//Load GHZ art and title palette
	VDP_SeekVRAM(0x0000);
	NemDec(art_ghz1);
	PalLoad1(PalId_Title);
	
	// Allow time to read the main menu before the attract demo.
	demo_length = 45 * 60;
	
	//Clear objects
	memset(&objects[2], 0, sizeof(Object));
	objects[1].type = ObjId_TitleSonic;
	#ifndef SCP_JP
		objects[3].type = ObjId_PSB;
		objects[3].frame = 3;
	#endif
	objects[4].type = ObjId_PSB;
	objects[4].frame = 2;
	
	ExecuteObjects();
	DeformLayers();
	BuildSprites(NULL);
	
	NewPLC(PlcId_Main);
	
	//Fade in
	PaletteFadeIn();
	Sound_PlayMusic(0x8A);
	
	Menu_Open(MenuHome);
	while ((gamemode & 0x7F) == GameMode_Title) {
		vbla_routine = 0x04;
		WaitForVBla();
		if ((gamemode & 0x7F) != GameMode_Title) break;

		MenuAction action = Menu_Update(jpad1_press1);
		if (action == MenuContinue) {
			SaveGame_Resume();
			Sound_PlayMusic(0xE0);
			break;
		}
		if (action == MenuPlay || action == MenuPlayStage) {
			PlayLevel(action);
			break;
		}
		if (menu_page != MenuHome || jpad1_press1)
			demo_length = 45 * 60;

		ExecuteObjects();
		DeformLayers();
		BuildSprites(NULL);
		RunPLC();
		PCycle_Title();
		// Scroll only as far as the title map extends while the menu stays open.
		if (player->pos.l.x.f.u < 0x1BFE) player->pos.l.x.f.u += 2;

		if (!demo_length) {
			Sound_PlayMusic(0xE0);
			level_id = title_demos[demo_num];
			demo_num = (demo_num + 1) % 4;
			demo = 1;
			gamemode = GameMode_Demo;
			if (level_id == 0x600) {
				gamemode = GameMode_Special;
				level_id = 0;
				last_special = 0;
			}
			lives = 3;
			rings = score = 0;
			level_time.pad = level_time.min = level_time.sec = level_time.frame = 0;
#ifndef SCP_REV00
			score_life = 5000;
#endif
			break;
		}
	}
	Menu_Open(MenuClosed);
}
