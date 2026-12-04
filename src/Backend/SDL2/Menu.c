#include "Menu.h"
#include "Storage.h"
#include "SaveGame.h"
#include "Render.h"
#include "../Joypad.h"
#include "../Sound.h"

MenuPage menu_page;
int control_size = 1;
static int menu_zone, menu_act;
static int music = 4, effects = 4; // Quarter-volume steps.
static int language;
static int selected, tapped = -1, tap_step;
static SDL_bool back_requested;
static SDL_bool slot_delete_tapped;

static bool has_save;
static uint8_t saved_zone, saved_act;
static MenuAction replacement;
static MenuAction new_save_action;
static bool choose_new_save;
static bool replace_from_new_save;
static uint8_t focused_slot;
static MenuPage options_parent = MenuHome;

// The engine stores Scrap Brain 3 as LZ4 and Final Zone as SBZ3.
static const struct { const char *ru, *en; int zone, first_act, count; } zones[] = {
	{"ГРИН ХИЛЛ", "GREEN HILL", 0, 0, 3}, {"МАРБЛ", "MARBLE", 2, 0, 3},
	{"СПРИНГ ЯРД", "SPRING YARD", 4, 0, 3}, {"ЛАБИРИНТ", "LABYRINTH", 1, 0, 3},
	{"СТАР ЛАЙТ", "STAR LIGHT", 3, 0, 3}, {"СКРАП БРЕЙН", "SCRAP BRAIN", 5, 0, 3},
	{"ФИНАЛЬНАЯ ЗОНА", "FINAL ZONE", 5, 2, 1}, {"СПЕЦЭТАП", "SPECIAL STAGE", 6, 0, 6}
};

static const char *LanguageText(const char *russian, const char *english)
{
	return language ? english : russian;
}

void Menu_ResetStage(void) { menu_zone = menu_act = 0; }

void Menu_GetStage(int *zone, int *act)
{
	*zone = zones[menu_zone].zone;
	*act = zones[menu_zone].first_act + menu_act;
	if (menu_zone == 5 && menu_act == 2) {
		*zone = 1;
		*act = 3;
	}
}
static const char *const amounts[] = {"0%", "25%", "50%", "75%", "100%"};
static const char *const sizes_ru[] = {"МАЛЫЕ", "СРЕДНИЕ", "БОЛЬШИЕ"};
static const char *const sizes_en[] = {"SMALL", "MEDIUM", "LARGE"};

void Menu_LoadSettings(void)
{
	Uint8 data[5];
	if (Storage_Read("settings.bin", data, sizeof(data)) && data[0] == 1 &&
	    data[1] <= 4 && data[2] <= 4 && data[3] <= 2 && data[4] <= 1) {
		music = data[1];
		effects = data[2];
		control_size = data[3];
		language = data[4];
	} else {
		Uint8 old_data[4];
		if (Storage_Read("settings.bin", old_data, sizeof(old_data)) && old_data[0] == 1 &&
		    old_data[1] <= 4 && old_data[2] <= 4 && old_data[3] <= 2) {
			music = old_data[1];
			effects = old_data[2];
			control_size = old_data[3];
		}
	}
	Sound_SetLevels(music * 25, effects * 25);
}

static void SaveSettings(void)
{
	Uint8 data[] = {1, (Uint8)music, (Uint8)effects, (Uint8)control_size, (Uint8)language};
	Storage_Write("settings.bin", data, sizeof(data));
}

void Menu_Open(MenuPage page)
{
	menu_page = page;
	if (page == MenuHome) has_save = SaveGame_Read(&saved_zone, &saved_act);
	selected = 0;
	tapped = -1;
	slot_delete_tapped = SDL_FALSE;
	back_requested = SDL_FALSE;
	Input_ClearTouch();
}

static int RowCount(void)
{
	switch (menu_page) {
	case MenuHome: return 4;
	case MenuSlots: return SAVE_SLOT_COUNT + 1;
	case MenuSlotActions: return 3;
	case MenuDeleteConfirm: return 2;
	case MenuReplace: return 2;
	case MenuPause: return 3;
	case MenuOptions: return SCP_TOUCH_UI ? 5 : 4;
	case MenuStages: return 4;
	default: return 0;
	}
}

static int IsStepper(int row)
{
	return (menu_page == MenuStages && row < 2) ||
	       (menu_page == MenuOptions && row < RowCount() - 1);
}

static SDL_FRect Panel(void)
{
	SDL_FRect area = screen_layout.safe;
	float w = SDL_min(area.w - 16, menu_page == MenuHome ? 372 : 310);
	float h = menu_page == MenuHome ? 62 : 38 + RowCount() * 31;
	float y = menu_page == MenuHome ? area.y + area.h - h - 5 : area.y + (area.h - h) / 2;
	return (SDL_FRect){area.x + (area.w - w) / 2, y, w, h};
}

static SDL_FRect Row(int index)
{
	SDL_FRect p = Panel();
	if (menu_page == MenuHome) {
		if (index == 0) return (SDL_FRect){p.x + 6, p.y + 31, p.w - 12, 26};
		float w = (p.w - 20) / 3;
		index--;
		return (SDL_FRect){p.x + 6 + index * (w + 4), p.y + 3, w, 25};
	}
	return (SDL_FRect){p.x + 7, p.y + 31 + index * 31, p.w - 14, 28};
}

void Menu_Pointer(float x, float y)
{
	SDL_FPoint point = {x, y};
	for (int i = 0; i < RowCount(); i++) {
		SDL_FRect r = Row(i);
		if (SDL_PointInFRect(&point, &r)) {
			tapped = i;
			slot_delete_tapped = SDL_FALSE;
			if (menu_page == MenuSlots && i < SAVE_SLOT_COUNT) {
				SDL_FRect delete_button = {r.x + r.w - 66, r.y + 2, 62, r.h - 4};
				uint8_t zone, act;
				if (SDL_PointInFRect(&point, &delete_button) &&
				    SaveGame_ReadSlot((uint8_t)i, &zone, &act))
					slot_delete_tapped = SDL_TRUE;
			}
			tap_step = x < r.x + r.w * 0.69f ? -1 : 1;
			if (menu_page == MenuOptions && IsStepper(i) && x < r.x + r.w*0.39f) tapped = -1;
			return;
		}
	}
}

void Menu_Back(void)
{
	back_requested = SDL_TRUE;
}

static int Cycle(int value, int step, int count)
{
	return (value + step + count) % count;
}

static void Adjust(int row, int step)
{
	if (menu_page == MenuStages) {
		if (row == 0) {
			menu_zone = Cycle(menu_zone, step, SDL_arraysize(zones));
			menu_act = 0;
		} else {
			menu_act = Cycle(menu_act, step, zones[menu_zone].count);
		}
	} else {
		if (row == 0) music = SDL_clamp(music + step, 0, 4);
		else if (row == 1) effects = SDL_clamp(effects + step, 0, 4);
		else if (SCP_TOUCH_UI && row == 2) control_size = SDL_clamp(control_size + step, 0, 2);
		else language = (language + 1) % 2;
		Sound_SetLevels(music * 25, effects * 25);
		SaveSettings();
		if (row == 1) Sound_PlaySfx(sfx_Ring);
	}
}

static MenuAction Start(MenuAction action)
{
	if (!has_save) return action;
	new_save_action = action;
	choose_new_save = true;
	Menu_Open(MenuSlots);
	return MenuStay;
}

static void CancelReplacement(void)
{
	if (replace_from_new_save) {
		replace_from_new_save = false;
		choose_new_save = true;
		Menu_Open(MenuSlots);
		return;
	}
	Menu_Open(replacement == MenuPlayStage ? MenuStages : MenuHome);
}

MenuAction Menu_Update(uint8_t pressed)
{
	int count = RowCount();
	if (!count) return MenuStay;
	if (back_requested || (pressed & JPAD_B)) {
		back_requested = SDL_FALSE;
		if (menu_page == MenuPause) return MenuResume;
		if (menu_page == MenuReplace) CancelReplacement();
		else if (menu_page == MenuDeleteConfirm) Menu_Open(MenuSlotActions);
		else if (menu_page == MenuSlotActions) {
			Menu_Open(MenuSlots);
			selected = focused_slot;
		}
		else if (menu_page == MenuSlots) {
			choose_new_save = false;
			Menu_Open(MenuHome);
		}
		else if (menu_page == MenuOptions) Menu_Open(options_parent);
		else if (menu_page == MenuStages) Menu_Open(MenuHome);
		return MenuStay;
	}
	int activate = pressed & (JPAD_START | JPAD_A | JPAD_C);
	int step = 0;
	if (tapped >= 0) {
		selected = tapped;
		tapped = -1;
		if (menu_page == MenuSlots && slot_delete_tapped) {
			focused_slot = (uint8_t)selected;
			SaveGame_SelectSlot(focused_slot);
			choose_new_save = false;
			slot_delete_tapped = SDL_FALSE;
			Menu_Open(MenuDeleteConfirm);
			return MenuStay;
		}
		activate = 1;
		step = tap_step;
	} else {
		int vertical = !!(pressed & JPAD_DOWN) - !!(pressed & JPAD_UP);
		int horizontal = !!(pressed & JPAD_RIGHT) - !!(pressed & JPAD_LEFT);
		if (menu_page == MenuHome && has_save && vertical)
			selected = Cycle(selected, vertical, count);
		else {
			int movement = menu_page == MenuHome && horizontal ? horizontal : vertical;
			selected = Cycle(selected, movement, count);
		}
		if (menu_page != MenuHome) step = horizontal;
	}
	if (IsStepper(selected)) {
		if (step || activate) Adjust(selected, step ? step : 1);
		return MenuStay;
	}
	if (!activate) return MenuStay;
	switch (menu_page) {
	case MenuHome:
		if (selected == 0) {
			choose_new_save = false;
			Menu_Open(MenuSlots);
			break;
		}
		switch (selected - 1) {
		case 0: return Start(MenuPlay);
		case 1: Menu_Open(MenuStages); break;
		case 2: options_parent = MenuHome; Menu_Open(MenuOptions); break;
		}
		break;
	case MenuSlots:
		if (selected >= SAVE_SLOT_COUNT) {
			Menu_Open(MenuHome);
			break;
		}
		SaveGame_SelectSlot((uint8_t)selected);
		focused_slot = (uint8_t)selected;
		has_save = SaveGame_Read(&saved_zone, &saved_act);
		if (choose_new_save) {
			choose_new_save = false;
			if (has_save) {
				replacement = new_save_action;
				replace_from_new_save = true;
				Menu_Open(MenuReplace);
				return MenuStay;
			}
			Menu_Open(MenuHome);
			return new_save_action;
		}
		if (has_save) {
			Menu_Open(MenuSlotActions);
			return MenuStay;
		}
		Menu_Open(MenuHome);
		return MenuPlay;
	case MenuSlotActions:
		if (selected == 0) {
			Menu_Open(MenuHome);
			return MenuContinue;
		}
		if (selected == 1) {
			Menu_Open(MenuDeleteConfirm);
			return MenuStay;
		}
		Menu_Open(MenuSlots);
		selected = focused_slot;
		break;
	case MenuDeleteConfirm:
		if (selected == 0 && SaveGame_DeleteSlot(focused_slot)) {
			SaveGame_SelectSlot(focused_slot);
			has_save = false;
			Menu_Open(MenuSlots);
			selected = focused_slot;
		} else {
			Menu_Open(MenuSlotActions);
		}
		break;
	case MenuStages:
		if (selected == 2) return Start(MenuPlayStage);
		Menu_Open(MenuHome);
		break;
	case MenuReplace:
		if (selected == 1) {
			replace_from_new_save = false;
			return replacement;
		}
		CancelReplacement();
		break;
	case MenuOptions: Menu_Open(options_parent); break;
	case MenuPause:
		if (selected == 0) return MenuResume;
		if (selected == 2) return MenuExitLevel;
		options_parent = MenuPause;
		Menu_Open(MenuOptions);
		break;
	default: break;
	}
	return MenuStay;
}

// Five-column pixel lettering. Rows use the low five bits, left to right.
static const Uint8 letters[][7] = {
	{14,17,17,31,17,17,17}, {31,16,16,30,17,17,30}, // А Б
	{30,17,17,30,17,17,30}, {31,16,16,16,16,16,16}, // В Г
	{7,9,9,9,9,31,17}, {31,16,16,30,16,16,31}, // Д Е
	{21,21,14,4,14,21,21}, {14,17,1,6,1,17,14}, // Ж З
	{17,17,19,21,25,17,17}, {10,4,17,19,21,25,17}, // И Й
	{17,18,20,24,20,18,17}, {7,9,9,9,9,9,17}, // К Л
	{17,27,21,21,17,17,17}, {17,17,17,31,17,17,17}, // М Н
	{14,17,17,17,17,17,14}, {31,17,17,17,17,17,17}, // О П
	{30,17,17,30,16,16,16}, {14,17,16,16,16,17,14}, // Р С
	{31,4,4,4,4,4,4}, {17,17,17,15,1,17,14}, // Т У
	{4,14,21,21,14,4,4}, {17,17,10,4,10,17,17}, // Ф Х
	{18,18,18,18,18,31,1}, {17,17,17,15,1,1,1}, // Ц Ч
	{21,21,21,21,21,21,31}, {21,21,21,21,21,31,1}, // Ш Щ
	{24,8,8,14,9,9,14}, {17,17,17,29,21,21,29}, // Ъ Ы
	{16,16,16,30,17,17,30}, {14,17,1,7,1,17,14}, // Ь Э
	{18,21,21,29,21,21,18}, {15,17,17,15,5,9,17}, // Ю Я
};
static const Uint8 latin[][7] = {
	{14,17,17,31,17,17,17}, {30,17,17,30,17,17,30}, {14,17,16,16,16,17,14},
	{30,17,17,17,17,17,30}, {31,16,16,30,16,16,31}, {31,16,16,30,16,16,16},
	{14,17,16,23,17,17,15}, {17,17,17,31,17,17,17}, {14,4,4,4,4,4,14},
	{7,2,2,2,2,18,12}, {17,18,20,24,20,18,17}, {16,16,16,16,16,16,31},
	{17,27,21,21,17,17,17}, {17,25,25,21,19,19,17}, {14,17,17,17,17,17,14},
	{30,17,17,30,16,16,16}, {14,17,17,17,21,18,13}, {30,17,17,30,20,18,17},
	{15,16,16,14,1,1,30}, {31,4,4,4,4,4,4}, {17,17,17,17,17,17,14},
	{17,17,17,17,17,10,4}, {17,17,17,21,21,21,10}, {17,17,10,4,10,17,17},
	{17,17,10,4,4,4,4}, {31,1,2,4,8,16,31}
};
static const Uint8 digits[][7] = {
	{14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},
	{30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
	{14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},
	{14,17,17,15,1,1,14},{17,2,2,4,8,8,17}
};
static const Uint8 question_mark[7] = {14,17,1,2,4,0,4};
static const Uint8 dash[7] = {0,0,0,31,0,0,0};
static const Uint8 period[7] = {0,0,0,0,0,12,12};
static const Uint8 exclamation[7] = {4,4,4,4,4,0,4};

static void Ink(SDL_Renderer *r, SDL_Color c)
{
	SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
}

static void Fill(SDL_Renderer *r, SDL_FRect rect, SDL_Color c)
{
	Ink(r, c);
	SDL_RenderFillRectF(r, &rect);
}

static void Text(SDL_Renderer *r, const char *str, float x, float y, float size, SDL_Color color, int centered)
{
	const Uint8 *s = (const Uint8 *)str;
	if (centered) {
		int count = 0;
		for (const Uint8 *p = s; *p; p++) if ((*p & 0xC0) != 0x80) count++;
		x -= (6 * count - 1) * size / 2;
	}
	// Snap both edges of each run to drawable pixels. Software renderers
	// otherwise truncate fractional widths and leave gaps between rows.
	float sx, sy;
	SDL_RenderGetScale(r, &sx, &sy);
	SDL_RenderSetScale(r, 1, 1);
	Ink(r, color);
	while (*s) {
		const Uint8 *glyph = NULL;
		if (*s == 0xD0 && s[1] >= 0x90 && s[1] <= 0xAF) glyph = letters[*++s - 0x90];
		else if (*s >= 'a' && *s <= 'z') glyph = latin[*s - 'a'];
		else if (*s >= 'A' && *s <= 'Z') glyph = latin[*s - 'A'];
		else if (*s >= '0' && *s <= '9') glyph = digits[*s - '0'];
		else if (*s == '%') glyph = digits[10];
		else if (*s == '?') glyph = question_mark;
		else if (*s == '-') glyph = dash;
		else if (*s == '.') glyph = period;
		else if (*s == '!') glyph = exclamation;
		if (glyph) {
			SDL_Rect runs[21];
			int n = 0;
			for (int row = 0; row < 7; row++) {
				for (int col = 0; col < 5;) {
					int start = col;
					while (col < 5 && (glyph[row] & (16 >> col))) col++;
					if (col > start) {
						int left = SDL_roundf((x + start*size)*sx);
						int top = SDL_roundf((y + row*size)*sy);
						int right = SDL_roundf((x + col*size)*sx);
						int bottom = SDL_roundf((y + (row+1)*size)*sy);
						runs[n++] = (SDL_Rect){left, top, right-left, bottom-top};
					}
					col++;
				}
			}
			SDL_RenderFillRects(r, runs, n);
		}
		x += 6 * size;
		s++;
	}
	SDL_RenderSetScale(r, sx, sy);
}

static const SDL_Color navy = {9, 25, 52, 248}, blue = {30, 55, 87, 255};
static const SDL_Color gold = {255, 206, 74, 255}, white = {236, 248, 255, 255};

void Menu_Draw(SDL_Renderer *r)
{
	static const char *const home_ru[] = {"ИГРАТЬ", "ВЫБОР ЗОНЫ", "НАСТРОЙКИ"};
	static const char *const home_en[] = {"PLAY", "SELECT ZONE", "SETTINGS"};
	static const char *const replace_ru[] = {"НАЗАД", "ЗАМЕНИТЬ СОХРАНЕНИЕ"};
	static const char *const replace_en[] = {"BACK", "REPLACE SAVE"};
	static const char *const stages_ru[] = {"ЗОНА", "АКТ", "ИГРАТЬ", "НАЗАД"};
	static const char *const stages_en[] = {"ZONE", "ACT", "PLAY", "BACK"};
	static const char *const options_ru[] = {"МУЗЫКА", "ЭФФЕКТЫ", "КНОПКИ", "ЯЗЫК", "НАЗАД"};
	static const char *const options_en[] = {"MUSIC", "SFX", "CONTROLS", "LANGUAGE", "BACK"};
	static const char *const pause_ru[] = {"ПРОДОЛЖИТЬ", "НАСТРОЙКИ", "В ГЛАВНОЕ МЕНЮ"};
	static const char *const pause_en[] = {"RESUME", "SETTINGS", "MAIN MENU"};
	const char *const *home = language ? home_en : home_ru;
	const char *const *replace = language ? replace_en : replace_ru;
	const char *const *stages = language ? stages_en : stages_ru;
	const char *const *options = language ? options_en : options_ru;
	const char *const *pause = language ? pause_en : pause_ru;
	const char *const languages[] = {"РУССКИЙ", "ENGLISH"};
	SDL_FRect panel = Panel();
	if (menu_page != MenuHome) {
		Fill(r, (SDL_FRect){0, 0, screen_layout.width, screen_layout.height}, (SDL_Color){5,14,33,145});
	}
	Fill(r, panel, navy);
	Fill(r, (SDL_FRect){panel.x, panel.y, panel.w, 1.5f}, gold);
	if (menu_page != MenuHome) {
		const char *heading = menu_page == MenuReplace ? LanguageText("ЗАМЕНИТЬ СОХРАНЕНИЕ", "REPLACE SAVE") :
		                      menu_page == MenuDeleteConfirm ? LanguageText("УДАЛИТЬ СОХРАНЕНИЕ?", "DELETE SAVE?") :
		                      menu_page == MenuSlotActions ? LanguageText("СЛОТ", "SAVE SLOT") :
		                      menu_page == MenuSlots ? (choose_new_save ? LanguageText("НОВАЯ ИГРА", "NEW GAME") : LanguageText("СОХРАНЕНИЯ", "SAVES")) :
		                      menu_page == MenuOptions ? LanguageText("НАСТРОЙКИ", "SETTINGS") :
	                      menu_page == MenuStages ? LanguageText("ВЫБОР ЗОНЫ", "SELECT ZONE") : LanguageText("ПАУЗА", "PAUSE");
		if (menu_page == MenuSlotActions || menu_page == MenuDeleteConfirm) {
			char slot_title[24];
			SDL_snprintf(slot_title, sizeof(slot_title), language ? "SLOT %d" : "СЛОТ %d", focused_slot + 1);
			Text(r, menu_page == MenuDeleteConfirm ? LanguageText("УДАЛИТЬ СОХРАНЕНИЕ?", "DELETE SAVE?") : slot_title, panel.x + 12, panel.y + 10, 1.8f, gold, 0);
		} else {
		Text(r, heading, panel.x + 12, panel.y + 10, 1.8f, gold, 0);
		}
	}
	int count = RowCount();
	for (int i = 0; i < count; i++) {
		SDL_FRect row = Row(i);
		SDL_Color fg = i == selected ? navy : white;
		if (menu_page == MenuHome && i == 0) {
			Fill(r, row, i == selected ? gold : blue);
			float x = row.x + 8, y = row.y + (row.h - 16)/2;
			SDL_Color ink = i == selected ? navy : gold;
			// A shutter and a paper label distinguish the pixel-art floppy disk.
			Fill(r, (SDL_FRect){x,y,14,16}, ink);
			Fill(r, (SDL_FRect){x+14,y+2,2,14}, ink);
			Fill(r, (SDL_FRect){x+3,y,8,6}, blue);
			Fill(r, (SDL_FRect){x+8,y+1,2,4}, ink);
			Fill(r, (SDL_FRect){x+3,y+9,10,6}, navy);
			Fill(r, (SDL_FRect){x+5,y+11,6,1}, ink);
			char slot_label[24], location[80];
			SDL_snprintf(slot_label, sizeof(slot_label), language ? "SLOT %d" : "СЛОТ %d", SaveGame_GetSlot() + 1);
			Text(r, slot_label, row.x + 34, row.y + 3, 1.05f, fg, 0);
			if (!has_save) {
				SDL_strlcpy(location, LanguageText("ПУСТО - ВЫБЕРИТЕ СЛОТ", "EMPTY - SELECT A SAVE"), sizeof(location));
			} else {
				int zone = 0, act = saved_act + 1;
				if (saved_zone == 1 && saved_act == 3) { zone = 5; act = 3; }
				else if (saved_zone == 5 && saved_act == 2) zone = 6;
				else while (zones[zone].zone != saved_zone) zone++;
				SDL_snprintf(location, sizeof(location), "%s - %s %d",
				             language ? "CONTINUE" : "ПРОДОЛЖИТЬ",
				             language ? zones[zone].en : zones[zone].ru, act);
			}
			Text(r, location, row.x + 34, row.y + 14, 0.72f, fg, 0);
			SDL_FPoint arrow[] = {{row.x + row.w - 16, row.y + 9},
			                      {row.x + row.w - 11, row.y + row.h/2},
			                      {row.x + row.w - 16, row.y + row.h - 9}};
			Ink(r, fg);
			SDL_RenderDrawLinesF(r, arrow, 3);
			continue;
		}
		SDL_Color button = i == selected ? gold : blue;
		if (menu_page == MenuSlotActions && i == 1)
			button = i == selected ? (SDL_Color){235, 102, 79, 255} : (SDL_Color){100, 45, 50, 255};
		Fill(r, row, button);
		if (menu_page == MenuSlots && i < SAVE_SLOT_COUNT) {
			uint8_t zone, act;
			char label[64];
			const bool occupied = SaveGame_ReadSlot((uint8_t)i, &zone, &act);
			SDL_snprintf(label, sizeof(label), language ? "SLOT %d" : "СЛОТ %d", i + 1);
			Text(r, label, row.x + 12, row.y + 5, 1.25f, fg, 0);
			if (occupied) {
				char location[64];
				const char *zone_name = zone == 6 ? LanguageText("СПЕЦЭТАП", "SPECIAL") :
				                        (language ? zones[zone].en : zones[zone].ru);
				SDL_snprintf(location, sizeof(location), "%s %d", zone_name, act + 1);
				Fill(r, (SDL_FRect){row.x + row.w - 66, row.y + 2, 62, row.h - 4}, (SDL_Color){119, 43, 48, 255});
				Text(r, location, row.x + row.w * 0.32f, row.y + 5, 0.85f, fg, 0);
				Text(r, LanguageText("УДАЛИТЬ", "DELETE"), row.x + row.w - 35, row.y + 8, 1.0f, white, 1);
			} else {
				Text(r, LanguageText("ПУСТО", "EMPTY"), row.x + row.w * 0.88f, row.y + 5, 1.0f, fg, 1);
			}
			continue;
		}
		if (menu_page == MenuSlotActions) {
			static const char *const actions_ru[] = {"ПРОДОЛЖИТЬ", "УДАЛИТЬ", "НАЗАД"};
			static const char *const actions_en[] = {"CONTINUE", "DELETE", "BACK"};
			const char *const *actions = language ? actions_en : actions_ru;
			Text(r, actions[i], row.x + row.w/2, row.y + row.h/2 - 4.5f, 1.35f, fg, 1);
			continue;
		}
		if (menu_page == MenuDeleteConfirm) {
			static const char *const choices_ru[] = {"УДАЛИТЬ", "ОТМЕНА"};
			static const char *const choices_en[] = {"DELETE", "CANCEL"};
			const char *const *choices = language ? choices_en : choices_ru;
			Text(r, choices[i], row.x + row.w/2, row.y + row.h/2 - 4.5f, 1.35f, fg, 1);
			continue;
		}
		const char *label = menu_page == MenuSlots ? LanguageText("НАЗАД", "BACK") :
		                    menu_page == MenuReplace ? replace[i] : menu_page == MenuHome ?
		                    (i == 1 ? LanguageText("НОВАЯ ИГРА", "NEW GAME") : home[i - 1]) :
		                    menu_page == MenuStages ? stages[i] : menu_page == MenuPause ? pause[i] :
		                    menu_page == MenuOptions ?
		                    (i == count - 1 ? options[4] :
		                     (!SCP_TOUCH_UI && i == 2 ? LanguageText("ЯЗЫК", "LANGUAGE") : options[i])) : "";
		float cy = row.y + row.h / 2;
		if (IsStepper(i)) {
			char act[4];
			SDL_snprintf(act, sizeof(act), "%d", menu_act + 1);
			const char *value = menu_page == MenuStages ? (i == 0 ? (language ? zones[menu_zone].en : zones[menu_zone].ru) : act) :
			                    menu_page == MenuOptions ?
			                    (i == 0 ? amounts[music] : i == 1 ? amounts[effects] :
			                     SCP_TOUCH_UI && i == 2 ? (language ? sizes_en[control_size] : sizes_ru[control_size]) : languages[language]) : act;
			Text(r, label, row.x + (menu_page == MenuOptions ? 9 : 18), cy-4, 1.15f, fg, 0);
			Text(r, value, row.x + row.w * 0.69f, cy-4, 1.15f, fg, 1);
			Ink(r, fg);
			for (int side = 0; side < 2; side++) {
				float tip = side ? row.x + row.w - 6 : row.x + 6;
				if (menu_page == MenuOptions) tip = row.x + row.w * (side ? 0.94f : 0.44f);
				float end = tip + (side ? -3 : 3);
				SDL_FPoint arrow[] = {{end,cy-3},{tip,cy},{end,cy+3}};
				SDL_RenderDrawLinesF(r, arrow, 3);
			}
		} else {
			Text(r, label, row.x + row.w/2, cy-4.5f, 1.35f, fg, 1);
		}
	}
}
