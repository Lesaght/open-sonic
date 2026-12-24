#pragma once

//Screen dimensions
#define SCREEN_SCALE 2 //TODO: make screen scale a variable

// Keep the original scanlines and use the nearest 16-pixel block width to 16:9.
#define SCREEN_WIDTH  400
#define SCREEN_HEIGHT 224

#define SCREEN_WIDEADD  (SCREEN_WIDTH - 320)
#define SCREEN_WIDEADD2 (SCREEN_WIDEADD / 2)

#define SCREEN_TALLADD  (SCREEN_HEIGHT - 224)
#define SCREEN_TALLADD2 (SCREEN_TALLADD / 2)

#define PLANE_WIDEADD ((SCREEN_WIDEADD / 8 + 1) & ~1)
#define PLANE_TALLADD (((SCREEN_TALLADD + 8) / 16) * (PLANE_WIDTH << 1))

//VRAM data
#define VRAM_FG      0xC000 //Foreground nametable
#define VRAM_BG      0xE000 //Fackground nametable
#define VRAM_SONIC   0xF000 //Sonic graphics
#define VRAM_SPRITES 0xF800 //Sprite table
#define VRAM_HSCROLL 0xFC00 //horizontal scroll table

#define PLANE_WIDTH  64
#define PLANE_HEIGHT 32 //NOTE: Changing this doesn't work properly yet

#define ArtTile_Ball_Hog 0x302
#define ArtTile_Basaran 0x4B8
#define ArtTile_Bomb 0x400
#define ArtTile_Burrobot 0x4A6
#define ArtTile_Button_Main 0x513
#define ArtTile_Explosion 0x5A0
#define ArtTile_Giant_Ring 0x400
#define ArtTile_Giant_Ring_Flash 0x462
#define ArtTile_Hidden_Points 0x4B6
#define ArtTile_LZ_Blocks 0x3E6
#define ArtTile_LZ_Bubbles 0x348
#define ArtTile_LZ_Conveyor_Belt 0x3F6
#define ArtTile_LZ_Door 0x3C4
#define ArtTile_LZ_Flapping_Door 0x328
#define ArtTile_LZ_Gargoyle 0x2E9
#define ArtTile_LZ_Harpoon 0x3CC
#define ArtTile_LZ_Moving_Block 0x3BC
#define ArtTile_LZ_Orbinaut 0x467
#define ArtTile_LZ_Pole 0x3DE
#define ArtTile_LZ_Push_Block 0x3DE
#define ArtTile_LZ_Spikeball_Chain 0x310
#define ArtTile_LZ_Splash 0x259
#define ArtTile_LZ_Water_Surface 0x300
#define ArtTile_Lamppost 0x7A0
#define ArtTile_Level 0x0
#define ArtTile_MZ_Block 0x2B8
#define ArtTile_MZ_Fireball 0x345
#define ArtTile_MZ_Glass_Pillar 0x38E
#define ArtTile_MZ_Lava 0x3A8
#define ArtTile_MZ_SYZ_Caterkiller 0x4FF
#define ArtTile_MZ_Spike_Stomper 0x300
#define ArtTile_Monitor 0x680
#define ArtTile_Roller 0x4B8
#define ArtTile_SBZ_Caterkiller 0x2B0
#define ArtTile_SBZ_Disc 0x344
#define ArtTile_SBZ_Door 0x2E8
#define ArtTile_SBZ_Electric_Orb 0x47E
#define ArtTile_SBZ_Flamethrower 0x3D9
#define ArtTile_SBZ_Girder 0x2F0
#define ArtTile_SBZ_Junction 0x348
#define ArtTile_SBZ_Moving_Block_Long 0x460
#define ArtTile_SBZ_Moving_Block_Short 0x2C0
#define ArtTile_SBZ_Orbinaut 0x429
#define ArtTile_SBZ_Saw 0x3B5
#define ArtTile_SBZ_Spinning_Platform 0x4DF
#define ArtTile_SBZ_Trap_Door 0x492
#define ArtTile_SBZ_Vanishing_Block 0x4C3
#define ArtTile_SLZ_Fan 0x3A0
#define ArtTile_SLZ_Fireball 0x480
#define ArtTile_SLZ_Orbinaut 0x429
#define ArtTile_SLZ_Seesaw 0x374
#define ArtTile_SLZ_Spikeball 0x4F0
#define ArtTile_SYZ_Spikeball_Chain 0x3BA
#define ArtTile_Yadrin 0x47B

#define ArtTile_Eggman 0x400
#define ArtTile_Eggman_Button 0x4A4
#define ArtTile_Eggman_Spikeball 0x518
#define ArtTile_Eggman_Trap_Floor 0x518
#define ArtTile_Eggman_Weapons 0x46C
#define ArtTile_FZ_Boss 0x300
#define ArtTile_FZ_Eggman_Fleeing 0x3A0
#define ArtTile_FZ_Eggman_No_Vehicle 0x470
#define ArtTile_GHZ_Giant_Ball 0x3AA
#define ArtTile_GHZ_MZ_Swing 0x380

#define ArtTile_SS_Results_Emeralds 0x541
#define ArtTile_Title_Card 0x580

#define ArtTile_SS_Plane_1 0x200

#define ArtTile_SS_Plane_2 0x300

#define ArtTile_SS_Plane_3 0x400

#define ArtTile_SS_Plane_4 0x500

#define ArtTile_SS_Plane_5 0x600

#define ArtTile_SS_Plane_6 0x700
#define ArtTile_Ending_Emeralds 0x3C5
#define ArtTile_Ending_STH 0x5C5
#define ArtTile_Ending_Sonic 0x3E1
#define ArtTile_Try_Again_Eggman 0x3E1
#define ArtTile_Try_Again_Emeralds 0x3C5
