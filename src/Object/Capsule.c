#include "Game.h"
#include "Level.h"
#include "LevelScroll.h"
#include "LevelCollision.h"
#include "MathUtil.h"

static const uint8_t capsule_map[] = {
	#include "MapCapsule.inc"
};
static const uint8_t animal1[] = {
	#include "MapAnimal1.inc"
};
static const uint8_t animal2[] = {
	#include "MapAnimal2.inc"
};
static const uint8_t animal3[] = {
	#include "MapAnimal3.inc"
};

static void ReleaseAnimal(Object *capsule, int dx, int delay)
{
	Object *a = FindFreeObj();
	if (!a) return;
	a->type = ObjId_Animal;
	a->pos = capsule->pos;
	a->pos.l.x.f.u += dx;
	a->scratch.u16[1] = delay;
}

void Obj_Animal(Object *obj)
{
	static const uint8_t species[6][2] = {{0,5},{2,3},{6,3},{4,5},{4,1},{0,1}};
	static const struct { int16_t vx, vy; const uint8_t *map; } motion[] = {
		{-512,-1024,animal1}, {-512,-768,animal2}, {-384,-768,animal1},
		{-320,-384,animal2}, {-448,-768,animal3}, {-768,-1024,animal2}, {-640,-896,animal3}
	};
	if (!obj->routine)
	{
		unsigned zone = LEVEL_ZONE(level_id);
		if (zone >= 6) { ObjectDelete(obj); return; }
		unsigned id = species[zone][RandomNumber() & 1];
		obj->scratch.u8[0] = id;
		obj->routine = obj->scratch.u16[1] ? 18 : 2;
		obj->tile = (id & 1) ? 0x592 : 0x580;
		obj->mappings = motion[id].map;
		obj->render.b = 5;
		obj->width_pixels = 8;
		obj->y_rad = 12;
		obj->priority = 6;
		obj->frame = 2;
		obj->frame_time.b = 7;
		obj->ysp = -0x400;
		if (obj->routine == 2)
		{
			Object *points = FindFreeObj();
			if (points)
			{
				points->type = ObjId_Points;
				points->frame = obj->scratch.u16[11] / 2;
				points->pos = obj->pos;
			}
		}
	}
	else if (!obj->render.f.on_screen)
	{
		ObjectDelete(obj);
		return;
	}
	else if (obj->routine == 18)
	{
		if (--obj->scratch.u16[1] == 0)
		{
			obj->routine = 2;
			obj->priority = 3;
		}
	}
	else
	{
		unsigned id = obj->scratch.u8[0];
		bool flying = obj->routine != 2 && (id == 1 || id == 5);
		SpeedToPos(obj);
		obj->ysp += flying ? 0x18 : 0x38;
		if (flying && --obj->frame_time.b < 0)
		{
			obj->frame_time.b = 1;
			obj->frame ^= 1;
		}
		if (!flying && obj->routine != 2) obj->frame = obj->ysp < 0;
		if (obj->ysp >= 0)
		{
			int dy = ObjFloorDist(obj, obj->pos.l.x.f.u);
			if (dy < 0)
			{
				obj->pos.l.y.f.u += dy;
				if (obj->routine == 2)
				{
					obj->routine = 4;
					obj->frame = 1;
					obj->xsp = motion[id].vx;
					if (boss_status && (vbla_count & 16))
					{
						obj->xsp = -obj->xsp;
						obj->render.f.x_flip ^= 1;
					}
				}
				obj->ysp = motion[id].vy;
			}
		}
	}
	DisplaySprite(obj);
}

void Obj_Capsule(Object *obj)
{
	static const uint8_t flash[] = {0,2,2,1,3,255};
	if (IS_OFFSCREEN(obj->pos.l.x.f.u))
	{
		ObjectDelete(obj);
		return;
	}
	if (!obj->routine)
	{
		bool button = obj->scratch.u8[0] == 1;
		obj->routine = button ? 4 : 2;
		obj->mappings = capsule_map;
		obj->tile = 0x49D;
		obj->render.b = 4;
		obj->width_pixels = button ? 12 : 32;
		obj->priority = button ? 5 : 4;
		obj->frame = button;
	}
	else if (obj->routine == 2)
	{
		if (boss_status == 7) obj->frame = 2;
		else SolidObject(obj, 43, 24, 24, obj->pos.l.x.f.u, NULL, NULL);
	}
	else if (obj->routine == 4)
	{
		SolidObject(obj, 23, 8, 8, obj->pos.l.x.f.u, NULL, NULL);
		AnimateSprite(obj, flash);
		if (obj->routine_sec)
		{
			obj->routine = 10;
			obj->pos.l.y.f.u += 8;
			obj->scratch.u16[1] = 60;
			time_count = false;
			lock_screen = false;
			lock_ctrl = true;
			jpad1_hold2 = JPAD_RIGHT;
			player->status.p.f.object_stand = false;
			player->status.p.f.in_air = true;
			boss_status = 6;
		}
	}
	else if (obj->routine == 10)
	{
		if (!(vbla_count & 7))
		{
			Object *explosion = FindFreeObj();
			if (explosion)
			{
				unsigned r = RandomNumber();
				explosion->type = ObjId_Explosion;
				explosion->routine = 2;
				explosion->pos = obj->pos;
				explosion->pos.l.x.f.u += (int)((r >> 2) & 63) - 32;
				explosion->pos.l.y.f.u += (r >> 11) & 31;
			}
		}
		if (--obj->scratch.u16[1] == 0)
		{
			boss_status = 7;
			obj->frame = 6;
			obj->routine = 12;
			obj->scratch.u16[1] = 150;
			obj->pos.l.y.f.u += 32;
			for (int i = 0; i < 8; i++) ReleaseAnimal(obj, -28 + i * 7, 154 - i * 8);
		}
	}
	else if (obj->routine == 12)
	{
		if (!(vbla_count & 7)) ReleaseAnimal(obj, (int)(RandomNumber() & 31) - 6, 12);
		if (--obj->scratch.u16[1] == 0) obj->routine = 14;
	}
	else
	{
		for (int i = RESERVED_OBJECTS; i < OBJECTS; i++)
			if (objects[i].type == ObjId_Animal) return;
		GotThroughAct();
		ObjectDelete(obj);
		return;
	}
	DisplaySprite(obj);
}
