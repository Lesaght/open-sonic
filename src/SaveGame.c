#include "SaveGame.h"
#include "StageList.h"
#include "Backend/SDL2/Storage.h"
#include "Game.h"
#include "Level.h"
#include "SpecialStage.h"
#include <string.h>

// Every field in the on-disk format has byte alignment and a fixed width.
typedef struct { uint8_t bytes[2]; } Word;
typedef struct { uint8_t bytes[4]; } LongWord;
typedef struct {
	uint8_t signature[4], zone, act, special, next_special;
	uint8_t lives, continues, emeralds, gems[6], lamp, ring_rewards;
	LongWord score, next_life;
	Word spawn_x, spawn_y, rings, bottom, fg_x, fg_y, bg_x, bg_y, bg2_x, bg2_y, bg3_x, bg3_y, water_y;
	uint8_t minutes, seconds, frames, dle, water_routine, water_state;
	uint8_t object_state[0x100];
} SaveData;
typedef struct { SaveData data; LongWord checksum; } SaveFile;

static SaveData loaded;
static bool active, restoring_lamp;
static uint8_t active_slot;
static const char legacy_filename[] = "progress.bin";

static const char *SlotFilename(uint8_t slot)
{
	static const char *const names[SAVE_SLOT_COUNT] = {
		"progress-1.bin", "progress-2.bin", "progress-3.bin"
	};
	return slot < SAVE_SLOT_COUNT ? names[slot] : names[0];
}

static Word Pack16(uint16_t v) { return (Word){{(uint8_t)v, (uint8_t)(v >> 8)}}; }
static uint16_t Unpack16(Word v) { return v.bytes[0] | (uint16_t)v.bytes[1] << 8; }
static LongWord Pack32(uint32_t v)
{
	return (LongWord){{(uint8_t)v, (uint8_t)(v >> 8), (uint8_t)(v >> 16), (uint8_t)(v >> 24)}};
}
static uint32_t Unpack32(LongWord v)
{
	return (uint32_t)v.bytes[0] | (uint32_t)v.bytes[1] << 8 |
	       (uint32_t)v.bytes[2] << 16 | (uint32_t)v.bytes[3] << 24;
}

static uint32_t Checksum(const SaveData *data)
{
	const uint8_t *bytes = (const uint8_t *)data;
	uint32_t hash = 2166136261u;
	for (size_t i = 0; i < sizeof(*data); i++) hash = (hash ^ bytes[i]) * 16777619u;
	return hash;
}

static bool Valid(const SaveFile *file)
{
	const SaveData *d = &file->data;
	if (memcmp(d->signature, "SCP1", 4) || Unpack32(file->checksum) != Checksum(d)) return false;
	/* A slot may only point at a stage the game can actually load, and the
	 * stage table is the single place that decides what those pairs are. This
	 * keeps the label shown in the save list identical to the level played. */
	if (StageList_Find(d->zone, d->act) < 0 ||
	    d->special > 1 || d->next_special >= 6 || !d->lives || d->emeralds > 6 ||
	    d->minutes > 9 || d->seconds >= 60 || d->frames >= 60) return false;
	unsigned seen = 0;
	for (int i = 0; i < d->emeralds; i++) {
		if (d->gems[i] >= 6 || (seen & (1u << d->gems[i]))) return false;
		seen |= 1u << d->gems[i];
	}
	return true;
}

static bool ReadFile(const char *filename, SaveData *data)
{
	SaveFile file;
	if (!Storage_Read(filename, &file, sizeof(file)) || !Valid(&file)) return false;
	*data = file.data;
	return true;
}

bool SaveGame_ReadSlot(uint8_t slot, uint8_t *zone, uint8_t *act)
{
	SaveData data;
	if (slot >= SAVE_SLOT_COUNT || !ReadFile(SlotFilename(slot), &data)) {
		// Versions before save slots used progress.bin. Treat it as slot 1.
		if (slot != 0 || !ReadFile(legacy_filename, &data)) return false;
	}
	*zone = data.special ? 6 : data.zone;
	*act = data.special ? data.next_special : data.act;
	return true;
}

bool SaveGame_DeleteSlot(uint8_t slot)
{
	if (slot >= SAVE_SLOT_COUNT) return false;
	bool deleted = Storage_Delete(SlotFilename(slot));
	if (slot == 0) deleted = Storage_Delete(legacy_filename) && deleted;
	if (slot == active_slot) {
		memset(&loaded, 0, sizeof(loaded));
		active = false;
		restoring_lamp = false;
	}
	return deleted;
}

void SaveGame_SelectSlot(uint8_t slot)
{
	active_slot = slot < SAVE_SLOT_COUNT ? slot : 0;
	memset(&loaded, 0, sizeof(loaded));
	SaveGame_Read(NULL, NULL);
}

uint8_t SaveGame_GetSlot(void)
{
	return active_slot;
}

bool SaveGame_Read(uint8_t *zone, uint8_t *act)
{
	if (active_slot >= SAVE_SLOT_COUNT || !ReadFile(SlotFilename(active_slot), &loaded)) {
		if (active_slot != 0 || !ReadFile(legacy_filename, &loaded)) {
			memset(&loaded, 0, sizeof(loaded));
			return false;
		}
	}
	if (zone) *zone = loaded.special ? 6 : loaded.zone;
	if (act) *act = loaded.special ? loaded.next_special : loaded.act;
	return true;
}

void SaveGame_SetActive(bool value)
{
	active = value;
	restoring_lamp = false;
}

void SaveGame_NewRun(void)
{
	SaveGame_SetActive(true);
	memset(&loaded, 0, sizeof(loaded));
}

static void Save(bool special, bool checkpoint)
{
	if (!active || demo || !lives) return;
	SaveFile file = {0};
	SaveData *d = &file.data;
	if (special && memcmp(loaded.signature, "SCP1", 4) == 0 &&
	    loaded.zone == LEVEL_ZONE(level_id) && loaded.act == LEVEL_ACT(level_id))
		*d = loaded;
	memcpy(d->signature, "SCP1", 4);
	d->zone = LEVEL_ZONE(level_id);
	d->act = LEVEL_ACT(level_id);
	d->special = special;
	d->next_special = special ? ss_current_stage : last_special;
	d->lives = lives;
	d->continues = continues;
	d->emeralds = emeralds;
	memcpy(d->gems, emerald_list, sizeof(d->gems));
	d->score = Pack32(score);
	d->next_life = Pack32(score_life);
	if (checkpoint) {
		d->lamp = last_lamp;
		d->ring_rewards = life_num;
		d->spawn_x = Pack16(lamp_state.spawn.x);
		d->spawn_y = Pack16(lamp_state.spawn.y);
		d->rings = Pack16(lamp_state.rings);
		d->minutes = lamp_state.time.min;
		d->seconds = lamp_state.time.sec;
		d->frames = lamp_state.time.frame;
		d->dle = lamp_state.dle;
		d->bottom = Pack16(lamp_state.limitbtm);
		d->fg_x = Pack16(lamp_state.foreground.x);
		d->fg_y = Pack16(lamp_state.foreground.y);
		d->bg_x = Pack16(lamp_state.background.x);
		d->bg_y = Pack16(lamp_state.background.y);
		d->bg2_x = Pack16(lamp_state.background2.x);
		d->bg2_y = Pack16(lamp_state.background2.y);
		d->bg3_x = Pack16(lamp_state.background3.x);
		d->bg3_y = Pack16(lamp_state.background3.y);
		d->water_y = Pack16(lamp_state.water_level.pos);
		d->water_routine = lamp_state.water_level.routine;
		d->water_state = lamp_state.water_level.state;
		memcpy(d->object_state, objstate, sizeof(d->object_state));
	}
	file.checksum = Pack32(Checksum(d));
	if (Valid(&file) && Storage_Write(SlotFilename(active_slot), &file, sizeof(file)))
		loaded = *d;
}

void SaveGame_AtLevelStart(void)
{
	if ((gamemode & 0x7f) == GameMode_Level && (!last_lamp || loaded.special))
		Save(false, last_lamp != 0);
}

void SaveGame_AtCheckpoint(void)
{
	if (gamemode == GameMode_Level && last_lamp) Save(false, true);
}

void SaveGame_AtSpecialStart(void)
{
	// Persist the layout SS_Load selected, including any stages it skipped.
	Save(true, false);
}

void SaveGame_Resume(void)
{
	const SaveData *d = &loaded;
	SaveGame_SetActive(true);
	demo = 0;
	gamemode = d->special ? GameMode_Special : GameMode_Level;
	level_id = LEVEL_ID(d->zone, d->act);
	last_special = d->next_special;
	lives = d->lives;
	continues = d->continues;
	score = Unpack32(d->score);
	score_life = Unpack32(d->next_life);
	emeralds = d->emeralds;
	memset(emerald_list, 0, sizeof(emerald_list));
	memcpy(emerald_list, d->gems, sizeof(d->gems));
	last_lamp = prev_lamp = d->lamp;
	lamp_state = (CheckpointState){0};
	lamp_state.spawn.x = Unpack16(d->spawn_x);
	lamp_state.spawn.y = Unpack16(d->spawn_y);
	lamp_state.rings = Unpack16(d->rings);
	lamp_state.time = (LevelTime){0, d->minutes, d->seconds, d->frames};
	lamp_state.dle = d->dle;
	lamp_state.limitbtm = Unpack16(d->bottom);
	lamp_state.foreground.x = Unpack16(d->fg_x);
	lamp_state.foreground.y = Unpack16(d->fg_y);
	lamp_state.background.x = Unpack16(d->bg_x);
	lamp_state.background.y = Unpack16(d->bg_y);
	lamp_state.background2.x = Unpack16(d->bg2_x);
	lamp_state.background2.y = Unpack16(d->bg2_y);
	lamp_state.background3.x = Unpack16(d->bg3_x);
	lamp_state.background3.y = Unpack16(d->bg3_y);
	lamp_state.water_level.pos = Unpack16(d->water_y);
	lamp_state.water_level.routine = d->water_routine;
	lamp_state.water_level.state = d->water_state;
	restoring_lamp = last_lamp != 0;
}

void SaveGame_RestoreObjects(void)
{
	if (restoring_lamp) memcpy(objstate, loaded.object_state, sizeof(objstate));
}

void SaveGame_RestoreCheckpointStats(void)
{
	if (!restoring_lamp) return;
	// Normal death/respawn rules clear rings and adjust the timer.
	rings = lamp_state.rings;
	level_time = lamp_state.time;
	life_num = loaded.ring_rewards;
	restoring_lamp = false;
}
