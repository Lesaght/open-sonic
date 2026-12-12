#pragma once

#include <stdbool.h>
#include <stdint.h>

// One authoritative table of every playable stage. The zone menu, the
// save-slot previews and save-file validation all resolve level ids through
// it, so the name shown for a save can never drift from the level the game
// actually loads.

typedef struct {
	uint8_t zone, act;   // Engine level id, as written by SaveGame.
	uint8_t act_label;   // Act number shown to the player (1-based).
	uint8_t group;       // Stage group (zone) this act belongs to.
} StageLevel;

typedef struct {
	const char *ru, *en;
	uint8_t first, count; // Slice of the level table used by this group.
} StageGroup;

int StageList_GroupCount(void);
const StageGroup *StageList_Group(int group);

int StageList_LevelCount(void);
const StageLevel *StageList_Level(int index);

// Index into the level table, or -1 when the pair is not a real stage.
int StageList_Find(uint8_t zone, uint8_t act);

// Display name of the stage group owning a level, plus its act label.
const char *StageList_Name(int index, bool english);
int StageList_ActLabel(int index);
