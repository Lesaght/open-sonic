#include "LevelDraw.h"

#include "Constants.h"
#include "Video.h"
#include <string.h>
#include "Level.h"
#include "LevelScroll.h"

#include "Backend/VDP.h"

//Scroll dimensions (hack so that dimensions that aren't a multiple of 16 work)
#define SCROLL_WIDTH  ((SCREEN_WIDTH  + 15) & ~15)
#define SCROLL_HEIGHT ((SCREEN_HEIGHT + 15) & ~15)

//Scroll blocks
int16_t scroll_block1_size, scroll_block2_size, scroll_block3_size, scroll_block4_size;

//Block drawing functions
size_t CalcVRAMPos(int16_t sx, int16_t sy, int16_t x, int16_t y)
{
	//Convert coordinates to plane coordinates
	uint16_t px = ((x + sx) >> 2) & ~3;
	uint16_t py = ((y + sy) >> 2) & ~3;
	return (POSITIVE_MOD(py, PLANE_HEIGHT << 1) * PLANE_WIDTH) + POSITIVE_MOD(px, PLANE_WIDTH << 1);
}

void GetBlockData(const uint8_t **meta, const uint8_t **block, int16_t sx, int16_t sy, int16_t x, int16_t y, uint8_t *layout)
{
	//Offset coordinates by screen coordinates
	x += sx;
	y += sy;
	
	//Get chunk position
	int16_t cx = (x >> 8) & 0x3F;
	int16_t cy = (y >> 8) & 0x7;
	uint8_t chunk = layout[(cy << 7) + cx];
	if (chunk == 0)
	{
		*meta = level_map256;
		*block = level_map16;
		return;
	}
	
	//Get 256x256 map pointer
	uint8_t tx = (x >> 4) & 0xF;
	uint8_t ty = (y >> 4) & 0xF;
	const uint8_t *metap = level_map256 + (((chunk - 1) & 0x7F) << 9) + (ty << 5) + (tx << 1);
	*meta = metap;
	
	//Get 16x16 map pointer
	size_t tile = (metap[0] << 8) | (metap[1] << 0);
	tile = tile & 0x3FF;
	
	*block = level_map16 + (tile << 3);
}

#define WRITE_TILE(off, xor)                                \
{                                                           \
	VDP_SeekVRAM(offset + (off));                           \
	uint16_t v = ((block[0] << 8) | (block[1] << 0)) ^ xor; \
	block += 2;                                             \
	VDP_WriteVRAM((const uint8_t*)&v, 2);                   \
}

void DrawBlock(const uint8_t *meta, const uint8_t *block, size_t offset)
{
	uint8_t flag = meta[0];
	
	if (flag & 0x08) //X flip
	{
		if (flag & 0x10) //Y flip
		{
			WRITE_TILE((PLANE_WIDTH << 1) + 2, 0x1800)
			WRITE_TILE((PLANE_WIDTH << 1) + 0, 0x1800)
			WRITE_TILE(                     2, 0x1800)
			WRITE_TILE(                     0, 0x1800)
		}
		else
		{
			WRITE_TILE(                     2, 0x0800)
			WRITE_TILE(                     0, 0x0800)
			WRITE_TILE((PLANE_WIDTH << 1) + 2, 0x0800)
			WRITE_TILE((PLANE_WIDTH << 1) + 0, 0x0800)
		}
	}
	else if (flag & 0x10) //Y flip
	{
		WRITE_TILE((PLANE_WIDTH << 1) + 0, 0x1000)
		WRITE_TILE((PLANE_WIDTH << 1) + 2, 0x1000)
		WRITE_TILE(                     0, 0x1000)
		WRITE_TILE(                     2, 0x1000)
	}
	else
	{
		WRITE_TILE(                     0, 0x0000)
		WRITE_TILE(                     2, 0x0000)
		WRITE_TILE((PLANE_WIDTH << 1) + 0, 0x0000)
		WRITE_TILE((PLANE_WIDTH << 1) + 2, 0x0000)
	}
}

void DrawBlocks_LR_2(size_t offset, size_t pos, int16_t sx, int16_t sy, int16_t x, int16_t y, uint8_t *layout, size_t width)
{
	const uint8_t *meta;
	const uint8_t *block;
	while (width-- > 0)
	{
		GetBlockData(&meta, &block, sx, sy, x, y, layout);
		DrawBlock(meta, block, offset + pos);
		size_t tx = pos % (PLANE_WIDTH << 1);
		size_t ty = pos / (PLANE_WIDTH << 1);
		pos = (ty * (PLANE_WIDTH << 1)) + ((tx + 4) % (PLANE_WIDTH << 1));
		x += 16;
	}
}

// Each VRAM row wraps independently. Remember its world coordinates so a
// camera jump, parallax band or water interrupt cannot leave a stale strip.
typedef struct { int16_t left, world_y; bool valid; } PlaneRow;
static PlaneRow foreground_rows[PLANE_HEIGHT / 2], background_rows[PLANE_HEIGHT / 2];

//Level drawing functions
void DrawChunks(int16_t sx, int16_t sy, uint8_t *layout, size_t offset)
{
	if (offset == VRAM_BG) memset(background_rows, 0, sizeof(background_rows));
	else if (offset == VRAM_FG) memset(foreground_rows, 0, sizeof(foreground_rows));
	int16_t y = -16;
	for (size_t i = 0; i < (SCROLL_HEIGHT + 16 + 16) / 16; i++)
	{
		DrawBlocks_LR_2(offset, CalcVRAMPos(sx, sy, 0, y), sx, sy, 0, y, layout, PLANE_WIDTH / 2);
		y += 16;
	}
}

static void StreamPlane(bool background)
{
	int zone = LEVEL_ZONE(level_id);
	bool hills = background && (zone == ZoneId_GHZ || zone == ZoneId_EndZ);
	int sy = background ? vid_bg_scrpos_y_dup : scrpos_y.f.u;
	size_t plane = background ? VRAM_BG : VRAM_FG;
	PlaneRow *rows = background ? background_rows : foreground_rows;
	uint8_t *layout = level_layout[0][background ? 1 : 0];
	for (int y = -16; y < SCROLL_HEIGHT + 16; y += 16) {
		int world_y = (sy + y) & ~15;
		int sx = scrpos_x.f.u;
		/* A plane row holds PLANE_WIDTH / 2 chunk blocks. Drawing only the
		 * visible width leaves the rest of each wrapped nametable row stale;
		 * the row cache then never revisits it, so parallax zones (MZ/SLZ/
		 * SYZ/SBZ) show old tiles once the camera scrolls into those columns. */
		int width = PLANE_WIDTH / 2;
		if (hills) {
			world_y &= 255;
			int band = world_y / 16;
			if (band >= 4 && band < 7) sx = bg3_scrpos_x.f.u;
			else if (band >= 7 && band < 10) sx = bg2_scrpos_x.f.u;
			else { sx = 0; width = PLANE_WIDTH / 2; }
		} else if (background) {
			sx = BackgroundRowX(world_y);
		}
		int left = (sx >> 4) - 1;
		if (hills && width == PLANE_WIDTH / 2) left = 0;
		PlaneRow *row = &rows[((uint16_t)world_y / 16) % (PLANE_HEIGHT / 2)];
		int first = left, count = width;
		if (row->valid && row->world_y == world_y) {
			int delta = left - row->left;
			if (!delta) continue;
			if (delta > 0 && delta < width) { first += width - delta; count = delta; }
			else if (delta < 0 && delta > -width) count = -delta;
		}
		int x = first * 16;
		DrawBlocks_LR_2(plane, CalcVRAMPos(0, 0, x, world_y), 0, 0, x, world_y, layout, count);
		*row = (PlaneRow){left,world_y,true};
	}
}

void LoadTilesFromStart(void)
{
	memset(foreground_rows, 0, sizeof(foreground_rows));
	memset(background_rows, 0, sizeof(background_rows));
	StreamPlane(false);
	StreamPlane(true);
}

void LoadTilesAsYouMove(void)
{
	StreamPlane(false);
	StreamPlane(true);
}

void LoadTilesAsYouMove_BGOnly(void)
{
	StreamPlane(true);
}

//Level art animation
static const uint8_t art_ghz_waterfall[] = {
	#include "Resource/Art/GHZWaterfall.h"
};
static const uint8_t art_ghz_flower_large[] = {
	#include "Resource/Art/GHZFlowerLarge.h"
};
static const uint8_t art_ghz_flower_small[] = {
	#include "Resource/Art/GHZFlowerSmall.h"
};
static const uint8_t art_mz_lava_surface[] = {
	#include "Resource/Art/MZLavaSurface.h"
};
static const uint8_t art_mz_lava[] = {
	#include "Resource/Art/MZLava.h"
};
static const uint8_t art_mz_background_torch[] = {
	#include "Resource/Art/MZBackgroundTorch.h"
};

static const uint8_t art_big_ring[] = {
#include "Resource/Art/BigRing.h"
};

static void AniArt_GiantRing(void)
{
	if (!gfx_big_ring) return;
	gfx_big_ring -= 14 * 32;
	VDP_SeekVRAM(ArtTile_Giant_Ring * 32 + gfx_big_ring);
	VDP_WriteVRAM(art_big_ring + gfx_big_ring, 14 * 32);
}

void AnimateLevelGfx()
{
	//Don't run if game is paused
	if (game_paused)
		return;
	
	//Animate giant ring
	AniArt_GiantRing();
	
	//Run level animation
	switch (LEVEL_ZONE(level_id))
	{
		case ZoneId_GHZ:
			//Animate waterfall
			if (--level_anim[0].time < 0)
			{
				//Increment frame and reset timer
				level_anim[0].time = 5;
				uint8_t frame = level_anim[0].frame++ & 1;
				
				//Write to VRAM
				VDP_SeekVRAM(0x6F00);
				VDP_WriteVRAM(art_ghz_waterfall + (frame * 8 * 0x20), 8 * 0x20);
			}
			
			//Animate large flowers
			if (--level_anim[1].time < 0)
			{
				//Increment frame and reset timer
				level_anim[1].time = 15;
				uint8_t frame = level_anim[1].frame++ & 1;
				
				//Write to VRAM
				VDP_SeekVRAM(0x6B80);
				VDP_WriteVRAM(art_ghz_flower_large + (frame * 16 * 0x20), 16 * 0x20);
			}
			
			//Animate small flowers
			if (--level_anim[2].time < 0)
			{
				
				//Increment frame and reset timer
				level_anim[2].time = 7;
				
				static const uint8_t seq[4] = {0, 1, 2, 1};
				uint8_t frame = seq[level_anim[2].frame++ & 3];
				if (!(frame & 1))
					level_anim[2].time = 127;
				
				//Write to VRAM
				VDP_SeekVRAM(0x6D80);
				VDP_WriteVRAM(art_ghz_flower_small + (frame * 12 * 0x20), 12 * 0x20);
			}
			break;
		case ZoneId_MZ:
			// Animate the lava surface and magma textures from the MZ art set.
			if (--level_anim[3].time < 0)
			{
				level_anim[3].time = 19;
				level_anim[3].frame = (level_anim[3].frame + 1) % 3;
				VDP_SeekVRAM(0x5C40);
				VDP_WriteVRAM(art_mz_lava_surface + (level_anim[3].frame * 8 * 0x20), 8 * 0x20);
				VDP_SeekVRAM(0x5A40);
				VDP_WriteVRAM(art_mz_lava + (level_anim[3].frame * 16 * 0x20), 16 * 0x20);
			}

			// Animate the background torches.
			if (--level_anim[4].time < 0)
			{
				level_anim[4].time = 7;
				level_anim[4].frame = (level_anim[4].frame + 1) & 3;
				VDP_SeekVRAM(0x5E40);
				VDP_WriteVRAM(art_mz_background_torch + (level_anim[4].frame * 6 * 0x20), 6 * 0x20);
			}
			break;
	}
}
