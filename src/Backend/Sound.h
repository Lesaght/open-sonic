#pragma once

#include <stdint.h>

int Sound_Init(const char *rom_path);
void Sound_Quit(void);
void Sound_Update(void);
void Sound_SetPowerups(int invincible, int fast);
void Sound_SetDrowning(int drowning);
void Sound_SetPaused(int paused);
void Sound_SetLevels(int music, int effects);
void Sound_PlayMusic(uint8_t id);
void Sound_PlaySfx(uint8_t id);
void Sound_PlaySpecial(uint8_t id);

#define sfx_Jump 0xA0
#define sfx_Lamppost 0xA1
#define sfx_Unk_A2 0xA2
#define sfx_Death 0xA3
#define sfx_Skid 0xA4
#define sfx_Unk_A5 0xA5
#define sfx_HitSpikes 0xA6
#define sfx_Push 0xA7
#define sfx_SSGoal 0xA8
#define sfx_SSItem 0xA9
#define sfx_Splash 0xAA
#define sfx_Unk_AB 0xAB
#define sfx_HitBoss 0xAC
#define sfx_Bubble 0xAD
#define sfx_Fireball 0xAE
#define sfx_Shield 0xAF
#define sfx_Saw 0xB0
#define sfx_Electric 0xB1
#define sfx_Drown 0xB2
#define sfx_Flamethrower 0xB3
#define sfx_Bumper 0xB4
#define sfx_Ring 0xB5
#define sfx_SpikesMove 0xB6
#define sfx_Rumbling 0xB7
#define sfx_Unk_B8 0xB8
#define sfx_Collapse 0xB9
#define sfx_SSGlass 0xBA
#define sfx_Door 0xBB
#define sfx_Teleport 0xBC
#define sfx_ChainStomp 0xBD
#define sfx_Roll 0xBE
#define sfx_Continue 0xBF
#define sfx_Basaran 0xC0
#define sfx_BreakItem 0xC1
#define sfx_Warning 0xC2
#define sfx_GiantRing 0xC3
#define sfx_Bomb 0xC4
#define sfx_Cash 0xC5
#define sfx_RingLoss 0xC6
#define sfx_ChainRise 0xC7
#define sfx_Burning 0xC8
#define sfx_Bonus 0xC9
#define sfx_EnterSS 0xCA
#define sfx_WallSmash 0xCB
#define sfx_Spring 0xCC
#define sfx_Switch 0xCD
#define sfx_RingLeft 0xCE
#define sfx_Signpost 0xCF
#define bgm_GHZ 0x81
#define bgm_LZ 0x82
#define bgm_MZ 0x83
#define bgm_SLZ 0x84
#define bgm_SYZ 0x85
#define bgm_SBZ 0x86
#define bgm_Invincible 0x87
#define bgm_ExtraLife 0x88
#define bgm_SS 0x89
#define bgm_Title 0x8A
#define bgm_Ending 0x8B
#define bgm_Boss 0x8C
#define bgm_FZ 0x8D
#define bgm_GotThrough 0x8E
#define bgm_GameOver 0x8F
#define bgm_Continue 0x90
#define bgm_Credits 0x91
#define bgm_Drowning 0x92
#define bgm_Emerald 0x93
