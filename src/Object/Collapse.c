#include "Level.h"
#include "LevelScroll.h"
#include "Object/Sonic.h"
#include "Backend/Sound.h"

static const uint8_t ledge_map[] = {
	#include "MapLedge.inc"
};
static const uint8_t floor_map[] = {
	#include "MapFloor.inc"
};

static void BreakPlatform(Object *obj, bool ledge)
{
	static const uint8_t ledge_delay[] = {28,24,20,16,26,22,18,14,10,6,24,20,16,12,8,4,22,18,14,10,6,2,20,16,12};
	static const uint8_t floor_delay[][8] = {{30,22,14,6,26,18,10,2},{22,30,26,18,6,14,10,2}};
	const uint8_t *delay = ledge ? ledge_delay : floor_delay[obj->scratch.u8[0] & 1];
	const int index = (obj->frame + (ledge ? 2 : 1)) * 2;
	const uint8_t *piece = obj->mappings + (obj->mappings[index] << 8) + obj->mappings[index+1];
	int count = *piece++;
	for (int i = 0; i < count; i++, piece += 5)
	{
		Object *frag = i ? FindNextFreeObj(obj) : obj;
		if (!frag) break;
		if (i)
		{
			*frag = *obj;
			frag->status.o.f.player_stand = false;
			frag->respawn_index = 0;
		}
		frag->routine = 6;
		frag->render.f.raw_mappings = true;
		frag->mappings = piece;
		frag->scratch.u8[1] = delay[i];
	}
	Sound_PlaySfx(0xB9);
	DisplaySprite(obj);
}

void Obj_CollapsingPlatform(Object *obj)
{
	const bool ledge = obj->type == ObjId_CollapseLedge;
	const int width = ledge ? 48 : 32;
	const int px = player->pos.l.x.f.u - obj->pos.l.x.f.u + width;
	int height = 8;
	if (!obj->routine)
	{
		obj->routine = 2;
		obj->mappings = ledge ? ledge_map : floor_map;
		int tile = 0;
		if (!ledge)
		{
			switch (LEVEL_ZONE(level_id))
			{
				case ZoneId_SLZ: tile = 0x4E0; obj->frame = 2; break;
				case ZoneId_SBZ: tile = 0x3F5; break;
				default: tile = 0x2B8; break;
			}
		}
		else obj->frame = obj->scratch.u8[0];
		obj->tile = TILE_MAP(0, 2, 0, 0, tile);
		obj->render.f.align_fg = true;
		obj->render.f.yrad_height = ledge;
		obj->y_rad = ledge ? 56 : 0;
		obj->width_pixels = ledge ? 48 : 68;
		obj->priority = 4;
		obj->scratch.u8[1] = 7;
	}
	if (ledge)
	{
		int sample = px / 2;
		if (obj->render.f.x_flip) sample = width - 1 - sample;
		height = sample < 8 ? 32 : sample >= 38 ? 48 : 33 + (sample - 8) / 2;
	}
	if (obj->routine == 6)
	{
		if (obj->scratch.u8[1])
		{
			obj->scratch.u8[1]--;
			if (obj->status.o.f.player_stand)
			{
				if (px < 0 || px >= 2*width || player->status.p.f.in_air || !obj->scratch.u8[1])
				{
					player->status.p.f.object_stand = false;
					obj->status.o.f.player_stand = false;
				}
				else MvSonicOnPtfm(obj, obj->pos.l.y.f.u - height, obj->pos.l.x.f.u);
			}
		}
		else
		{
			if (!obj->render.f.on_screen) { ObjectDelete(obj); return; }
			ObjectFall(obj);
		}
		DisplaySprite(obj);
		return;
	}
	if (obj->routine == 4) obj->scratch.u8[2] = 1;
	if (obj->scratch.u8[2] && !obj->scratch.u8[1]--)
	{
		BreakPlatform(obj, ledge);
		return;
	}
	if (obj->routine == 2 && player->ysp >= 0 && px >= 0 && px < 2*width)
	{
		Platform3(obj, obj->pos.l.y.f.u - height);
		if (!ledge && (obj->scratch.u8[0] & 128) && obj->status.o.f.player_stand)
			obj->render.f.x_flip = px < width;
	}
	else if (obj->routine == 4 && !ExitPlatform(obj,width,width,NULL))
		MvSonicOnPtfm(obj,obj->pos.l.y.f.u-height,obj->pos.l.x.f.u);
	RememberState(obj);
}
