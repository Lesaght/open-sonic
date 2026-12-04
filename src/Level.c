#include "Level.h"
#include "Backend/Sound.h"

#include "Constants.h"
#include "Game.h"
#include "LevelScroll.h"
#include "LevelDraw.h"
#include "Kosinski.h"
#include "PLC.h"
#include "Palette.h"
#include "Backend/Sound.h"

#include "Backend/VDP.h"

#include <string.h>

//Level layouts
static const uint8_t layout_ghz1[] = {
	#include "Resource/Layout/GHZ1.h"
};
static const uint8_t layout_ghz2[] = {
	#include "Resource/Layout/GHZ2.h"
};
static const uint8_t layout_ghz3[] = {
	#include "Resource/Layout/GHZ3.h"
};
static const uint8_t layout_ghzbg[] = {
	#include "Resource/Layout/GHZBG.h"
};
static const uint8_t layout_lz1[] = {
	#include "Resource/Layout/LZ1.h"
};
static const uint8_t layout_lz2[] = {
	#include "Resource/Layout/LZ2.h"
};
static const uint8_t layout_lz3[] = {
	#include "Resource/Layout/LZ3.h"
};
static const uint8_t layout_lzbg[] = {
	#include "Resource/Layout/LZBG.h"
};
static const uint8_t layout_mz1[] = {
	#include "Resource/Layout/MZ1.h"
};
static const uint8_t layout_mz1bg[] = {
	#include "Resource/Layout/MZ1BG.h"
};
static const uint8_t layout_mz2[] = {
	#include "Resource/Layout/MZ2.h"
};
static const uint8_t layout_mz2bg[] = {
	#include "Resource/Layout/MZ2BG.h"
};
static const uint8_t layout_mz3[] = {
	#include "Resource/Layout/MZ3.h"
};
static const uint8_t layout_mz3bg[] = {
	#include "Resource/Layout/MZ3BG.h"
};
static const uint8_t layout_slz1[] = {
	#include "Resource/Layout/SLZ1.h"
};
static const uint8_t layout_slz2[] = {
	#include "Resource/Layout/SLZ2.h"
};
static const uint8_t layout_slz3[] = {
	#include "Resource/Layout/SLZ3.h"
};
static const uint8_t layout_slzbg[] = {
	#include "Resource/Layout/SLZBG.h"
};
static const uint8_t layout_syz1[] = {
	#include "Resource/Layout/SYZ1.h"
};
static const uint8_t layout_syz2[] = {
	#include "Resource/Layout/SYZ2.h"
};
static const uint8_t layout_syz3[] = {
	#include "Resource/Layout/SYZ3.h"
};
static const uint8_t layout_syzbg[] = {
	#include RES_REV(Layout/SYZBG)
};
static const uint8_t layout_sbz1[] = {
	#include "Resource/Layout/SBZ1.h"
};
static const uint8_t layout_sbz1bg[] = {
	#include "Resource/Layout/SBZ1BG.h"
};
static const uint8_t layout_sbz2[] = {
	#include "Resource/Layout/SBZ2.h"
};
static const uint8_t layout_sbz2bg[] = {
	#include "Resource/Layout/SBZ2BG.h"
};
static const uint8_t layout_sbz3[] = {
	#include "Resource/Layout/SBZ3.h"
};
/* The original ending stores two rows but declares three. Zero-fill the last row. */
static const uint8_t layout_ending[2 + 15 * 3] = {
	#include "Resource/Layout/Ending.h"
};

//256x256 mappings
static const uint8_t map256_ghz[] = {
	#include "Resource/Map256/GHZ.h"
};
static const uint8_t map256_lz[] = {
	#include "Resource/Map256/LZ.h"
};
static const uint8_t map256_mz[] = {
	#include RES_REV(Map256/MZ)
};
static const uint8_t map256_slz[] = {
	#include "Resource/Map256/SLZ.h"
};
static const uint8_t map256_syz[] = {
	#include "Resource/Map256/SYZ.h"
};
static const uint8_t map256_sbz[] = {
	#include RES_REV(Map256/SBZ)
};

//16x16 mappings
static const uint8_t map16_ghz[] = {
	#include "Resource/Map16/GHZ.h"
};
static const uint8_t map16_lz[] = {
	#include "Resource/Map16/LZ.h"
};
static const uint8_t map16_mz[] = {
	#include "Resource/Map16/MZ.h"
};
static const uint8_t map16_slz[] = {
	#include "Resource/Map16/SLZ.h"
};
static const uint8_t map16_syz[] = {
	#include "Resource/Map16/SYZ.h"
};
static const uint8_t map16_sbz[] = {
	#include "Resource/Map16/SBZ.h"
};

//Collision indices
static const uint8_t coli_ghz[] = {
	#include "Resource/CollisionIndex/GHZ.h"
};
static const uint8_t coli_lz[] = {
	#include "Resource/CollisionIndex/LZ.h"
};
static const uint8_t coli_mz[] = {
	#include "Resource/CollisionIndex/MZ.h"
};
static const uint8_t coli_slz[] = {
	#include "Resource/CollisionIndex/SLZ.h"
};
static const uint8_t coli_syz[] = {
	#include "Resource/CollisionIndex/SYZ.h"
};
static const uint8_t coli_sbz[] = {
	#include "Resource/CollisionIndex/SBZ.h"
};

//Object positions
static const uint8_t obj_ghz1[] = {
	#include "Resource/ObjectLayout/GHZ1.h"
};
static const uint8_t obj_ghz2[] = {
	#include "Resource/ObjectLayout/GHZ2.h"
};
static const uint8_t obj_ghz3[] = {
	#include RES_REV(ObjectLayout/GHZ3)
};
static const uint8_t obj_lz1[] = {
	#include RES_REV(ObjectLayout/LZ1)
};
const uint8_t obj_lz1pf1[] = {
	#include "Resource/ObjectLayout/LZ1PF1.h"
};
const uint8_t obj_lz1pf2[] = {
	#include "Resource/ObjectLayout/LZ1PF2.h"
};
static const uint8_t obj_lz2[] = {
	#include "Resource/ObjectLayout/LZ2.h"
};
const uint8_t obj_lz2pf1[] = {
	#include "Resource/ObjectLayout/LZ2PF1.h"
};
const uint8_t obj_lz2pf2[] = {
	#include "Resource/ObjectLayout/LZ2PF2.h"
};
static const uint8_t obj_lz3[] = {
	#include RES_REV(ObjectLayout/LZ3)
};
const uint8_t obj_lz3pf1[] = {
	#include "Resource/ObjectLayout/LZ3PF1.h"
};
const uint8_t obj_lz3pf2[] = {
	#include "Resource/ObjectLayout/LZ3PF2.h"
};
static const uint8_t obj_mz1[] = {
	#include RES_REV(ObjectLayout/MZ1)
};
static const uint8_t obj_mz2[] = {
	#include "Resource/ObjectLayout/MZ2.h"
};
static const uint8_t obj_mz3[] = {
	#include "Resource/ObjectLayout/MZ3.h"
};
static const uint8_t obj_slz1[] = {
	#include "Resource/ObjectLayout/SLZ1.h"
};
static const uint8_t obj_slz2[] = {
	#include "Resource/ObjectLayout/SLZ2.h"
};
static const uint8_t obj_slz3[] = {
	#include "Resource/ObjectLayout/SLZ3.h"
};
static const uint8_t obj_syz1[] = {
	#include "Resource/ObjectLayout/SYZ1.h"
};
static const uint8_t obj_syz2[] = {
	#include "Resource/ObjectLayout/SYZ2.h"
};
static const uint8_t obj_syz3[] = {
	#include RES_REV(ObjectLayout/SYZ3)
};
static const uint8_t obj_sbz1[] = {
	#include RES_REV(ObjectLayout/SBZ1)
};
const uint8_t obj_sbz1pf1[] = {
	#include "Resource/ObjectLayout/SBZ1PF1.h"
};
const uint8_t obj_sbz1pf2[] = {
	#include "Resource/ObjectLayout/SBZ1PF2.h"
};
const uint8_t obj_sbz1pf3[] = {
	#include "Resource/ObjectLayout/SBZ1PF3.h"
};
const uint8_t obj_sbz1pf4[] = {
	#include "Resource/ObjectLayout/SBZ1PF4.h"
};
const uint8_t obj_sbz1pf5[] = {
	#include "Resource/ObjectLayout/SBZ1PF5.h"
};
const uint8_t obj_sbz1pf6[] = {
	#include "Resource/ObjectLayout/SBZ1PF6.h"
};
static const uint8_t obj_sbz2[] = {
	#include "Resource/ObjectLayout/SBZ2.h"
};
static const uint8_t obj_sbz3[] = {
	#include "Resource/ObjectLayout/SBZ3.h"
};
static const uint8_t obj_fz[] = {
	#include "Resource/ObjectLayout/FZ.h"
};
static const uint8_t obj_ending[] = {
	#include "Resource/ObjectLayout/Ending.h"
};

//Level definitions
static const struct
{
	const uint8_t *layout_fg;
	const uint8_t *layout_bg;
	const uint8_t *layout_3;
} level_layouts[ZoneId_Num][4] = {
	{ //ZoneId_GHZ
		{layout_ghz1,   layout_ghzbg,  NULL},
		{layout_ghz2,   layout_ghzbg,  NULL},
		{layout_ghz3,   layout_ghzbg,  NULL},
		{NULL,          NULL,          NULL},
	},
	{ //ZoneId_LZ
		{layout_lz1,    layout_lzbg,   NULL},
		{layout_lz2,    layout_lzbg,   NULL},
		{layout_lz3,    layout_lzbg,   NULL},
		{layout_sbz3,   layout_lzbg,   NULL},
	},
	{ //ZoneId_MZ
		{layout_mz1,    layout_mz1bg,  layout_mz1},
		{layout_mz2,    layout_mz2bg,  NULL},
		{layout_mz3,    layout_mz3bg,  NULL},
		{NULL,          NULL,          NULL},
	},
	{ //ZoneId_SLZ
		{layout_slz1,   layout_slzbg,  NULL},
		{layout_slz2,   layout_slzbg,  NULL},
		{layout_slz3,   layout_slzbg,  NULL},
		{NULL,          NULL,          NULL},
	},
	{ //ZoneId_SYZ
		{layout_syz1,   layout_syzbg,  NULL},
		{layout_syz2,   layout_syzbg,  NULL},
		{layout_syz3,   layout_syzbg,  NULL},
		{NULL,          NULL,          NULL},
	},
	{ //ZoneId_SBZ
		{layout_sbz1,   layout_sbz1bg, layout_sbz1bg},
		{layout_sbz2,   layout_sbz2bg, layout_sbz2bg},
		{layout_sbz2,   layout_sbz2bg, NULL},
		{NULL,          NULL,          NULL},
	},
	{ //ZoneId_EndZ
		{layout_ending, layout_ghzbg,  NULL},
		{layout_ending, layout_ghzbg,  NULL},
		{NULL,          NULL,          NULL},
		{NULL,          NULL,          NULL},
	},
};

static const int16_t ldef_size[ZoneId_Num][4][6] = {
	{ //ZoneId_GHZ
		{0x0004, 0x0000, 0x24BF + SCREEN_WIDEADD2, 0x0000, 0x0300 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
		{0x0004, 0x0000, 0x1EBF + SCREEN_WIDEADD2, 0x0000, 0x0300 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
		{0x0004, 0x0000, 0x2960 + SCREEN_WIDEADD2, 0x0000, 0x0300 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
		{0x0004, 0x0000, 0x2ABF + SCREEN_WIDEADD2, 0x0000, 0x0300 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
	},
	{ //ZoneId_LZ
		{0x0004, 0x0000, 0x19BF + SCREEN_WIDEADD2, 0x0000, 0x0530 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
		{0x0004, 0x0000, 0x10AF + SCREEN_WIDEADD2, 0x0000, 0x0720 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
		{0x0004, 0x0000, 0x202F + SCREEN_WIDEADD2,-0x0100, 0x0800 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
		{0x0004, 0x0000, 0x20BF,                   0x0000, 0x0720 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
	},
	{ //ZoneId_MZ
		{0x0004, 0x0000, 0x17BF + SCREEN_WIDEADD2, 0x0000, 0x01D0 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
		{0x0004, 0x0000, 0x17BF + SCREEN_WIDEADD2, 0x0000, 0x0520 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
		{0x0004, 0x0000, 0x1800 + SCREEN_WIDEADD2, 0x0000, 0x0720 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
		{0x0004, 0x0000, 0x16BF + SCREEN_WIDEADD2, 0x0000, 0x0720 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
	},
	{ //ZoneId_SLZ
		{0x0004, 0x0000, 0x1FBF + SCREEN_WIDEADD2, 0x0000, 0x0640 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
		{0x0004, 0x0000, 0x1FBF + SCREEN_WIDEADD2, 0x0000, 0x0640 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
		{0x0004, 0x0000, 0x2000 + SCREEN_WIDEADD2, 0x0000, 0x06C0 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
		{0x0004, 0x0000, 0x3EC0 + SCREEN_WIDEADD2, 0x0000, 0x0720 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
	},
	{ //ZoneId_SYZ
		{0x0004, 0x0000, 0x22C0 + SCREEN_WIDEADD2, 0x0000, 0x0420 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
		{0x0004, 0x0000, 0x28C0 + SCREEN_WIDEADD2, 0x0000, 0x0520 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
		{0x0004, 0x0000, 0x2C00 + SCREEN_WIDEADD2, 0x0000, 0x0620 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
		{0x0004, 0x0000, 0x2EC0 + SCREEN_WIDEADD2, 0x0000, 0x0620 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
	},
	{ //ZoneId_SBZ
		{0x0004, 0x0000, 0x21C0 + SCREEN_WIDEADD2, 0x0000, 0x0720 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
		{0x0004, 0x0000, 0x1E40 + SCREEN_WIDEADD2,-0x0100, 0x0800 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
		{0x0004, 0x2080, 0x2460 + SCREEN_WIDEADD2, 0x0510, 0x0510 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
		{0x0004, 0x0000, 0x3EC0 + SCREEN_WIDEADD2, 0x0000, 0x0720 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
	},
	{ //ZoneId_EndZ
		{0x0004, 0x0000, 0x0500 + SCREEN_WIDEADD2, 0x0110, 0x0110 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
		{0x0004, 0x0000, 0x0DC0 + SCREEN_WIDEADD2, 0x0110, 0x0110 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
		{0x0004, 0x0000, 0x2FFF + SCREEN_WIDEADD2, 0x0000, 0x0320 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
		{0x0004, 0x0000, 0x2FFF + SCREEN_WIDEADD2, 0x0000, 0x0320 + SCREEN_TALLADD, 96 + SCREEN_TALLADD2},
	}
};

//Player start positions
static const int16_t ldef_start[ZoneId_Num][4][2] = {
	{ //ZoneId_GHZ
		{0x0050, 0x03B0},
		{0x0050, 0x00FC},
		{0x0050, 0x03B0},
		{0x0080, 0x00A8},
	},
	{ //ZoneId_LZ
		{0x0060, 0x006C},
		{0x0050, 0x00EC},
		{0x0050, 0x02EC},
		{0x0B80, 0x0000},
	},
	{ //ZoneId_MZ
		{0x0030, 0x0266},
		{0x0030, 0x0266},
		{0x0030, 0x0166},
		{0x0080, 0x00A8},
	},
	{ //ZoneId_SLZ
		{0x0040, 0x02CC},
		{0x0040, 0x014C},
		{0x0040, 0x014C},
		{0x0080, 0x00A8},
	},
	{ //ZoneId_SYZ
		{0x0030, 0x03BD},
		{0x0030, 0x01BD},
		{0x0030, 0x00EC},
		{0x0080, 0x00A8},
	},
	{ //ZoneId_SBZ
		{0x0030, 0x048C},
		{0x0030, 0x074C},
		{0x2140, 0x05AC},
		{0x0080, 0x00A8},
	},
	{ //ZoneId_EndZ
		{0x0620, 0x016B},
		{0x0EE0, 0x016C},
		{0x0080, 0x00A8},
		{0x0080, 0x00A8},
	},
};

//Level loop (and S-tube) chunks
static const uint8_t ldef_schunks[ZoneId_Num][2][2] = {
	{{0xB5, 0x7F}, {0x1F, 0x20}}, //ZoneId_GHZ
	{{0x7F, 0x7F}, {0x7F, 0x7F}}, //ZoneId_LZ
	{{0x7F, 0x7F}, {0x7F, 0x7F}}, //ZoneId_MZ
	{{0xAA, 0xB4}, {0x7F, 0x7F}}, //ZoneId_SLZ
	{{0x7F, 0x7F}, {0x7F, 0x7F}}, //ZoneId_SYZ
	{{0x7F, 0x7F}, {0x7F, 0x7F}}, //ZoneId_SBZ
	{{0x7F, 0x7F}, {0x7F, 0x7F}}, //ZoneId_EndZ
};

//Level scroll block sizes
static const int16_t ldef_scrollsize[ZoneId_Num][4] = {
	{ 0x70, 0x100, 0x100, 0x100},
	{0x800, 0x100, 0x100, 0},
	{0x800, 0x100, 0x100, 0},
	{0x800, 0x100, 0x100, 0},
	{0x800, 0x100, 0x100, 0},
	{0x800, 0x100, 0x100, 0},
	{ 0x70, 0x100, 0x100, 0x100},
};

//Level headers
const LevelHeader level_header[ZoneId_Num] = {
	{PlcId_GHZ, art_ghz2, PlcId_GHZ2, map16_ghz, map256_ghz, 0, 0x81, PalId_GHZ,  PalId_GHZ,  sizeof(map16_ghz)},
	{PlcId_LZ,  art_lz,   PlcId_LZ2,  map16_lz,  map256_lz,  0, 0x82, PalId_LZ,   PalId_LZ,   sizeof(map16_lz)},
	{PlcId_MZ,  art_mz,   PlcId_MZ2,  map16_mz,  map256_mz,  0, 0x83, PalId_MZ,   PalId_MZ,   sizeof(map16_mz)},
	{PlcId_SLZ, art_slz,  PlcId_SLZ2, map16_slz, map256_slz, 0, 0x84, PalId_SLZ,  PalId_SLZ,  sizeof(map16_slz)},
	{PlcId_SYZ, art_syz,  PlcId_SYZ2, map16_syz, map256_syz, 0, 0x85, PalId_SYZ,  PalId_SYZ,  sizeof(map16_syz)},
	{PlcId_SBZ, art_sbz,  PlcId_SBZ2, map16_sbz, map256_sbz, 0, 0x86, PalId_SBZ1, PalId_SBZ1, sizeof(map16_sbz)},
	{0,         art_ghz2, 0,          map16_ghz, map256_ghz, 0, 0, PalId_GHZ,  PalId_GHZ,  sizeof(map16_ghz)},
};

//Level collision indices
const uint8_t *level_coli[ZoneId_Num - 1] = {
	coli_ghz,
	coli_lz,
	coli_mz,
	coli_slz,
	coli_syz,
	coli_sbz,
	coli_ghz, // Ending
};

//Level object layouts
static const uint8_t obj_null[] = {0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00};

const uint8_t *level_obj[ZoneId_Num][4][2] = {
	{ //ZoneId_GHZ
		{obj_ghz1, obj_null},
		{obj_ghz2, obj_null},
		{obj_ghz3, obj_null},
		{obj_ghz1, obj_null},
	},
	{ //ZoneId_LZ
		{obj_lz1,  obj_null},
		{obj_lz2,  obj_null},
		{obj_lz3,  obj_null},
		{obj_sbz3, obj_null},
	},
	{ //ZoneId_MZ
		{obj_mz1, obj_null},
		{obj_mz2, obj_null},
		{obj_mz3, obj_null},
		{obj_mz1, obj_null},
	},
	{ //ZoneId_SLZ
		{obj_slz1, obj_null},
		{obj_slz2, obj_null},
		{obj_slz3, obj_null},
		{obj_slz1, obj_null},
	},
	{ //ZoneId_SYZ
		{obj_syz1, obj_null},
		{obj_syz2, obj_null},
		{obj_syz3, obj_null},
		{obj_syz1, obj_null},
	},
	{ //ZoneId_SBZ
		{obj_sbz1, obj_null},
		{obj_sbz2, obj_null},
		{obj_fz,   obj_null},
		{obj_sbz1, obj_null},
	},
	{ //ZoneId_EndZ
		{obj_ending, obj_null},
		{obj_ending, obj_null},
		{obj_ending, obj_null},
		{obj_ending, obj_null},
	}
};

//Level state
uint16_t level_id;

uint8_t dle_routine;

uint16_t limit_left1, limit_right1, limit_top1, limit_btm1;
uint16_t limit_left2, limit_right2, limit_top2, limit_btm2;
uint16_t limit_left3;
uint16_t limit_top_db, limit_btm_db;

LevelAnim level_anim[6];

CheckpointState lamp_state;
uint8_t prev_lamp;
bool f_lz1tunnel_open;
uint8_t last_lamp;

uint16_t restart;
uint16_t game_paused;
uint8_t time_over;

uint16_t frame_count;

//Player state
uint32_t score;
LevelTime level_time;
uint16_t rings;
uint8_t lives;
uint8_t continues;

uint32_t score_life;

uint16_t air;
uint8_t last_special;

uint8_t life_num;
uint8_t life_count;
uint8_t ring_count;
uint8_t time_count;
uint8_t score_count;

uint8_t shield;
uint8_t invincibility;
uint8_t shoes;
uint8_t debug_use;

//Water state
int16_t wtr_pos1, wtr_pos2, wtr_pos3;
uint8_t water;
uint8_t wtr_routine;
uint8_t wtr_state;

//Loaded level data
uint8_t *const level_map256 = &buffer0000[0x0000];
ALIGNED2 uint8_t level_map16[0x1800];
uint8_t level_layout[8][2][0x40];
uint8_t level_schunks[2][2];
const uint8_t *coll_index;

//Object state
Object objects[OBJECTS];
Object *const player = objects;
Object *const level_objects = objects + RESERVED_OBJECTS;

uint16_t opl_routine;
int16_t opl_screen;
const uint8_t *opl_ptr0;
const uint8_t *opl_ptr4;
const uint8_t *opl_ptr8;
const uint8_t *opl_ptrC;
const uint8_t *opl_layout;

uint8_t objstate_left;
uint8_t objstate_right;
uint8_t objstate[0x100];

int16_t obj31_ypos;
uint8_t boss_status;
uint8_t lock_screen;
uint16_t gfx_big_ring;
uint8_t convey_rev;
uint8_t obj63[6];
uint8_t tunnel_mode;
uint8_t lock_multi;
uint8_t tunnel_allow;
uint8_t jump_only;
uint8_t obj6B;
uint8_t lock_ctrl;
uint8_t big_ring;
uint16_t item_bonus;
uint16_t time_bonus;
uint16_t ring_bonus;
uint8_t endact_bonus;
uint8_t sonicend;
uint16_t lz_deform;
uint8_t f_switch[0x10];

Oscillatory oscillatory;

LevelAnim sprite_anim[4];
uint16_t sprite_anim_3buf;

/*
 * The original game advances these sixteen accumulators once per frame.  A
 * surprising number of level objects use them instead of owning a timer: the
 * basic and swinging platforms are the most visible examples.  Keeping the
 * values as 16-bit words is important here, because the high byte is what the
 * object code consumes and the low byte carries the fractional acceleration.
 */
static const uint16_t oscillatory_baseline[16][2] = {
	{0x0080, 0x0000}, {0x0080, 0x0000},
	{0x0080, 0x0000}, {0x0080, 0x0000},
	{0x0080, 0x0000}, {0x0080, 0x0000},
	{0x0080, 0x0000}, {0x0080, 0x0000},
	{0x0080, 0x0000}, {0x50F0, 0x011E},
	{0x2080, 0x00B4}, {0x3080, 0x010E},
	{0x5080, 0x01C2}, {0x7080, 0x0276},
	{0x0080, 0x0000}, {0x0080, 0x0000},
};

static const uint16_t oscillatory_settings[16][2] = {
	{2, 0x10}, {2, 0x18}, {2, 0x20}, {2, 0x30},
	{4, 0x20}, {8, 0x08}, {8, 0x40}, {4, 0x40},
	{2, 0x50}, {2, 0x50}, {2, 0x20}, {3, 0x30},
	{5, 0x50}, {7, 0x70}, {2, 0x10}, {2, 0x10},
};

void OscillateNumInit()
{
	oscillatory.direction = 0x007C;
	memcpy(oscillatory.state, oscillatory_baseline, sizeof(oscillatory.state));
}

void OscillateNumDo()
{
	if (player->routine >= 6)
		return;

	uint16_t direction = oscillatory.direction;
	for (size_t i = 0; i < 16; i++)
	{
		uint16_t value = oscillatory.state[i][0];
		uint16_t rate = oscillatory.state[i][1];
		const uint16_t frequency = oscillatory_settings[i][0];
		const uint8_t middle = (uint8_t)oscillatory_settings[i][1];
		const uint16_t bit = (uint16_t)(1u << (15 - i));

		if (direction & bit)
		{
			rate = (uint16_t)(rate - frequency);
			value = (uint16_t)(value + rate);
			if ((uint8_t)(value >> 8) < middle)
				direction &= (uint16_t)~bit;
		}
		else
		{
			rate = (uint16_t)(rate + frequency);
			value = (uint16_t)(value + rate);
			if ((uint8_t)(value >> 8) >= middle)
				direction |= bit;
		}

		oscillatory.state[i][0] = value;
		oscillatory.state[i][1] = rate;
	}
	oscillatory.direction = direction;
}

//Game functions
void AddPoints(uint16_t points)
{
	//Update HUD
	score_count = 1;
	
	#ifdef SCP_REV00
		//TODO
	#else
		//Increase score
		if ((score += points) >= 999999)
			score = 999999;
		
		//Check if we should be rewarded an extra life
		if (score >= score_life)
		{
			score_life += 5000;
			#ifndef SCP_JP
				lives++;
				life_count++;
				Sound_PlayMusic(0x88);
			#endif
		}
	#endif
}

//Level loading
void LoadLevelMaps()
{
	//Get header
	const LevelHeader *header = &level_header[LEVEL_ZONE(level_id)];
	
	//Load chunk maps and tile map
	KosDec(header->map256, level_map256);
	memcpy(level_map16, header->map16, header->map16_size);
}

void LoadLayout(const uint8_t *from, uint8_t *to)
{
	//Read layout header (dimensions - 1)
	uint8_t width  = *from++;
	uint8_t height = *from++;
	
	//Read layout data
	do
	{
		for (size_t i = 0; i <= width; i++)
			*to++ = *from++;
		to += 0x80 - (width + 1);
	} while (height-- > 0);
}

void LoadLevelLayout()
{
	//Load foreground and background layers
	memset(level_layout, 0, sizeof(level_layout));
	LoadLayout(
		level_layouts[LEVEL_ZONE(level_id)][LEVEL_ACT(level_id)].layout_fg,
		level_layout[0][0]);
	LoadLayout(
		level_layouts[LEVEL_ZONE(level_id)][LEVEL_ACT(level_id)].layout_bg,
		level_layout[0][1]);
}

void LevelSizeLoad()
{
	//Reset level state
	dle_routine = 0;
	
	//Get sizes to load
	const int16_t *sizes = ldef_size[LEVEL_ZONE(level_id)][LEVEL_ACT(level_id)];
	
	//Load sizes and other stuff
	/* FFFFF730 = */ sizes++;
	limit_left2 = *sizes;
	limit_left1 = *sizes++;
	limit_right2 = *sizes;
	limit_right1 = *sizes++;
	limit_top2 = *sizes;
	limit_top1 = *sizes++;
	limit_btm2 = *sizes;
	limit_btm1 = *sizes++;
	limit_left3 = limit_left2 + 0x240;
	look_shift = *sizes++;
	
	//Load player start
	int16_t x, y;
	if (last_lamp)
	{
		//TODO
		Obj_Checkpoint_LoadInfo();
		x = player->pos.l.x.f.u;
		y = player->pos.l.y.f.u;
	}
	else
	{
		if (demo < 0)
		{
			//TODO - in an ending demo
			x = 0x80;
			y = 0xA8;
		}
		else
		{
			//Level
			x = ldef_start[LEVEL_ZONE(level_id)][LEVEL_ACT(level_id)][0];
			y = ldef_start[LEVEL_ZONE(level_id)][LEVEL_ACT(level_id)][1];
		}
		
		player->pos.l.x.f.u = x;
		player->pos.l.y.f.u = y;
	}
	
	//Clip camera position against left and right
	if ((x -= (SCREEN_WIDTH / 2)) < 0) //0 instead of limit_left
		x = 0;
	if (x >= limit_right2)
		x = limit_right2;
	scrpos_x.f.u = x;
	
	//Clip camera position against top and bottom
	if ((y -= (96 + SCREEN_TALLADD2)) < 0) //0 instead of limit_top
		y = 0;
	if (y >= limit_btm2)
		y = limit_btm2;
	scrpos_y.f.u = y;
	
	//Load other level stuff
	BgScrollSpeed(x, y);
	memcpy(&level_schunks[0][0], &ldef_schunks[LEVEL_ZONE(level_id)][0][0], 4);
	
	const int16_t *scroll_size = ldef_scrollsize[LEVEL_ZONE(level_id)];
	scroll_block1_size = *scroll_size++;
	scroll_block2_size = *scroll_size++;
	scroll_block3_size = *scroll_size++;
	scroll_block4_size = *scroll_size++;
}

void LevelDataLoad()
{
	//Get header
	const LevelHeader *header = &level_header[LEVEL_ZONE(level_id)];
	
	//Load chunk maps and tile map
	KosDec(header->map256, level_map256);
	memcpy(level_map16, header->map16, header->map16_size);
	
	//Load level layout
	LoadLevelLayout();
	
	//Load level palette
	PaletteId pal = header->pal;
	if (level_id == LEVEL_ID(ZoneId_LZ, 3))
		pal = PalId_SBZ3;
	if (level_id == LEVEL_ID(ZoneId_SBZ, 1) || level_id == LEVEL_ID(ZoneId_SBZ, 2))
		pal = PalId_SBZ2;
	PalLoad1(pal);
	
	//Load level art
	if (header->plc2 != 0)
		AddPLC(header->plc2);
}

void ColIndexLoad()
{
	//Use zone's collision indices
	coll_index = level_coli[LEVEL_ZONE(level_id)];
}

//Dynamic level events
void DynamicLevelEvents(void) {
    // Every transition in this function is camera-based (scrpos_x/y),
    // matching real hardware exactly -- MZ1's own case 0 used to special-
    // case a fabricated Sonic-position check here (mistakenly borrowed from
    // PushBlock's own, unrelated stomper-button trigger zone), which made
    // that transition permanently unreachable once Sonic walked past the
    // made-up X window. Real hardware's own DLE_MZ1_0 has no X-gate at all,
    // just camera Y crossing $340 -- see that case's own comment.

    switch (LEVEL_ZONE(level_id)) {
    case ZoneId_GHZ:
        switch (LEVEL_ACT(level_id)) {
        case 0: // Act 1
            if ((uint16_t)scrpos_x.f.u >= (0x1780 - SCREEN_WIDEADD2))
                limit_btm1 = 0x400 - SCREEN_TALLADD;
            else
                limit_btm1 = 0x300 - SCREEN_TALLADD;
            break;
        case 1: // Act 2
            limit_btm1 = 0x300 - SCREEN_TALLADD;
            if ((uint16_t)scrpos_x.f.u < (0xED0 - SCREEN_WIDEADD2))
                break;
            limit_btm1 = 0x200 - SCREEN_TALLADD;
            if ((uint16_t)scrpos_x.f.u < (0x1600 - SCREEN_WIDEADD2))
                break;
            limit_btm1 = 0x400 - SCREEN_TALLADD;
            if ((uint16_t)scrpos_x.f.u < (0x1D60 - SCREEN_WIDEADD2))
                break;
            limit_btm1 = 0x300 - SCREEN_TALLADD;
            break;
        case 2: // Act 3
            switch (dle_routine) {
            case 0:
                limit_btm1 = 0x300 - SCREEN_TALLADD;
                if ((uint16_t)scrpos_x.f.u < (0x380 - SCREEN_WIDEADD2))
                    break;
                limit_btm1 = 0x310 - SCREEN_TALLADD;
                if ((uint16_t)scrpos_x.f.u < (0x960 - SCREEN_WIDEADD2))
                    break;
                if (scrpos_y.f.u >= 0x280 + SCREEN_TALLADD) {
                    limit_btm1 = 0x400 - SCREEN_TALLADD;
                    if ((uint16_t)scrpos_x.f.u < (0x1380 - SCREEN_WIDEADD2)) {
                        limit_btm1 = 0x4C0 - SCREEN_TALLADD;
                        limit_btm2 = 0x4C0 - SCREEN_TALLADD;
                    } else if ((uint16_t)scrpos_x.f.u >= (0x1700 - SCREEN_WIDEADD2)) {
                        limit_btm1 = 0x300 - SCREEN_TALLADD;
                        dle_routine += 2;
                    }
                } else {
                    limit_btm1 = 0x300 - SCREEN_TALLADD;
                    dle_routine += 2;
                }
                break;
            case 2:
                if ((uint16_t)scrpos_x.f.u < (0x960 - SCREEN_WIDEADD2))
                    dle_routine -= 2;
                if ((uint16_t)scrpos_x.f.u < (0x2960 - SCREEN_WIDEADD2))
                    break;
                {
                    Object *boss = FindFreeObj();
                    if (!boss) break;
                    {
                        boss->type = ObjId_BossGreenHill;
                        boss->pos.l.x.f.u = 0x2960 + 0x100;
                        boss->pos.l.y.f.u = 0x300 - 0x80;
                    }
                }
                Sound_PlayMusic(bgm_Boss);
                lock_screen = true;
                dle_routine += 2;
                AddPLC(PlcId_Boss);
                break;
            case 4:
                // Continuously pin the left boundary to the camera's
                // current position so Sonic can't scroll back out of the
                // boss arena for the rest of the fight.
                limit_left2 = (uint16_t)scrpos_x.f.u;
                break;
            }
            break;
        }
        break;
    case ZoneId_LZ:
        switch (LEVEL_ACT(level_id)) {
        case 0: case 1: // Acts 1 & 2 -- no events
            break;
        case 2: // Act 3
            if (f_switch[0xF] &&
                level_layout[2][0][6] != 7) {
                level_layout[2][0][6] = 7;
                Sound_PlaySfx(sfx_Rumbling);
            }
            if (dle_routine == 0) {
#ifdef SCP_FIX_BUGS
                // Load the boss earlier so Eggman's art has finished
                // decompressing before he's on screen.
                uint16_t boss_cam_x = 0x1DE0 - 0x1C0; // boss_lz_x-$1C0
#else
                uint16_t boss_cam_x = 0x1DE0 - 0x140; // boss_lz_x-$140
#endif
                if ((uint16_t)scrpos_x.f.u >= (uint16_t)(boss_cam_x - SCREEN_WIDEADD2) &&
                    (uint16_t)scrpos_y.f.u < 0xC0 + 0x540) { // boss_lz_y+$540
                    Object *boss = FindFreeObj();
                    if (!boss) break;
                    {
                        memset(boss, 0, sizeof(Object)); // don't inherit a stale slot
                        boss->mappings = NULL;
                        boss->type = ObjId_BossLabyrinth;
                    }
                    Sound_PlayMusic(bgm_Boss);
                    lock_screen = true;
                    dle_routine += 2;
                    AddPLC(PlcId_Boss);
                }
            }
            break;
        case 3: // Act 4 (SBZ3): reaching the top of the level at the far right drops into Final Zone (DLE_SBZ3)
            if ((uint16_t)scrpos_x.f.u < (0xD00 - SCREEN_WIDEADD2))
                break;
            if (player->pos.l.y.f.u >= 0x18) // not at the top yet
                break;
            last_lamp = 0;
            restart = true;
            level_id = LEVEL_ID(ZoneId_SBZ, 2); // id_FZ
            lock_multi = 1;                     // f_playerctrl: lock controls, position and animation
            break;
        }
        break;
    case ZoneId_MZ:
        switch (LEVEL_ACT(level_id)) {
        case 0: // Act 1 -- reversible 4-state boundary chain (can step forward OR backward as the camera moves)
            switch (dle_routine) {
            case 0:
                limit_btm1 = 0x1D0 - SCREEN_TALLADD;
                if ((uint16_t)scrpos_x.f.u < (0x700 - SCREEN_WIDEADD2))
                    break;
                limit_btm1 = 0x220 - SCREEN_TALLADD;
                if ((uint16_t)scrpos_x.f.u < (0xD00 - SCREEN_WIDEADD2))
                    break;
                limit_btm1 = 0x340 - SCREEN_TALLADD;
                // Matches the real DLE_MZ1_0 exactly: the only gate here is
                // the camera's own Y position crossing $340 -- no X check of
                // any kind. An earlier version of this added a fabricated
                // sonic_x window (mistakenly borrowed from PushBlock's own,
                // unrelated stomper-button trigger zone) plus a switch to
                // Sonic's own Y instead of the camera's -- neither exists in
                // real hardware's own DLE_MZ1_0, and the X-gate specifically
                // made this transition permanently unreachable once Sonic
                // walked past that window, even though the real (camera-Y-
                // only) condition had already been satisfied.
                if ((uint16_t)scrpos_y.f.u < (0x340 + SCREEN_TALLADD))
                    break;
                dle_routine += 2;
                break;
            case 2:
                if ((uint16_t)scrpos_y.f.u < (0x340 + SCREEN_TALLADD)) {
                    dle_routine -= 2;
                    break;
                }
                limit_top2 = 0;
                if ((uint16_t)scrpos_x.f.u >= (0xE00 - SCREEN_WIDEADD2))
                    break;
                limit_top2 = 0x340 - SCREEN_TALLADD;
                limit_btm1 = 0x340 - SCREEN_TALLADD;
                if ((uint16_t)scrpos_x.f.u >= (0xA90 - SCREEN_WIDEADD2))
                    break;
                limit_btm1 = 0x500 - SCREEN_TALLADD;
                if ((uint16_t)scrpos_y.f.u < (0x370 + SCREEN_TALLADD))
                    break;
                dle_routine += 2;
                break;
            case 4:
                if ((uint16_t)scrpos_y.f.u < (0x370 + SCREEN_TALLADD)) {
                    dle_routine -= 2;
                    break;
                }
                if ((uint16_t)scrpos_y.f.u < (0x500 + SCREEN_TALLADD))
                    break;
#ifndef SCP_REV00
                if ((uint16_t)scrpos_x.f.u < (0xB80 - SCREEN_WIDEADD2))
                    break;
#endif
                limit_top2 = 0x500 - SCREEN_TALLADD;
                dle_routine += 2;
                break;
            case 6:
#ifndef SCP_REV00
                if ((uint16_t)scrpos_x.f.u < (0xB80 - SCREEN_WIDEADD2)) {
                    if (limit_top2 != (uint16_t)(0x340 - SCREEN_TALLADD))
                        limit_top2 -= 2;
                    break;
                }
                if (limit_top2 != (uint16_t)(0x500 - SCREEN_TALLADD)) {
                    if ((uint16_t)scrpos_y.f.u < (0x500 + SCREEN_TALLADD))
                        break; // real ASM's blo.s .exit here returns immediately, skipping the $E70 check below entirely
                    limit_top2 = 0x500 - SCREEN_TALLADD;
                }
#endif
                if ((uint16_t)scrpos_x.f.u < (0xE70 - SCREEN_WIDEADD2))
                    break;
                limit_top2 = 0;
                limit_btm1 = 0x500 - SCREEN_TALLADD;
                if ((uint16_t)scrpos_x.f.u < (0x1430 - SCREEN_WIDEADD2))
                    break;
                limit_btm1 = 0x210 - SCREEN_TALLADD;
                break;
            }
            break;
        case 1: // Act 2
            limit_btm1 = 0x520 - SCREEN_TALLADD;
            if ((uint16_t)scrpos_x.f.u < (0x1700 - SCREEN_WIDEADD2))
                break;
            limit_btm1 = 0x200 - SCREEN_TALLADD;
            break;
        case 2: // Act 3
            switch (dle_routine) {
            case 0: // DLE_MZ3_Boss
                limit_btm1 = 0x720 - SCREEN_TALLADD;
                if ((uint16_t)scrpos_x.f.u < (0x1560 - SCREEN_WIDEADD2)) // boss_mz_x-0x2A0
                    break;
                limit_btm1 = 0x210 - SCREEN_TALLADD; // boss_mz_y
                if ((uint16_t)scrpos_x.f.u < (0x17F0 - SCREEN_WIDEADD2)) // boss_mz_x-0x10
                    break;
                {
                    Object *boss = FindFreeObj();
                    if (!boss) break;
                    {
                        boss->type = ObjId_BossMarble;
                        boss->pos.l.x.f.u = 0x1800 + 0x1F0; // boss_mz_x+0x1F0
                        boss->pos.l.y.f.u = 0x210 + 0x1C;   // boss_mz_y+0x1C
                    }
                }
                Sound_PlayMusic(bgm_Boss);
                lock_screen = true;
                dle_routine += 2;
                AddPLC(PlcId_Boss);
                break;
            case 2: // DLE_MZ3_End
                limit_left2 = scrpos_x.f.u; // camera-freeze at the level's end, deliberately still camera-based
                break;
            }
            break;
        }
        break;
    case ZoneId_SLZ:
        if (LEVEL_ACT(level_id) != 2)
            break; // acts 1 and 2 have no events
        switch (dle_routine) {
        case 0: // DLE_SLZ3_Main
            if ((uint16_t)scrpos_x.f.u < (0x1E70 - SCREEN_WIDEADD2))
                break;
            limit_btm1 = 0x210 - SCREEN_TALLADD; // boss_slz_y
            dle_routine += 2;
            break;
        case 2: // DLE_SLZ3_Boss
            if ((uint16_t)scrpos_x.f.u < (0x2000 - SCREEN_WIDEADD2)) // boss_slz_x
                break;
            {
                Object *boss = FindFreeObj();
                if (!boss) break;
                if (boss != NULL)
                    boss->type = ObjId_BossStarLight;
            }
            Sound_PlayMusic(bgm_Boss);
            lock_screen = true;
            dle_routine += 2;
            AddPLC(PlcId_Boss);
            break;
        case 4: // DLE_SLZ3_End
            limit_left2 = scrpos_x.f.u;
            break;
        }
        break;
    case ZoneId_SYZ:
        switch (LEVEL_ACT(level_id)) {
        case 0: // Act 1 -- no events
            break;
        case 1: // Act 2
            limit_btm1 = 0x520 - SCREEN_TALLADD;
            if ((uint16_t)scrpos_x.f.u < (0x25A0 - SCREEN_WIDEADD2))
                break;
            limit_btm1 = 0x420 - SCREEN_TALLADD;
            if ((uint16_t)player->pos.l.y.f.u < 0x4D0)
                break;
            limit_btm1 = 0x520 - SCREEN_TALLADD;
            break;
        case 2: // Act 3
            switch (dle_routine) {
            case 0: // DLE_SYZ3_Main
                if ((uint16_t)scrpos_x.f.u < (0x2AC0 - SCREEN_WIDEADD2)) // boss_syz_x-0x140
                    break;
                {
                    Object *blocks = FindFreeObj();
                    if (blocks != NULL)
                        blocks->type = ObjId_BossBlock;
                }
                dle_routine += 2;
                break;
            case 2: // DLE_SYZ3_Boss
                if ((uint16_t)scrpos_x.f.u < (0x2C00 - SCREEN_WIDEADD2)) // boss_syz_x
                    break;
                limit_btm1 = 0x4CC - SCREEN_TALLADD; // boss_syz_y
                {
                    Object *boss = FindFreeObj();
                    if (!boss) break;
                    if (boss != NULL)
                        boss->type = ObjId_BossSpringYard;
                }
                Sound_PlayMusic(bgm_Boss);
                lock_screen = true;
                dle_routine += 2;
                AddPLC(PlcId_Boss);
                break;
            case 4: // DLE_SYZ3_End
                limit_left2 = scrpos_x.f.u; // camera-freeze at the level's end, deliberately still camera-based
                break;
            }
            break;
        }
        break;
    case ZoneId_SBZ:
        switch (LEVEL_ACT(level_id)) {
        case 0: // Act 1
            limit_btm1 = 0x720 - SCREEN_TALLADD;
            if ((uint16_t)scrpos_x.f.u < (0x1880 - SCREEN_WIDEADD2))
                break;
            limit_btm1 = 0x620 - SCREEN_TALLADD;
            if ((uint16_t)scrpos_x.f.u < (0x2000 - SCREEN_WIDEADD2))
                break;
            limit_btm1 = 0x2A0 - SCREEN_TALLADD;
            break;
        case 1: // Act 2 (ends with Eggman's false-floor cutscene)
            switch (dle_routine) {
            case 0: // DLE_SBZ2_Main
                limit_btm1 = 0x800 - SCREEN_TALLADD;
                if ((uint16_t)scrpos_x.f.u < (0x1800 - SCREEN_WIDEADD2))
                    break;
                limit_btm1 = 0x510 - SCREEN_TALLADD; // boss_sbz2_y
                if ((uint16_t)scrpos_x.f.u < (0x1E00 - SCREEN_WIDEADD2))
                    break;
                dle_routine += 2;
                break;
            case 2: // DLE_SBZ2_Blocks
                if ((uint16_t)scrpos_x.f.u < (0x2050 - 0x1A0 - SCREEN_WIDEADD2)) // boss_sbz2_x-$1A0
                    break;
                {
                    Object *floor = FindFreeObj();
                    if (floor == NULL)
                        break;
                    floor->type = ObjId_FalseFloor;
                }
                dle_routine += 2;
                AddPLC(PlcId_EggmanSBZ2);
                break;
            case 4: // DLE_SBZ2_Eggman
                if ((uint16_t)scrpos_x.f.u >= (0x2050 - 0xF0 - SCREEN_WIDEADD2)) { // boss_sbz2_x-$F0
                    Object *eggman = FindFreeObj();
                    if (eggman != NULL) {
                        eggman->type = ObjId_ScrapEggman;
                        dle_routine += 2;
                    }
                    lock_screen = true;
                }
                limit_left2 = scrpos_x.f.u; // DLE_SBZ2_SetBoundary
                break;
            case 6: // DLE_SBZ2_End
                if ((uint16_t)scrpos_x.f.u < (0x2050 - SCREEN_WIDEADD2)) // boss_sbz2_x
                    limit_left2 = scrpos_x.f.u;
                break;
            }
            break;
        case 2: // Final Zone
            switch (dle_routine) {
            case 0: // DLE_FZ_Main
                if ((uint16_t)scrpos_x.f.u >= (0x2450 - 0x308 - SCREEN_WIDEADD2)) { // boss_fz_x-$308
                    dle_routine += 2;
                    AddPLC(PlcId_FZBoss);
                }
                limit_left2 = scrpos_x.f.u;
                break;
            case 2: // DLE_FZ_Boss
                if ((uint16_t)scrpos_x.f.u >= (0x2450 - 0x150 - SCREEN_WIDEADD2)) { // boss_fz_x-$150
                    Object *boss = FindFreeObj();
                    if (!boss) break;
                    {
                        boss->type = ObjId_BossFinal;
                        dle_routine += 2;
                        lock_screen = true;
                    }
                }
                limit_left2 = scrpos_x.f.u;
                break;
            case 4: // DLE_FZ_Arena
                if ((uint16_t)scrpos_x.f.u >= (0x2450 - SCREEN_WIDEADD2)) // boss_fz_x: the boss arena
                    dle_routine += 2;
                limit_left2 = scrpos_x.f.u;
                break;
            case 6: // DLE_FZ_Wait: wait until the boss is beaten
                break;
            case 8: // DLE_FZ_End: allow scrolling right
                limit_left2 = scrpos_x.f.u;
                break;
            }
            break;
        }
        break;
    default:
        break;
    }

    // Update scroll limits
    int16_t scroll_diff = limit_btm1 - limit_btm2;
    int16_t spd = 2;

    if (scroll_diff < 0) {
        if ((uint16_t)scrpos_y.f.u > limit_btm1)
            limit_btm2 = scrpos_y.f.u & ~1;
        limit_btm2 -= spd;
        bgscrollvert = true;
    } else if (scroll_diff > 0) {
        if (((uint16_t)scrpos_y.f.u + 8) >= limit_btm2 && player->status.p.f.in_air)
            spd *= 4;
        limit_btm2 += spd;
        bgscrollvert = true;
    }
}

void SynchroAnimate()
{
	//Spiked log
	if (--sprite_anim[0].time < 0)
	{
		sprite_anim[0].time = 11;
		sprite_anim[0].frame = (sprite_anim[0].frame - 1) & 7;
	}
	
	//Rings
	if (--sprite_anim[1].time < 0)
	{
		sprite_anim[1].time = 7;
		sprite_anim[1].frame = (sprite_anim[1].frame + 1) & 3;
	}
	
	//Unused
	if (--sprite_anim[2].time < 0)
	{
		sprite_anim[2].time = 7;
		if (++sprite_anim[2].frame >= 6)
			sprite_anim[2].frame = 0;
	}
	
	//Bouncing rings
	if (sprite_anim[3].time != 0)
	{
		//WACKY!!
		sprite_anim_3buf += (uint8_t)sprite_anim[3].time;
		sprite_anim[3].frame = (sprite_anim_3buf >> 9) & 3;
		sprite_anim[3].time--;
	}
}

//Signpost loading
void SignpostArtLoad()
{
	//Check if signpost should load
	if (debug_use || (level_id & 0xFF) == 2)
		return;
	
	//Check if we've reached the end of the level
	int16_t end_x = limit_right2 - 0x100 - SCREEN_WIDEADD2;
	if (scrpos_x.f.u >= end_x && time_count && limit_left2 != end_x)
	{
		limit_left2 = end_x;
		NewPLC(PlcId_Signpost);
	}
}

//Level object loading
#define LOAD_WIDTH (((SCREEN_WIDTH + 0x80) & ~0x7F) + 0x100) //I dunno

static bool ChkLoadObj(uint8_t index, const uint8_t **entry)
{
	//Handle object state
	if ((*entry)[4] & 0x80)
	{
		if (objstate[index] & 0x80)
		{
			//Object already loaded
			*entry += 6;
			return false;
		}
		else
		{
			//Object loaded, set flag
			objstate[index] |= 0x80;
		}
	}
	
	//Load object
	Object *obj = FindFreeObj();
	if (obj == NULL)
		return true; //Result from FindFreeObj, not d0
	
	obj->pos.l.x.f.u = ((*entry)[0] << 8) | ((*entry)[1] << 0);
	*entry += 2;
	
	uint16_t w1 = ((*entry)[0] << 8) | ((*entry)[1] << 0);
	*entry += 2;
	obj->pos.l.y.f.u = w1 & 0xFFF;
	obj->render.b = 0;
	obj->status.o.b = 0;
	obj->render.f.x_flip = obj->status.o.f.x_flip = w1 >> 14;
	obj->render.f.y_flip = obj->status.o.f.y_flip = w1 >> 15;
	
	uint8_t b4 = *(*entry)++;
	if (b4 & 0x80)
		obj->respawn_index = index;
	obj->type = b4 & 0x7F;
	
	obj->scratch.u8[0] = *(*entry)++; //Subtype
	
	return false;
}

void ObjPosLoad()
{
	const uint8_t *entry;
	
	switch (opl_routine)
	{
		case 0: //Initialization
		{
			//Increment routine
			opl_routine += 2;
			
			//Initialize state
			opl_layout = level_obj[LEVEL_ZONE(level_id)][LEVEL_ACT(level_id)][0];
			opl_ptr0 = opl_layout;
			opl_ptr4 = opl_layout;
			opl_ptr8 = level_obj[LEVEL_ZONE(level_id)][LEVEL_ACT(level_id)][1];
			opl_ptrC = level_obj[LEVEL_ZONE(level_id)][LEVEL_ACT(level_id)][1];
			
			objstate_left = 1;
			objstate_right = 1;
			memset(objstate, 0, sizeof(objstate));
			
			//Load immediately on-screen objects
			int16_t load_x = (scrpos_x.f.u - 0x80) & ~0x7F;
			if (load_x < 0)
				load_x = 0;
			
			entry = opl_ptr0;
			while (load_x > ((entry[0] << 8) | (entry[1] << 0)))
			{
				if (entry[4] & 0x80)
					objstate_right++;
				entry += 6;
			}
			opl_ptr0 = entry;
			
			entry = opl_ptr4;
			if ((load_x -= 0x80) >= 0)
			{
				while (load_x > ((entry[0] << 8) | (entry[1] << 0)))
				{
					if (entry[4] & 0x80)
						objstate_left++;
					entry += 6;
				}
			}
			opl_ptr4 = entry;
			
			opl_screen = -1;
		}
	//Fallthrough
		case 2: //Main
		{
			//Check if screen has scrolled and load objects
			uint8_t index = 0;
			
			int16_t load_x = scrpos_x.f.u & ~0x7F;
			
			if (load_x < opl_screen)
			{
				//Moving left
				opl_screen = load_x;
				
				//Load objects
				entry = opl_ptr4;
				if ((load_x -= 0x80) >= 0)
				{
					while (entry > opl_layout && load_x < (int16_t)((entry[-6] << 8) | (entry[-5] << 0)))
					{
						entry -= 6;
						if (entry[4] & 0x80)
							index = --objstate_left;
						
						//Load object
						if (!ChkLoadObj(index, &entry))
						{
							entry -= 6;
						}
						else
						{
							if (entry[4] & 0x80)
								objstate_left++;
							entry += 6;
							break;
						}
					}
				}
				opl_ptr4 = entry;
				
				//Move right pointer
				entry = opl_ptr0;
				load_x += 0x80 + LOAD_WIDTH;
				while (entry > opl_layout && load_x <= ((entry[-6] << 8) | (entry[-5] << 0)))
				{
					if (entry[-2] & 0x80)
						objstate_right--;
					entry -= 6;
				}
				opl_ptr0 = entry;
			}
			else if (load_x > opl_screen)
			{
				//Moving right
				opl_screen = load_x;
				
				//Load objects
				entry = opl_ptr0;
				load_x += LOAD_WIDTH;
				while (load_x > ((entry[0] << 8) | (entry[1] << 0)))
				{
					if (entry[4] & 0x80)
						index = objstate_right++;
					
					//Load object
					if (ChkLoadObj(index, &entry))
						break;
				}
				opl_ptr0 = entry;
				
				//Move left pointer
				entry = opl_ptr4;
				load_x -= 0x80 + LOAD_WIDTH;
				while (load_x > ((entry[0] << 8) | (entry[1] << 0)))
				{
					if (entry[4] & 0x80)
						objstate_left++;
					entry += 6;
				}
				opl_ptr4 = entry;
			}
			break;
		}
	}
}

static void LampSetPos(dword_s *pos, uint16_t pixels) {
    pos->f.u = (int16_t)pixels;
    pos->f.l = 0;
}
void Obj_Checkpoint_LoadInfo(void) {
    last_lamp = prev_lamp;
    // The saved values are pixel positions (the high word of the 16.16 fixed point
    // fields); writing them into .v put them in the fractional word, i.e. position 0.
    LampSetPos(&player->pos.l.x, lamp_state.spawn.x);
    LampSetPos(&player->pos.l.y, lamp_state.spawn.y);
    rings = 0;
    life_count = 0; // the original reloads the saved value and then immediately clears it
    level_time.pad = lamp_state.time.pad;
    level_time.min = lamp_state.time.min;
    level_time.sec = lamp_state.time.sec;
    level_time.frame = lamp_state.time.frame;
    level_time.frame = 59;
    level_time.sec--;
    dle_routine = lamp_state.dle;
    wtr_routine = lamp_state.water_level.routine;
    limit_btm2 = lamp_state.limitbtm;
    limit_btm1 = lamp_state.limitbtm;
    LampSetPos(&scrpos_x, lamp_state.foreground.x);
    LampSetPos(&scrpos_y, lamp_state.foreground.y);
    LampSetPos(&bg_scrpos_x, lamp_state.background.x);
    LampSetPos(&bg_scrpos_y, lamp_state.background.y);
    LampSetPos(&bg2_scrpos_x, lamp_state.background2.x);
    LampSetPos(&bg2_scrpos_y, lamp_state.background2.y);
    LampSetPos(&bg3_scrpos_x, lamp_state.background3.x);
    LampSetPos(&bg3_scrpos_y, lamp_state.background3.y);

    if (LEVEL_ZONE(level_id) == ZoneId_LZ) {  // Is this Labyrinth Zone?
        wtr_pos2 = lamp_state.water_level.pos;
        wtr_routine = lamp_state.water_level.routine;
        wtr_state = lamp_state.water_level.state;
    }

    if ((int8_t)last_lamp >= 0) {
        return;
    }

    uint16_t ds = lamp_state.spawn.x - 0xA0;
    limit_left2 = ds;
}
