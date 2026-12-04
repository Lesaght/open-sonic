#include "Level.h"
#include "LevelScroll.h"
#include "Object/Sonic.h"
#include "Backend/Sound.h"
#include "MathUtil.h"

static const uint8_t circle_map[] = {
	#include "MapCircle.inc"
};
static const uint8_t spike_ball_map[] = {
	#include "MapSpikeBall.inc"
};
static const uint8_t pylon_map[] = {
	#include "MapPylon.inc"
};

void Obj_Pylon(Object *obj)
{
	obj->mappings = pylon_map;
	obj->tile = 0x83CC;
	obj->render.b = 0;
	obj->width_pixels = 16;
	obj->pos.s.x = -(scrpos_x.v >> 15);
	obj->pos.s.y = 256 - ((scrpos_y.v >> 15) & 63);
	DisplaySprite(obj);
}

void Obj_LavaTag(Object *obj)
{
	static const uint8_t damage[] = {0x96,0x94,0x95};
	if (IS_OFFSCREEN(obj->pos.l.x.f.u)) { ObjectDelete(obj); return; }
	obj->render.f.on_screen = true;
	if (obj->scratch.u8[0] < sizeof(damage)) obj->col_type = damage[obj->scratch.u8[0]];
}

void Obj_CirclingPlatform(Object *obj)
{
	if (!obj->routine)
	{
		obj->routine = 2;
		obj->render.b = 4;
		obj->width_pixels = 24;
		obj->priority = 4;
		obj->tile = 0x4000;
		obj->mappings = circle_map;
		obj->scratch.s16[1] = obj->pos.l.x.f.u;
		obj->scratch.s16[2] = obj->pos.l.y.f.u;
	}
	int previous = obj->pos.l.x.f.u;
	if (obj->routine == 2) PlatformObject(obj, 24);
	else ExitPlatform(obj, 24, 24, NULL);
	int dx = (oscillatory.state[8][0] >> 8) - 0x50;
	int dy = (oscillatory.state[9][0] >> 8) - 0x50;
	const uint8_t subtype = obj->scratch.u8[0];
	if (subtype & 1) { dx = -dx; dy = -dy; }
	if (subtype & 2) { int tmp = dx; dx = dy; dy = -tmp; }
	if (subtype & 4) dx = -dx;
	obj->pos.l.x.f.u = obj->scratch.s16[1] + dx;
	obj->pos.l.y.f.u = obj->scratch.s16[2] + dy;
	if (obj->status.o.f.player_stand)
		MvSonicOnPtfm(obj, obj->pos.l.y.f.u - 9, previous);
	if (IS_OFFSCREEN(obj->scratch.s16[1])) ObjectDelete(obj);
	else DisplaySprite(obj);
}

void Obj_BigSpikeBall(Object *obj)
{
	unsigned subtype = obj->scratch.u8[0];
	if (!obj->routine)
	{
		obj->routine = 2;
		obj->render.b = 4;
		obj->mappings = spike_ball_map;
		obj->width_pixels = 24;
		obj->priority = 4;
		obj->col_type = 0x86;
		obj->tile = 0x396;
		obj->scratch.s16[1] = obj->pos.l.x.f.u;
		obj->scratch.s16[2] = obj->pos.l.y.f.u;
		obj->scratch.u16[3] = (obj->status.o.b & 3) << 14;
	}
	int offset = oscillatory.state[3][0] >> 8;
	switch (subtype & 7)
	{
		case 1:
			if (obj->status.o.f.x_flip) offset = 0x60-offset;
			obj->pos.l.x.f.u = obj->scratch.s16[1]-offset;
			break;
		case 2:
			if (obj->status.o.f.x_flip) offset = 0x80-offset;
			obj->pos.l.y.f.u = obj->scratch.s16[2]-offset;
			break;
		case 3:
			obj->scratch.u16[3] += (int8_t)(subtype & 0xF0) * 8;
			obj->pos.l.x.f.u = obj->scratch.s16[1] + ((80 * GetCos(obj->scratch.u16[3] >> 8)) >> 8);
			obj->pos.l.y.f.u = obj->scratch.s16[2] + ((80 * GetSin(obj->scratch.u16[3] >> 8)) >> 8);
			break;
	}
	if (IS_OFFSCREEN(obj->scratch.s16[1])) ObjectDelete(obj);
	else DisplaySprite(obj);
}

static const uint8_t helix_map[] = {
	#include "MapHelix.inc"
};
static const uint8_t wall_map[] = {
	#include "MapWall.inc"
};
static const uint8_t barrier_map[] = {
	#include "MapBarrier.inc"
};
static const uint8_t light_map[] = {
	#include "MapLight.inc"
};
static const uint8_t jaws_map[] = {
	#include "MapJaws.inc"
};

void Obj_SpikeHelix(Object *obj)
{
	if (!obj->routine)
	{
		const int spikes = obj->scratch.u8[0];
		obj->scratch.s16[1] = obj->pos.l.x.f.u;
		obj->render.b = 4;
		obj->tile = TILE_MAP(0, 2, 0, 0, 0x398);
		obj->mappings = helix_map;
		obj->priority = 3;
		obj->width_pixels = 8;
		obj->routine = 2;
		obj->scratch.u8[0] = spikes / 2;
		for (int i = 0; i < spikes; i++)
		{
			if (i == spikes / 2) continue;
			Object *child = FindFreeObj();
			if (!child) break;
			*child = *obj;
			child->respawn_index = 0;
			child->pos.l.x.f.u += (i - spikes / 2) * 16;
			child->scratch.u8[0] = i;
		}
	}
	if (IS_OFFSCREEN(obj->scratch.s16[1]))
	{
		ObjectDelete(obj);
		return;
	}
	obj->frame = (sprite_anim[0].frame + obj->scratch.u8[0]) & 7;
	obj->col_type = obj->frame == 0 ? 0x84 : 0;
	DisplaySprite(obj);
}

void Obj_SpinningLight(Object *obj)
{
	if (!obj->routine)
	{
		obj->routine = 2;
		obj->render.b = 4;
		obj->priority = 6;
		obj->width_pixels = 16;
		obj->mappings = light_map;
	}
	if (--obj->frame_time.b < 0)
	{
		obj->frame_time.b = 7;
		obj->frame = (obj->frame + 1) % 6;
	}
	RememberState(obj);
}

void Obj_Jaws(Object *obj)
{
	static const uint8_t swim[] = {0, 2, 7, 0, 1, 2, 3, 0xFF};
	if (!obj->routine)
	{
		obj->routine = 2;
		obj->render.f.align_fg = true;
		obj->mappings = jaws_map;
		obj->tile = TILE_MAP(0, 1, 0, 0, 0x486);
		obj->priority = 4;
		obj->col_type = 0x0A;
		obj->width_pixels = 16;
		obj->scratch.s16[1] = obj->scratch.u8[0] * 64 - 1;
		obj->scratch.s16[2] = obj->scratch.s16[1];
		obj->xsp = obj->status.o.f.x_flip ? 0x40 : -0x40;
	}
	if (--obj->scratch.s16[1] < 0)
	{
		obj->scratch.s16[1] = obj->scratch.s16[2];
		obj->xsp = -obj->xsp;
		obj->status.o.f.x_flip ^= 1;
		obj->prev_anim = 1;
	}
	AnimateSprite(obj, swim);
	SpeedToPos(obj);
	RememberState(obj);
}

void Obj_InvisibleBarrier(Object *obj)
{
	const uint8_t subtype = obj->scratch.u8[0];
	const int h = ((subtype & 15) + 1) * 8;
	if (!obj->routine)
	{
		obj->routine = 2;
		obj->width_pixels = ((subtype >> 4) + 1) * 8;
		obj->render.f.align_fg = true;
		obj->tile = TILE_MAP(1, 0, 0, 0, 0x680);
		obj->mappings = barrier_map;
	}
	if (IS_OFFSCREEN(obj->pos.l.x.f.u))
		ObjectDelete(obj);
	else
	{
		int x = obj->pos.l.x.f.u - scrpos_x.f.u;
		int y = obj->pos.l.y.f.u - scrpos_y.f.u;
		if (x >= 0 && x < SCREEN_WIDTH && y >= 0 && y < SCREEN_HEIGHT)
			SolidObject(obj, obj->width_pixels + 11, h, h + 1, obj->pos.l.x.f.u, NULL, NULL);
		if (debug_use) DisplaySprite(obj);
	}
}

void Obj_SmashWall(Object *obj)
{
	if (!obj->routine)
	{
		obj->routine = 2;
		obj->render.b = 4;
		obj->priority = 4;
		obj->width_pixels = 16;
		obj->mappings = wall_map;
		obj->frame = obj->scratch.u8[0];
		obj->tile = TILE_MAP(0, 2, 0, 0, 0x50F);
	}
	if (obj->routine == 2)
	{
		int16_t speed = player->xsp;
		SolidObject(obj, 27, 32, 32, obj->pos.l.x.f.u, NULL, NULL);
		if (!obj->status.o.f.player_push || player->anim != SonAnimId_Roll ||
			(speed > -0x480 && speed < 0x480))
		{
			RememberState(obj);
			return;
		}
		player->xsp = player->inertia = speed;
		player->pos.l.x.f.u += 4;
		bool right = player->pos.l.x.f.u > obj->pos.l.x.f.u;
		if (!right) player->pos.l.x.f.u -= 8;
		player->status.p.f.pushing = obj->status.o.f.player_push = false;
		const int frame = obj->frame * 2;
		const uint8_t *piece = wall_map + (wall_map[frame] << 8) + wall_map[frame+1] + 1;
		static const int16_t velocity[8][2] = {
			{0x400,-0x500},{0x600,-0x100},{0x600,0x100},{0x400,0x500},
			{0x600,-0x600},{0x800,-0x200},{0x800,0x200},{0x600,0x600}
		};
		for (int i = 0; i < 8; i++, piece += 5)
		{
			Object *fragment = i ? FindNextFreeObj(obj) : obj;
			if (!fragment) break;
			if (i)
			{
				*fragment = *obj;
				fragment->respawn_index = 0;
			}
			fragment->routine = 4;
			fragment->render.f.raw_mappings = true;
			fragment->mappings = piece;
			int index = right ? i : i ^ 4;
			fragment->xsp = right ? velocity[index][0] : -velocity[index][0];
			fragment->ysp = velocity[index][1];
		}
		Sound_PlaySfx(0xCB);
	}
	if (!obj->render.f.on_screen)
		ObjectDelete(obj);
	else
	{
		SpeedToPos(obj);
		obj->ysp += 0x70;
		DisplaySprite(obj);
	}
}
