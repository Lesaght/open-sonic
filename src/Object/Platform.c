#include "Object.h"

#include "Level.h"
#include "LevelScroll.h"
#include "MathUtil.h"
#include "PLC.h"
#include "Sonic.h"

#include "Macros.h"

void Obj_Null(Object *obj);

static const uint8_t map_platform_ghz[] = {
	0x00, 0x04, 0x00, 0x19,
	0x04,
	0xF4, 0x0B, 0x00, 0x3B, 0xE0,
	0xF4, 0x07, 0x00, 0x3F, 0xF8,
	0xF4, 0x07, 0x00, 0x3F, 0x08,
	0xF4, 0x03, 0x00, 0x47, 0x18,
	0x0A,
	0xF4, 0x0F, 0x00, 0xC5, 0xE0,
	0x04, 0x0F, 0x00, 0xD5, 0xE0,
	0x24, 0x0F, 0x00, 0xD5, 0xE0,
	0x44, 0x0F, 0x00, 0xD5, 0xE0,
	0x64, 0x0F, 0x00, 0xD5, 0xE0,
	0xF4, 0x0F, 0x08, 0xC5, 0x00,
	0x04, 0x0F, 0x08, 0xD5, 0x00,
	0x24, 0x0F, 0x08, 0xD5, 0x00,
	0x44, 0x0F, 0x08, 0xD5, 0x00,
	0x64, 0x0F, 0x08, 0xD5, 0x00,
};

static const uint8_t map_platform_syz[] = {
	0x00, 0x02,
	0x03,
	0xF6, 0x0B, 0x00, 0x49, 0xE0,
	0xF6, 0x07, 0x00, 0x51, 0xF8,
	0xF6, 0x0B, 0x00, 0x55, 0x08,
};

static const uint8_t map_platform_slz[] = {
	0x00, 0x02,
	0x02,
	0xF8, 0x0F, 0x00, 0x21, 0xE0,
	0xF8, 0x0F, 0x00, 0x21, 0x00,
};

static const uint8_t map_swing_platform[] = {
	#include "MapSwingGHZ.inc"
};

static const uint8_t map_swing_platform_slz[] = {
	#include "MapSwingSLZ.inc"
};

static const uint8_t map_swing_spikeball[] = {
	#include "MapSpikeBall.inc"
};

typedef struct
{
	uint8_t subtype;
	uint8_t nudge;
	uint16_t delay;
	int32_t raw_y;
	int16_t orig_x;
	int16_t orig_y;
} Scratch_BasicPlatform;

typedef struct
{
	uint8_t children;
	uint8_t child_index[16];
	int16_t orig_y;
	int16_t orig_x;
	uint8_t radius;
} Scratch_SwingPlatform;

static uint8_t OscillationValue(uint8_t index)
{
	return (uint8_t)(oscillatory.state[index][0] >> 8);
}

static const uint8_t *PlatformMappings(void)
{
	switch (LEVEL_ZONE(level_id))
	{
		case ZoneId_SYZ: return map_platform_syz;
		case ZoneId_SLZ: return map_platform_slz;
		default:         return map_platform_ghz;
	}
}

void Obj_BasicPlatform(Object *obj)
{
	Scratch_BasicPlatform *scratch = (Scratch_BasicPlatform*)&obj->scratch;
	int16_t previous_x;

	if (obj->routine == 0)
	{
		obj->routine = 2;
		obj->mappings = PlatformMappings();
		obj->tile = TILE_MAP(0, 2, 0, 0, 0);
		obj->render.b = 0;
		obj->render.f.align_fg = true;
		obj->priority = 4;
		obj->width_pixels = 32;
		scratch->raw_y = obj->pos.l.y.v;
		scratch->orig_x = obj->pos.l.x.f.u;
		scratch->orig_y = obj->pos.l.y.f.u;
		obj->angle = 0x80;
		obj->frame = scratch->subtype == 0x0A;

		/* SLZ uses the same object ID for its falling platforms. */
		if (LEVEL_ZONE(level_id) == ZoneId_SLZ)
			scratch->subtype = 3;
	}

	if (obj->routine == 6)
	{
		ObjectDelete(obj);
		return;
	}

	if (obj->routine == 2)
	{
		if (scratch->nudge)
			scratch->nudge -= 4;
		PlatformObject(obj, 32);
	}
	else if (obj->routine == 4)
	{
		if (scratch->nudge != 0x40)
			scratch->nudge += 4;
		ExitPlatform(obj, 32, 32, NULL);
	}

	previous_x = obj->pos.l.x.f.u;
	switch (scratch->subtype & 0x0F)
	{
		case 1: /* right, then left */
			obj->pos.l.x.f.u = scratch->orig_x + (int16_t)obj->angle - 0x40;
			break;
		case 2: /* down, then up */
			scratch->raw_y = (int32_t)(scratch->orig_y + (int16_t)obj->angle - 0x40) << 16;
			break;
		case 3: /* fall half a second after Sonic lands */
			if (scratch->delay == 0)
			{
				if (obj->status.o.f.player_stand)
					scratch->delay = 30;
			}
			else if (--scratch->delay == 0)
			{
				scratch->delay = 32;
				scratch->subtype++;
			}
			break;
		case 4: /* falling platform */
			if (scratch->delay && --scratch->delay == 0)
			{
				if (obj->status.o.f.player_stand)
				{
					player->status.p.f.in_air = true;
					player->status.p.f.object_stand = false;
					obj->status.o.f.player_stand = false;
					player->routine = 2;
					player->ysp = obj->ysp;
				}
				obj->routine = 8;
			}
			scratch->raw_y += (int32_t)obj->ysp << 8;
			obj->ysp += 0x38;
			if ((scratch->raw_y >> 16) > (int32_t)limit_btm2 + 224)
				obj->routine = 6;
			break;
		case 5: /* left, then right */
			obj->pos.l.x.f.u = scratch->orig_x + 0x40 - (int16_t)obj->angle;
			break;
		case 6: /* up, then down */
			scratch->raw_y = (int32_t)(scratch->orig_y + 0x40 - (int16_t)obj->angle) << 16;
			break;
		case 7: /* rise one second after the assigned button */
			if (scratch->delay == 0)
			{
				if (f_switch[scratch->subtype >> 4])
					scratch->delay = 60;
			}
			else if (--scratch->delay == 0)
				scratch->subtype++;
			break;
		case 8: /* rise 0x200 pixels, then become stationary */
			scratch->raw_y -= 2 << 16;
			if ((scratch->raw_y >> 16) == scratch->orig_y - 0x200)
				scratch->subtype = 0;
			break;
		case 0x0A: /* tall GHZ2 platform */
			scratch->raw_y = (int32_t)(scratch->orig_y + (((int16_t)obj->angle - 0x40) >> 1)) << 16;
			break;
		case 0x0B: /* slow down, then up */
			scratch->raw_y = (int32_t)(scratch->orig_y + (int16_t)OscillationValue(3) - 0x30) << 16;
			break;
		case 0x0C: /* slow up, then down */
			scratch->raw_y = (int32_t)(scratch->orig_y + 0x30 - (int16_t)OscillationValue(3)) << 16;
			break;
	}

	obj->angle = OscillationValue(6);
	if (obj->routine == 6)
	{
		ObjectDelete(obj);
		return;
	}

	obj->pos.l.y.v = scratch->raw_y + (int32_t)GetSin(scratch->nudge) * 0x400;
	if (obj->status.o.f.player_stand)
		MvSonicOnPtfm(obj, obj->pos.l.y.f.u - 8, previous_x);

	if (IS_OFFSCREEN(scratch->orig_x))
		ObjectDelete(obj);
	else
		DisplaySprite(obj);
}

static void SwingPlatformSolid(Object *obj, uint16_t width, uint16_t height)
{
	if (player->ysp < 0)
		return;
	int16_t x_off = player->pos.l.x.f.u - obj->pos.l.x.f.u + width;
	if (x_off >= 0 && x_off < (int16_t)(width << 1))
		Platform3(obj, obj->pos.l.y.f.u - height);
}

void Obj_SwingPlatform(Object *obj)
{
	Scratch_SwingPlatform *scratch = (Scratch_SwingPlatform*)&obj->scratch;
	ZoneId zone = LEVEL_ZONE(level_id);
	uint16_t half_width = 24;
	uint16_t height = 8;

	if (zone != ZoneId_GHZ && zone != ZoneId_MZ && zone != ZoneId_SLZ && zone != ZoneId_SBZ)
	{
		Obj_Null(obj);
		return;
	}

	if (obj->routine == 10)
	{
		DisplaySprite(obj);
		return;
	}

	if (obj->routine == 0)
	{
		const uint8_t links = scratch->children & 0x0F;

		obj->routine = 2;
		obj->mappings = map_swing_platform;
		obj->tile = TILE_MAP(0, 2, 0, 0, 0x380);
		if (zone == ZoneId_SLZ)
		{
			obj->mappings = map_swing_platform_slz;
			obj->tile = TILE_MAP(0, 2, 0, 0, 0x3DC);
			obj->width_pixels = 32;
			obj->col_type = 0x99; /* 64x16 damaging swing */
			half_width = 32;
			height = 16;
		}
		else if (zone == ZoneId_SBZ)
		{
			obj->mappings = map_swing_spikeball;
			obj->tile = TILE_MAP(0, 0, 0, 0, 0x391);
			obj->routine = 12;
			obj->width_pixels = 24;
			obj->col_type = 0x86; /* 32x32 damaging spike ball */
		}
		obj->render.b = 0;
		obj->render.f.align_fg = true;
		obj->priority = 3;
		if (zone != ZoneId_SLZ)
			obj->width_pixels = 24;
		scratch->children = 0;
		scratch->orig_y = obj->pos.l.y.f.u;
		scratch->orig_x = obj->pos.l.x.f.u;
		scratch->radius = (uint8_t)(links * 16 + 8);

		/* The original has one more child than the low subtype nibble: the
		 * final child is the stationary chain anchor at radius zero. */
		for (uint8_t i = 0; i <= links && scratch->children < 16; i++)
		{
			Object *child = FindFreeObj();
			if (child == NULL)
				break;

			scratch->child_index[scratch->children++] = child - objects;
			child->type = obj->type;
			child->routine = 10;
			child->mappings = obj->mappings;
			child->tile = obj->tile;
			child->render.b = 0;
			child->render.f.align_fg = true;
			child->priority = 4;
			child->width_pixels = 8;
			/* GHZ/MZ/SLZ chains use the grey palette line, while the
			 * platform and the fixed anchor retain their original line. */
			child->tile &= ~0x4000;
			child->frame = 1;
			child->scratch.u8[0] = (uint8_t)(links * 16 - i * 16);
			if (child->scratch.u8[0] == 0)
			{
				child->frame = 2;
				child->priority = 3;
				child->tile |= 0x4000;
			}
		}
	}

	if (zone == ZoneId_SLZ)
	{
		half_width = 32;
		height = 16;
	}

	int16_t previous_x = obj->pos.l.x.f.u;
	if (obj->routine == 2)
		SwingPlatformSolid(obj, half_width, height);
	else if (obj->routine == 4)
		ExitPlatform(obj, half_width, half_width, NULL);

	uint8_t swing_angle = OscillationValue(6);
	if (obj->status.o.f.x_flip)
		swing_angle = (uint8_t)(0x80 - swing_angle);
	const int16_t sin = GetSin(swing_angle);
	const int16_t cos = GetCos(swing_angle);
	obj->pos.l.x.f.u = scratch->orig_x + ((scratch->radius * cos) >> 8);
	obj->pos.l.y.f.u = scratch->orig_y + ((scratch->radius * sin) >> 8);

	for (uint8_t i = 0; i < scratch->children; i++)
	{
		Object *child = objects + scratch->child_index[i];
		const uint8_t child_radius = child->scratch.u8[0];
		child->pos.l.x.f.u = scratch->orig_x + ((child_radius * cos) >> 8);
		child->pos.l.y.f.u = scratch->orig_y + ((child_radius * sin) >> 8);
	}

	if (obj->status.o.f.player_stand)
		MvSonicOnPtfm(obj, obj->pos.l.y.f.u - height - 1, previous_x);

	DisplaySprite(obj);
	if (IS_OFFSCREEN(scratch->orig_x))
	{
		for (uint8_t i = 0; i < scratch->children; i++)
			ObjectDelete(objects + scratch->child_index[i]);
		ObjectDelete(obj);
	}
}
