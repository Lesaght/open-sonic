#include "Backend/Sound.h"
#include "SpecialStage.h"

#include "Game.h"
#include "Video.h"
#include "Level.h"
#include "LevelScroll.h"
#include "MathUtil.h"

#include "Macros.h"

#include <string.h>

//Special stage layouts
static const uint8_t ss_layout_1[] = {
	#include "Resource/SSLayout/1.h"
};
static const uint8_t ss_layout_2[] = {
	#include "Resource/SSLayout/2.h"
};
static const uint8_t ss_layout_3[] = {
	#include "Resource/SSLayout/3.h"
};
static const uint8_t ss_layout_4[] = {
	#include "Resource/SSLayout/4.h"
};
static const uint8_t ss_layout_5[] = {
	#include RES_REV(SSLayout/5)
};
static const uint8_t ss_layout_6[] = {
	#include RES_REV(SSLayout/6)
};

static const uint8_t *ss_layouts[] = {
	ss_layout_1, ss_layout_2, ss_layout_3,
	ss_layout_4, ss_layout_5, ss_layout_6
};

static const int16_t ss_startpos[6][2] = {
	{0x03D0, 0x02E0},
	{0x0328, 0x0574},
	{0x04E4, 0x02E0},
	{0x03AD, 0x02E0},
	{0x0340, 0x06B8},
	{0x049B, 0x0358},
};

//Special Stage mappings
extern const uint8_t map_ring[]; //From Object/Ring.c
const uint8_t map_bumper[] = { //From Object/Bumper.c
	#include "Resource/Mappings/Bumper.h"
};

static const uint8_t map_ss_rotate[] = {
	#include "Resource/Mappings/SSRotate.h"
};
static const uint8_t map_ss_glass[] = {
	#include "Resource/Mappings/SSGlass.h"
};
static const uint8_t map_ss_up[] = {
	#include "Resource/Mappings/SSUp.h"
};
static const uint8_t map_ss_down[] = {
	#include "Resource/Mappings/SSDown.h"
};
static const uint8_t map_ss_emerald[] = {
	#include "Resource/Mappings/SSEmerald.h"
};
static const uint8_t map_ss_wall[] = {
	#include "Resource/Mappings/SSWall.h"
};
const uint8_t Mappings_SSResultEmerald[] = {
	#include "Resource/Mappings/SSResultEmerald.h"
};

#define SS_MAPPINGS 78

static const struct SS_SrcMapping
{
	uint8_t frame; //The original put this in the most significant byte of the 24-bit mapping pointer
	const uint8_t *mapping;
	uint16_t tile;
} ss_src_mappings[SS_MAPPINGS] = {
	//Palette 0 wall
	{0, map_ss_wall, TILE_MAP(0, 0, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 0, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 0, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 0, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 0, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 0, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 0, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 0, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 0, 0, 0, 0x142)},
	//Palette 1 wall
	{0, map_ss_wall, TILE_MAP(0, 1, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 1, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 1, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 1, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 1, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 1, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 1, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 1, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 1, 0, 0, 0x142)},
	//Palette 2 wall
	{0, map_ss_wall, TILE_MAP(0, 2, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 2, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 2, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 2, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 2, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 2, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 2, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 2, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 2, 0, 0, 0x142)},
	//Palette 3 wall
	{0, map_ss_wall, TILE_MAP(0, 3, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 3, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 3, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 3, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 3, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 3, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 3, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 3, 0, 0, 0x142)},
	{0, map_ss_wall, TILE_MAP(0, 3, 0, 0, 0x142)},
	//Stationary bumper
	{0, map_bumper, TILE_MAP(0, 0, 0, 0, 0x23B)},
	//?
	{0, map_ss_rotate, TILE_MAP(0, 0, 0, 0, 0x570)},
	{0, map_ss_rotate, TILE_MAP(0, 0, 0, 0, 0x251)},
	{0, map_ss_rotate, TILE_MAP(0, 0, 0, 0, 0x370)},
	//Up/down block
	{0, map_ss_up,   TILE_MAP(0, 0, 0, 0, 0x263)},
	{0, map_ss_down, TILE_MAP(0, 0, 0, 0, 0x263)},
	//?
	{0, map_ss_rotate, TILE_MAP(0, 1, 0, 0, 0x2F0)},
	//Glass blocks
	{0, map_ss_glass, TILE_MAP(0, 0, 0, 0, 0x470)},
	{0, map_ss_glass, TILE_MAP(0, 0, 0, 0, 0x5F0)},
	{0, map_ss_glass, TILE_MAP(0, 3, 0, 0, 0x5F0)},
	{0, map_ss_glass, TILE_MAP(0, 1, 0, 0, 0x5F0)},
	{0, map_ss_glass, TILE_MAP(0, 2, 0, 0, 0x5F0)},
	//?
	{0, map_ss_rotate, TILE_MAP(0, 0, 0, 0, 0x2F0)},
	//Hit bumper
	{1, map_bumper, TILE_MAP(0, 0, 0, 0, 0x23B)},
	{2, map_bumper, TILE_MAP(0, 0, 0, 0, 0x23B)},
	//?
	{0, map_ss_rotate, TILE_MAP(0, 0, 0, 0, 0x797)},
	{0, map_ss_rotate, TILE_MAP(0, 0, 0, 0, 0x7A0)},
	{0, map_ss_rotate, TILE_MAP(0, 0, 0, 0, 0x7A9)},
	{0, map_ss_rotate, TILE_MAP(0, 0, 0, 0, 0x797)},
	{0, map_ss_rotate, TILE_MAP(0, 0, 0, 0, 0x7A0)},
	{0, map_ss_rotate, TILE_MAP(0, 0, 0, 0, 0x7A9)},
	//Stationary ring
	{0, map_ring, TILE_MAP(0, 1, 0, 0, 0x7B2)},
	//Chaos Emeralds
	{0, map_ss_emerald + 8, TILE_MAP(0, 0, 0, 0, 0x770)},
	{0, map_ss_emerald + 8, TILE_MAP(0, 1, 0, 0, 0x770)},
	{0, map_ss_emerald + 8, TILE_MAP(0, 2, 0, 0, 0x770)},
	{0, map_ss_emerald + 8, TILE_MAP(0, 3, 0, 0, 0x770)},
	{0, map_ss_emerald + 0, TILE_MAP(0, 0, 0, 0, 0x770)},
	{0, map_ss_emerald + 4, TILE_MAP(0, 0, 0, 0, 0x770)},
	//?
	{0, map_ss_rotate, TILE_MAP(0, 0, 0, 0, 0x4F0)},
	//Ring sparkles
	{4, map_ring, TILE_MAP(0, 1, 0, 0, 0x7B2)},
	{5, map_ring, TILE_MAP(0, 1, 0, 0, 0x7B2)},
	{6, map_ring, TILE_MAP(0, 1, 0, 0, 0x7B2)},
	{7, map_ring, TILE_MAP(0, 1, 0, 0, 0x7B2)},
	//Glass animation
	{0, map_ss_glass, TILE_MAP(0, 1, 0, 0, 0x3F0)},
	{1, map_ss_glass, TILE_MAP(0, 1, 0, 0, 0x3F0)},
	{2, map_ss_glass, TILE_MAP(0, 1, 0, 0, 0x3F0)},
	{3, map_ss_glass, TILE_MAP(0, 1, 0, 0, 0x3F0)},
	//?
	{2, map_ss_rotate, TILE_MAP(0, 1, 0, 0, 0x4F0)},
	//?
	{0, map_ss_glass, TILE_MAP(0, 0, 0, 0, 0x5F0)},
	{0, map_ss_glass, TILE_MAP(0, 3, 0, 0, 0x5F0)},
	{0, map_ss_glass, TILE_MAP(0, 1, 0, 0, 0x5F0)},
	{0, map_ss_glass, TILE_MAP(0, 2, 0, 0, 0x5F0)},
};

//Special Stage state
word_u ss_angle;
uint16_t ss_rotate;
uint16_t palss_num;
int16_t palss_time;

// uint8_t last_special;

uint8_t emeralds;
uint8_t emerald_list[8];
uint8_t ss_current_stage;

// Cover the viewport diagonal during rotation, including partially visible blocks.
enum { SS_DRAW_SIDE = 23 };
static int16_t ss_drawtable[SS_DRAW_SIDE * SS_DRAW_SIDE * 2];


uint8_t ss_layout[SS_DIM * SS_DIM]; //SS_DIM x SS_DIM (128x128)

//Special Stage mappings
struct SS_Mapping
{
	const uint8_t *mapping;
	uint8_t pad, frame;
	uint16_t tile;
} ss_mappings[1 + SS_MAPPINGS];

//Special Stage functions
void SS_AniWallsRings()
{
	//Update wall angle
	uint8_t angle = (ss_angle.f.u >> 2) & 0xF;
	for (int i = 0; i < 36; i++)
		ss_mappings[1 + i].frame = angle;
	
	//Animate rings
	if (--sprite_anim[1].time < 0)
	{
		sprite_anim[1].time = 7;
		sprite_anim[1].frame = (sprite_anim[1].frame + 1) & 0x3;
	}
	ss_mappings[58].frame = sprite_anim[1].frame;
	
	//Animate various blocks
	if (--sprite_anim[2].time < 0)
	{
		sprite_anim[2].time = 7;
		sprite_anim[2].frame = (sprite_anim[2].frame + 1) & 0x1;
	}
	ss_mappings[39].frame = sprite_anim[2].frame;
	ss_mappings[44].frame = sprite_anim[2].frame;
	ss_mappings[41].frame = sprite_anim[2].frame;
	ss_mappings[42].frame = sprite_anim[2].frame;
	for (int block = SSB_Emerald1_Blue; block <= SSB_Emerald6_Grey; ++block)
		ss_mappings[block].frame = sprite_anim[2].frame;
	
	//Animate more blocks
	if (--sprite_anim[3].time < 0)
	{
		sprite_anim[3].time = 4;
		sprite_anim[3].frame = (sprite_anim[3].frame + 1) & 0x3;
	}
	ss_mappings[45].frame = sprite_anim[3].frame;
	ss_mappings[46].frame = sprite_anim[3].frame;
	ss_mappings[47].frame = sprite_anim[3].frame;
	ss_mappings[48].frame = sprite_anim[3].frame;
	
	//Animate wall blocks
	if (--sprite_anim[0].time < 0)
	{
		sprite_anim[0].time = 7;
		sprite_anim[0].frame = (sprite_anim[0].frame + 7) & 0x7;
	}
	
	#define BTILE0 TILE_MAP(0, 0, 0, 0, 0x142)
	#define BTILE1 TILE_MAP(0, 1, 0, 0, 0x142)
	#define BTILE2 TILE_MAP(0, 2, 0, 0, 0x142)
	#define BTILE3 TILE_MAP(0, 3, 0, 0, 0x142)
	static const uint16_t block_tile[4][16] = {
		{BTILE0, BTILE3, BTILE0, BTILE0, BTILE0, BTILE0, BTILE0, BTILE3, BTILE0, BTILE3, BTILE0, BTILE0, BTILE0, BTILE0, BTILE0, BTILE3},
		{BTILE1, BTILE0, BTILE1, BTILE1, BTILE1, BTILE1, BTILE1, BTILE0, BTILE1, BTILE0, BTILE1, BTILE1, BTILE1, BTILE1, BTILE1, BTILE0},
		{BTILE2, BTILE1, BTILE2, BTILE2, BTILE2, BTILE2, BTILE2, BTILE1, BTILE2, BTILE1, BTILE2, BTILE2, BTILE2, BTILE2, BTILE2, BTILE1},
		{BTILE3, BTILE2, BTILE3, BTILE3, BTILE3, BTILE3, BTILE3, BTILE2, BTILE3, BTILE2, BTILE3, BTILE3, BTILE3, BTILE3, BTILE3, BTILE2}
	};
	#undef BTILE0
	#undef BTILE1
	#undef BTILE2
	#undef BTILE3
	
	struct SS_Mapping *mapping = &ss_mappings[2];
	for (int i = 0; i < 4; i++, mapping += 9)
	{
		for (int j = 0; j < 8; j++)
			mapping[j].tile = block_tile[i][sprite_anim[0].frame + j];
	}
}

#define SS_ANIMATIONS 0x20

static SS_Animation ss_animations[SS_ANIMATIONS];

void SS_ClearAnimations(void) {
    memset(ss_animations, 0, sizeof(ss_animations));
}

SS_Animation *SS_FindFreeAnimationSlot(void) {
    for (int i = 0; i < SS_ANIMATIONS; i++)
        if (ss_animations[i].id == SSAni_None)
            return &ss_animations[i];
    return NULL;
}

static void SS_AnimDone(SS_Animation *a) {
    memset(a, 0, sizeof(*a));
}

// Steps a script of block IDs ending in 0. Returns the new block ID (0 = the script has ended).
static uint8_t SS_AnimNext(SS_Animation *a, int8_t delay, const uint8_t *script) {
    if (--a->delay >= 0)
        return 0xFF; // not time yet
    a->delay = delay;
    return script[a->frame++];
}

static void SS_AniRingSparks(SS_Animation *a) {
    static const uint8_t script[] = { SSB_Ring_Ani1, SSB_Ring_Ani2, SSB_Ring_Ani3, SSB_Ring_Ani4, 0 };
    uint8_t id = SS_AnimNext(a, 5, script);
    if (id == 0xFF)
        return;
    ss_layout[a->block] = id;
    if (id == 0)
        SS_AnimDone(a); // the ring is gone
}

static void SS_AniBumper(SS_Animation *a) {
    static const uint8_t script[] = { SSB_Bumper_Ani1, SSB_Bumper_Ani2, SSB_Bumper_Ani1, SSB_Bumper_Ani2, 0 };
    uint8_t id = SS_AnimNext(a, 7, script);
    if (id == 0xFF)
        return;
    if (id == 0) {
        ss_layout[a->block] = SSB_Bumper; // back to the idle bumper
        SS_AnimDone(a);
    } else {
        ss_layout[a->block] = id;
    }
}

static void SS_Ani1Up(SS_Animation *a) {
    static const uint8_t script[] = { SSB_Emerald_Ani1, SSB_Emerald_Ani2, SSB_Emerald_Ani3, SSB_Emerald_Ani4, 0 };
    uint8_t id = SS_AnimNext(a, 5, script);
    if (id == 0xFF)
        return;
    ss_layout[a->block] = id;
    if (id == 0)
        SS_AnimDone(a);
}

static void SS_AniReverse(SS_Animation *a) {
    static const uint8_t script[] = { SSB_R, SSB_R_Ani, SSB_R, SSB_R_Ani, 0 };
    uint8_t id = SS_AnimNext(a, 7, script);
    if (id == 0xFF)
        return;
    if (id == 0) {
        ss_layout[a->block] = SSB_R; // back to the idle R block
        SS_AnimDone(a);
    } else {
        ss_layout[a->block] = id;
    }
}

static void SS_AniEmeraldSparks(SS_Animation *a) {
    static const uint8_t script[] = { SSB_Emerald_Ani1, SSB_Emerald_Ani2, SSB_Emerald_Ani3, SSB_Emerald_Ani4, 0 };
    uint8_t id = SS_AnimNext(a, 5, script);
    if (id == 0xFF)
        return;
    ss_layout[a->block] = id;
    if (id == 0) {
        SS_AnimDone(a);
        player->routine = 4; // Sonic's ExitStage routine: this starts the actual exit
        Sound_PlaySfx(sfx_SSGoal);
    }
}

static void SS_AniGlassBlock(SS_Animation *a) {
    static const uint8_t script[] = {
        SSB_Glass_Ani1, SSB_Glass_Ani2, SSB_Glass_Ani3, SSB_Glass_Ani4,
        SSB_Glass_Ani1, SSB_Glass_Ani2, SSB_Glass_Ani3, SSB_Glass_Ani4, 0,
    };
    uint8_t id = SS_AnimNext(a, 1, script);
    if (id == 0xFF)
        return;
    ss_layout[a->block] = id;
    if (id == 0) {
        ss_layout[a->block] = a->next_id; // the glass block becomes its weaker version (or is gone)
        SS_AnimDone(a);
    }
}

void SS_AniItems(void) {
    for (int i = 0; i < SS_ANIMATIONS; i++) {
        SS_Animation *a = &ss_animations[i];
        switch (a->id) {
        case SSAni_RingSparks:    SS_AniRingSparks(a); break;
        case SSAni_Bumper:        SS_AniBumper(a); break;
        case SSAni_1Up:           SS_Ani1Up(a); break;
        case SSAni_Reverse:       SS_AniReverse(a); break;
        case SSAni_EmeraldSparks: SS_AniEmeraldSparks(a); break;
        case SSAni_GlassBlock:    SS_AniGlassBlock(a); break;
        }
    }
}



void SS_ShowLayout(uint8_t sprite_i)
{
	//Animate stage
	SS_AniWallsRings();
	SS_AniItems();
	
	//Get rotation
	int16_t sin, cos;
	CalcSine(ss_angle.f.u & 0xFC, &sin, &cos); //Remove this AND for smooth rotation
	
	// Rotate around the player in layout coordinates, matching the block
	// offsets used for collision in SpecialSonic.c.
	int center_x = scrpos_x.f.u + SCREEN_WIDTH / 2 + 20;
	int center_y = scrpos_y.f.u + SCREEN_HEIGHT / 2 + 20 + 2 * SS_BLOCKSIZE;
	int first_col = center_x / SS_BLOCKSIZE - SS_DRAW_SIDE / 2;
	int first_row = center_y / SS_BLOCKSIZE - SS_DRAW_SIDE / 2;
	int16_t d2 = first_col * SS_BLOCKSIZE - center_x;
	int16_t d3 = first_row * SS_BLOCKSIZE - center_y;
	int16_t d4 = sin * SS_BLOCKSIZE;
	int16_t d5 = cos * SS_BLOCKSIZE;
	
	int16_t *to = ss_drawtable;
	for (int i = 0; i < SS_DRAW_SIDE; i++)
	{
		int32_t d2b = (d2 * cos) + (d3 * -sin);
		int32_t d1b = (d2 * sin) + (d3 * cos);
		for (int j = 0; j < SS_DRAW_SIDE; j++)
		{
			*to++ = d2b >> 8;
			*to++ = d1b >> 8;
			d2b += d5;
			d1b += d4;
		}
		d3 += SS_BLOCKSIZE;
	}
	
	const int16_t *pos = ss_drawtable;
	uint16_t *sprite = &sprite_buffer[sprite_i][0];
	
	for (int i = 0; i < SS_DRAW_SIDE; i++)
	{
		for (int j = 0; j < SS_DRAW_SIDE; j++, pos += 2)
		{
			//Draw block
			int row = first_row + i, col = first_col + j;
			if ((unsigned)row >= SS_DIM || (unsigned)col >= SS_DIM) continue;
			uint8_t block = ss_layout[row * SS_DIM + col];
			if (block != 0 && block <= SS_MAPPINGS)
			{
				//Get block position
				uint16_t x = pos[0] + (0x80 + (SCREEN_WIDTH >> 1));
				uint16_t y = pos[1] + (0x80 + (SCREEN_HEIGHT >> 1));
				if (x >= 0x70 && x < (0x1D0 + SCREEN_WIDEADD) && y >= 0x70 && y < (0x170 + SCREEN_TALLADD))
				{
					//Get block mapping
					struct SS_Mapping *mapping = &ss_mappings[block];
					const uint8_t *mapping_ind = mapping->mapping + (mapping->frame << 1);
					const uint8_t *mapping_data = mapping->mapping + ((mapping_ind[0] << 8) | (mapping_ind[1] << 0));
					
					//Draw block mapping
					uint8_t pieces = *mapping_data++;
					if (pieces)
						BuildSpr_Normal(&sprite, &sprite_i, x, y, mapping->tile, mapping_data, pieces - 1);
				}
			}
		}
	}
	
	//Terminate end of sprite list
	sprite_count = sprite_i;
	if (sprite_i >= BUFFER_SPRITES)
	{
		sprite[-3] &= 0xFF00; //Clear link byte
	}
	else
	{
		*sprite++ = 0;
		*sprite++ = 0;
	}
}

void SS_Load()
{
	SS_ClearAnimations();
	SS_Load_Branch:;
	//Get special stage to load
	uint8_t stage = last_special;
	if (++last_special >= 6)
		last_special = 0;
	
	//Check if stage is available
	if (emeralds != 6)
	{
		int i;
		if ((i = emeralds - 1) >= 0)
		{
			do
			{
				if (emerald_list[i] == stage)
					goto SS_Load_Branch;
			} while (i-- > 0);
		}
	}
	
	ss_current_stage = stage;

	//Set player start position
	player->pos.l.x.f.u = ss_startpos[stage][0];
	player->pos.l.y.f.u = ss_startpos[stage][1];
	
	memset(ss_layout, 0, sizeof(ss_layout));
	for (int row = 0; row < SS_SRCDIM; ++row)
		memcpy(ss_layout + (SS_PAD2 + row) * SS_DIM + SS_PAD2,
			ss_layouts[stage] + row * SS_SRCDIM, SS_SRCDIM);

	//Load mappings
	struct SS_Mapping *tom = &ss_mappings[1];
	const struct SS_SrcMapping *fromm = ss_src_mappings;
	
	for (int i = 0; i < SS_MAPPINGS; i++, tom++, fromm++)
	{
		tom->mapping = fromm->mapping;
		tom->pad = 0;
		tom->frame = fromm->frame;
		tom->tile = fromm->tile;
	}
	
}
