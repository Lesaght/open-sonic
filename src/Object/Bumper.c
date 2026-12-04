#include "Object.h"

#include "Level.h"
#include "LevelScroll.h"
#include "MathUtil.h"
#include "Object/Sonic.h"
#include "Backend/Sound.h"

/* SYZ bumper mapping and animation are copied from the original disassembly. */
static const uint8_t map_bumper[] = {
	#include "Resource/Mappings/Bumper.h"
};

static const uint8_t anim_bumper[] = {
	0x00, 0x04, 0x00, 0x08,
	15, 0, 0xFF, 0,
	3, 1, 2, 1, 2, 0xFD, 0,
};

static const uint8_t map_points[] = {
	#include "MapPoints.inc"
};

void Obj_Points(Object *obj)
{
	if (!obj->routine)
	{
		obj->routine = 2;
		obj->mappings = map_points;
		obj->tile = TILE_MAP(0, 1, 0, 0, 0x797);
		obj->render.f.align_fg = true;
		obj->priority = 1;
		obj->width_pixels = 8;
		obj->ysp = -0x300;
	}
	if (obj->ysp >= 0)
		ObjectDelete(obj);
	else
	{
		SpeedToPos(obj);
		obj->ysp += 0x18;
		DisplaySprite(obj);
	}
}

void Obj_Bumper(Object *obj)
{
	if (obj->routine == 0)
	{
		obj->routine = 2;
		obj->mappings = map_bumper;
		obj->tile = TILE_MAP(0, 0, 0, 0, 0x380);
		obj->render.b = 0;
		obj->render.f.align_fg = true;
		obj->width_pixels = 16;
		obj->priority = 1;
		obj->col_type = 0xD7; /* 16x16 alternate special collision */
	}

	if (obj->col_property)
	{
		int16_t sin, cos;
		obj->col_property = 0;

		const uint16_t angle = CalcAngle(
			obj->pos.l.x.f.u - player->pos.l.x.f.u,
			obj->pos.l.y.f.u - player->pos.l.y.f.u);
		CalcSine((uint8_t)angle, &sin, &cos);
		player->xsp = (int16_t)(((int32_t)cos * -0x700 >> 8));
		player->ysp = (int16_t)(((int32_t)sin * -0x700 >> 8));
		player->status.p.f.in_air = true;
		player->status.p.f.roll_jump = false;
		player->status.p.f.pushing = false;
		((Scratch_Sonic*)&player->scratch)->jumping = false;

		obj->anim = 1;
		Sound_PlaySfx(0xB4);
		if (!obj->respawn_index || (objstate[obj->respawn_index] & 0x7F) < 10)
		{
			if (obj->respawn_index)
				objstate[obj->respawn_index]++;
			AddPoints(1);
			Object *points = FindFreeObj();
			if (points)
			{
				points->type = ObjId_Points;
				points->frame = 4;
				points->pos = obj->pos;
			}
		}
	}

	AnimateSprite(obj, anim_bumper);
	RememberState(obj);
}
