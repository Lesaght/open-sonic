#include "StageList.h"
#include "Level.h"

// Engine note: this port stores two stages under a different (zone, act) pair
// than the one the player sees, and special stages are reported with
// pseudo-zone 6. A single table owns those mappings so the zone menu, the
// save-slot previews and the save validation cannot disagree about which level
// a save points at.
//
//   Scrap Brain 3  -> engine LZ act 3   (zone 1, act 3, Labyrinth artwork)
//   Final Zone     -> engine SBZ act 2  (zone 5, act 2)
//   Special stage N-> pseudo zone 6, act N-1 (as SaveGame_ReadSlot reports)

// Must match the order of groups[] below: the enum value indexes that array.
enum { G_GHZ, G_MZ, G_SYZ, G_LZ, G_SLZ, G_SBZ, G_FZ, G_SS, G_COUNT };

#define SPECIAL_SAVE_ZONE 6

typedef struct {
	uint8_t zone, act;   // Engine level id, as written by SaveGame.
	uint8_t act_label;   // Act number shown to the player (1-based).
	uint8_t group;       // Stage group index.
	const char *ru, *en; // Name of the group this level belongs to.
} Entry;

// Menu order, grouped the way the zone picker lists them.
static const Entry levels[] = {
	// Green Hill
	{ZoneId_GHZ, 0, 1, G_GHZ, "ГРИН ХИЛЛ", "GREEN HILL"},
	{ZoneId_GHZ, 1, 2, G_GHZ, "ГРИН ХИЛЛ", "GREEN HILL"},
	{ZoneId_GHZ, 2, 3, G_GHZ, "ГРИН ХИЛЛ", "GREEN HILL"},
	// Marble
	{ZoneId_MZ, 0, 1, G_MZ, "МАРБЛ", "MARBLE"},
	{ZoneId_MZ, 1, 2, G_MZ, "МАРБЛ", "MARBLE"},
	{ZoneId_MZ, 2, 3, G_MZ, "МАРБЛ", "MARBLE"},
	// Spring Yard
	{ZoneId_SYZ, 0, 1, G_SYZ, "СПРИНГ ЯРД", "SPRING YARD"},
	{ZoneId_SYZ, 1, 2, G_SYZ, "СПРИНГ ЯРД", "SPRING YARD"},
	{ZoneId_SYZ, 2, 3, G_SYZ, "СПРИНГ ЯРД", "SPRING YARD"},
	// Labyrinth
	{ZoneId_LZ, 0, 1, G_LZ, "ЛАБИРИНТ", "LABYRINTH"},
	{ZoneId_LZ, 1, 2, G_LZ, "ЛАБИРИНТ", "LABYRINTH"},
	{ZoneId_LZ, 2, 3, G_LZ, "ЛАБИРИНТ", "LABYRINTH"},
	// Star Light
	{ZoneId_SLZ, 0, 1, G_SLZ, "СТАР ЛАЙТ", "STAR LIGHT"},
	{ZoneId_SLZ, 1, 2, G_SLZ, "СТАР ЛАЙТ", "STAR LIGHT"},
	{ZoneId_SLZ, 2, 3, G_SLZ, "СТАР ЛАЙТ", "STAR LIGHT"},
	// Scrap Brain (act 3 is stored as LZ act 3)
	{ZoneId_SBZ, 0, 1, G_SBZ, "СКРАП БРЕЙН", "SCRAP BRAIN"},
	{ZoneId_SBZ, 1, 2, G_SBZ, "СКРАП БРЕЙН", "SCRAP BRAIN"},
	{ZoneId_LZ,  3, 3, G_SBZ, "СКРАП БРЕЙН", "SCRAP BRAIN"},
	// Final Zone (stored as SBZ act 2)
	{ZoneId_SBZ, 2, 1, G_FZ, "ФИНАЛЬНАЯ ЗОНА", "FINAL ZONE"},
	// Special stages (pseudo-zone 6)
	{SPECIAL_SAVE_ZONE, 0, 1, G_SS, "СПЕЦЭТАП", "SPECIAL STAGE"},
	{SPECIAL_SAVE_ZONE, 1, 2, G_SS, "СПЕЦЭТАП", "SPECIAL STAGE"},
	{SPECIAL_SAVE_ZONE, 2, 3, G_SS, "СПЕЦЭТАП", "SPECIAL STAGE"},
	{SPECIAL_SAVE_ZONE, 3, 4, G_SS, "СПЕЦЭТАП", "SPECIAL STAGE"},
	{SPECIAL_SAVE_ZONE, 4, 5, G_SS, "СПЕЦЭТАП", "SPECIAL STAGE"},
	{SPECIAL_SAVE_ZONE, 5, 6, G_SS, "СПЕЦЭТАП", "SPECIAL STAGE"},
};

static const int level_count = (int)(sizeof(levels) / sizeof(levels[0]));

// Display names and the contiguous slice of levels[] each group owns.
static const StageGroup groups[G_COUNT] = {
	{"ГРИН ХИЛЛ",      "GREEN HILL",     0, 3},
	{"МАРБЛ",          "MARBLE",         3, 3},
	{"СПРИНГ ЯРД",     "SPRING YARD",    6, 3},
	{"ЛАБИРИНТ",       "LABYRINTH",      9, 3},
	{"СТАР ЛАЙТ",      "STAR LIGHT",    12, 3},
	{"СКРАП БРЕЙН",    "SCRAP BRAIN",   15, 3},
	{"ФИНАЛЬНАЯ ЗОНА", "FINAL ZONE",    18, 1},
	{"СПЕЦЭТАП",       "SPECIAL STAGE", 19, 6},
};

int StageList_GroupCount(void) { return G_COUNT; }

const StageGroup *StageList_Group(int group)
{
	return (group >= 0 && group < G_COUNT) ? &groups[group] : &groups[0];
}

int StageList_LevelCount(void) { return level_count; }

const StageLevel *StageList_Level(int index)
{
	static StageLevel view[sizeof(levels) / sizeof(levels[0])];
	static bool built;
	if (!built) {
		for (int i = 0; i < level_count; i++)
			view[i] = (StageLevel){levels[i].zone, levels[i].act,
			                       levels[i].act_label, levels[i].group};
		built = true;
	}
	return (index >= 0 && index < level_count) ? &view[index] : NULL;
}

int StageList_Find(uint8_t zone, uint8_t act)
{
	for (int i = 0; i < level_count; i++)
		if (levels[i].zone == zone && levels[i].act == act) return i;
	return -1;
}

const char *StageList_Name(int index, bool english)
{
	if (index < 0 || index >= level_count) index = 0;
	return english ? levels[index].en : levels[index].ru;
}

int StageList_ActLabel(int index)
{
	if (index < 0 || index >= level_count) return 1;
	return levels[index].act_label;
}
