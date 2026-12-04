#include "SpecialStage.h"
#include "PaletteCycle.h"

#include "Video.h"
#include "Palette.h"
#include "Level.h"

//Palette cycle state
int16_t pcyc_num, pcyc_time;
uint16_t pcyc_buffer[0x18];

//Palette cycles
static ALIGNED2 const uint8_t pal_sega1[] = {
	#include "Resource/Palette/Sega1.h"
};
static ALIGNED2 const uint8_t pal_sega2[] = {
	#include "Resource/Palette/Sega2.h"
};
static ALIGNED2 const uint8_t pal_titlecycle[] = {
	#include "Resource/Palette/TitleCycle.h"
};
static ALIGNED2 const uint8_t pal_ghzcycle[] = {
	#include "Resource/Palette/GHZCycle.h"
};

//Palette cycle routines
signed int PCycle_Sega()
{
	uint16_t *to;
	const uint8_t *from;
	int16_t pal_num, pal_len;
	
	if (!(pcyc_time & 0x00FF))
	{
		//Get palette pointers to use
		to = &dry_palette[1][0];
		from = pal_sega1;
		
		//Get area of palette to copy, clipping at 0
		pal_len = 6;
		pal_num = pcyc_num;
		
		while (pal_num < 0)
		{
			from += 2;
			pal_len--;
			pal_num += 2;
		}
		
		//Write palette
		to += pal_num >> 1;
		while (pal_len-- > 0)
		{
			if (!((to - &dry_palette[1][0]) & 0xF))
				to++;
			if ((to - &dry_palette[0][0]) < 0x40)
			{
				*to++ = (from[0] << 8) | (from[1] << 0);
				from += 2;
			}
			else
				to++;
		}
		
		//Handle cycle timer
		if (!((pal_num = pcyc_num + 2) & 0x1E))
			pal_num += 2;
		
		if (pal_num >= 0x64)
		{
			pcyc_time = 0x0401;
			pal_num = -0xC;
		}
		
		pcyc_num = pal_num;
		
		return 1;
	}
	else
	{
		//Palette timer
		pcyc_time = (((uint8_t)(pcyc_time >> 8) - 1) << 8) | (pcyc_time & 0x00FF);
		if (!(pcyc_time & 0x8000))
			return 1;
		pcyc_time = 0x0400 | (pcyc_time & 0x00FF);
		
		//Get palette index
		if ((pal_num = (pcyc_num + 0xC)) >= 0x30)
			return 0;
		
		//Get palette to copy
		pcyc_num = pal_num;
		from = pal_sega2 + pal_num;
		
		//Copy border palette
		to = &dry_palette[0][2];
		for (size_t i = 0; i < 5; i++)
		{
			*to++ = (from[0] << 8) | (from[1] << 0);
			from += 2;
		}
		
		//Copy filled palette
		to = &dry_palette[1][0];
		for (size_t i = 0; i < (0x30 - 3); i++)
		{
			if (!((to - &dry_palette[1][0]) & 0xF))
				to++;
			*to++ = (from[0] << 8) | (from[1] << 0);
		}
		
		return 1;
	}
}

static void PCycle_Water(const uint8_t *palette)
{
	//Wait for cycle timer
	if (--pcyc_time >= 0)
		return;
	
	//Increment cycle
	pcyc_time = 5;
	pcyc_num++;
	
	//Write palette
	uint16_t pal_num = pcyc_num & 3;
	const uint8_t *from = palette + (pal_num << 3);
	uint16_t *to = &dry_palette[2][8];
	for (size_t i = 0; i < 4; i++)
	{
		*to++ = (from[0] << 8) | (from[1] << 0);
		from += 2;
	}
}

void PCycle_Title()
{
	PCycle_Water(pal_titlecycle);
}

static const uint8_t Palette_SSCyc1[] = {
#include "Resource/Palette/SSCyc1.h"
};
static const uint8_t Palette_SSCyc2[] = {
#include "Resource/Palette/SSCyc2.h"
};
static uint16_t PCyc_Color(const uint8_t *src) {
    return (uint16_t)((src[0] << 8) | src[1]);
}

typedef struct {
    uint8_t time;       // as stored in real ROM (time_arg-1 already baked in); when this reads negative, the real timer instead uses 0x1FF
    uint8_t anim;       // background mode (SS_BG_Modes index: 0 grid, 2/4 fish morph, 6 fish, 8/$A bird morph, $C bird)
    uint16_t bg_plane;  // nametable plane B shows: ArtTile_SS_Plane_5 (clouds/bubbles) or _6
    uint8_t pal_offset; // palette cycle offset; bit 7 selects the Pal_SSCyc2 set (PalCycle_SS_2), bit 0 (when set, PalCycle_SS_2 only) is the "extra palette line 4" flag
} SSPalEntry;

// The real SS_Timing_Values table: it also carries the BG mode and nametable plane per entry, which SS_BGSetMode
// (SpecialStageBG.c) applies when an entry comes up.
#define P5 ArtTile_SS_Plane_5
#define P6 ArtTile_SS_Plane_6
static const SSPalEntry ss_pal_timing[32] = {
    { 4 - 1, 0, P6, 0x92 }, { 4 - 1, 0, P6, 0x90 }, { 4 - 1, 0, P6, 0x8E }, { 4 - 1, 0, P6, 0x8C }, { 4 - 1, 0, P6, 0x8B },
    { 4 - 1, 0, P6, 0x80 }, { 4 - 1, 0, P6, 0x82 }, { 4 - 1, 0, P6, 0x84 }, { 4 - 1, 0, P6, 0x86 }, { 4 - 1, 0, P6, 0x88 },
    { 8 - 1, 8, P6, 0x00 }, { 8 - 1, 0xA, P6, 0x0C }, { 0 - 1, 0xC, P6, 0x18 }, { 0 - 1, 0xC, P6, 0x18 }, { 8 - 1, 0xA, P6, 0x0C }, { 8 - 1, 8, P6, 0x00 },
    { 4 - 1, 0, P5, 0x88 }, { 4 - 1, 0, P5, 0x86 }, { 4 - 1, 0, P5, 0x84 }, { 4 - 1, 0, P5, 0x82 }, { 4 - 1, 0, P5, 0x81 },
    { 4 - 1, 0, P5, 0x8A }, { 4 - 1, 0, P5, 0x8C }, { 4 - 1, 0, P5, 0x8E }, { 4 - 1, 0, P5, 0x90 }, { 4 - 1, 0, P5, 0x92 },
    { 8 - 1, 2, P5, 0x24 }, { 8 - 1, 4, P5, 0x30 }, { 0 - 1, 6, P5, 0x3C }, { 0 - 1, 6, P5, 0x3C }, { 8 - 1, 4, P5, 0x30 }, { 8 - 1, 2, P5, 0x24 },
};
#undef P5
#undef P6

void PCycle_SS(void) {
    if (game_paused)
        return;
    if (--palss_time >= 0)
        return;

    const SSPalEntry *entry = &ss_pal_timing[palss_num & 0x1F];
    palss_num++;

    int8_t time = (int8_t)entry->time;
    palss_time = (time < 0) ? (0x200 - 1) : time;

    SS_BGSetMode(entry->anim, entry->bg_plane); // which background canvas and cloud layer show

    uint8_t offset = entry->pal_offset;
    if (!(offset & 0x80)) {
        const uint8_t *src = Palette_SSCyc1 + offset;
        uint16_t *dst = &dry_palette[2][7];
        for (int i = 0; i < 6; i++) {
            *dst++ = PCyc_Color(src);
            src += 2;
        }
        return;
    }

    // PalCycle_SS_2 -- v_palss_index is always 0 on real hardware (dead
    // code path otherwise), so this reduces to just the >=$8A check.
    int16_t d1 = ((offset & 0x7F) < 0x0A) ? 0 : 1;
    const uint8_t *src = Palette_SSCyc2 + (d1 * 0x2A);

    offset &= 0x7F;
    bool extra_line4 = offset & 1;
    offset &= (uint8_t)~1;

    if (extra_line4) {
        uint16_t *dst = &dry_palette[3][7];
        for (int i = 0; i < 6; i++) {
            *dst++ = PCyc_Color(src);
            src += 2;
        }
    }

    src += 0xC;
    uint16_t *dst;
    if (offset >= 0xA) {
        offset -= 0xA;
        dst = &dry_palette[3][0xD];
    } else {
        dst = &dry_palette[2][0xD];
    }
    src += offset * 3;
    for (int i = 0; i < 3; i++) {
        *dst++ = PCyc_Color(src);
        src += 2;
    }
}



//Palette cycle function
void PaletteCycle()
{
	switch (LEVEL_ZONE(level_id))
	{
		case ZoneId_GHZ:
		case ZoneId_EndZ:
			PCycle_Water(pal_ghzcycle);
			break;
	}
}
