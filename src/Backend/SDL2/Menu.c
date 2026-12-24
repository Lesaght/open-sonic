#include "Menu.h"
#include "Storage.h"
#include "SaveGame.h"
#include "StageList.h"
#include "Render.h"
#include "Gamepad.h"
#include "Feedback.h"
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
static int binding = -1;          // Action currently waiting for a new key.
static Uint32 bind_start;         // Timeout so touch users cannot get stuck.
static int pad_binding = -1;      // Action waiting for a gamepad button.
static Uint32 pad_bind_start;

// Option IDs index the translated labels. Only touch builds show overlay settings.
enum {
	OptMusic, OptSfx, OptSize, OptLanguage,
	OptOpacity, OptHaptics, OptStick, OptBack
};
static const int option_rows[] = {
	OptMusic, OptSfx,
#if SCP_TOUCH_UI
	OptSize, OptLanguage, OptOpacity, OptHaptics, OptStick,
#else
	OptLanguage, OptHaptics,
#endif
	OptBack
};

static bool has_save;
static uint8_t saved_zone, saved_act;
static MenuAction replacement;
static MenuAction new_save_action;
static bool choose_new_save;
static bool replace_from_new_save;
static uint8_t focused_slot;
static MenuPage options_parent = MenuHome;
static MenuPage controls_parent = MenuOptions; // Where the Controls tab returns to.

void Menu_ResetStage(void) { menu_zone = menu_act = 0; }

// The menu walks the shared stage table, so what it prints is exactly what the
// game will load and what the save file records.
void Menu_GetStage(int *zone, int *act)
{
	const StageGroup *group = StageList_Group(menu_zone);
	int level = group->first + menu_act;
	const StageLevel *stage = StageList_Level(level);
	if (!stage) {
		*zone = 0;
		*act = 0;
		return;
	}
	*zone = stage->zone;
	*act = stage->act;
}

static const char *LanguageText(const char *russian, const char *english)
{
	return language ? english : russian;
}

// Both save previews resolve through StageList, so a slot can only ever print
// the stage the save actually points at.
static void SaveLocation(char *dst, size_t size, uint8_t zone, uint8_t act)
{
	int level = StageList_Find(zone, act);
	if (level < 0) {
		SDL_snprintf(dst, size, "%s", LanguageText("НЕИЗВЕСТНЫЙ УРОВЕНЬ", "UNKNOWN LEVEL"));
		return;
	}
	SDL_snprintf(dst, size, "%s - %s %d",
	             LanguageText("ПРОДОЛЖИТЬ", "CONTINUE"),
	             StageList_Name(level, language != 0), StageList_ActLabel(level));
}

static void SaveLocationShort(char *dst, size_t size, uint8_t zone, uint8_t act)
{
	int level = StageList_Find(zone, act);
	if (level < 0) {
		SDL_snprintf(dst, size, "%s", LanguageText("НЕИЗВЕСТНО", "UNKNOWN"));
		return;
	}
	SDL_snprintf(dst, size, "%s %d", StageList_Name(level, language != 0), StageList_ActLabel(level));
}

static const char *const amounts[] = {"0%", "25%", "50%", "75%", "100%"};
static const char *const sizes_ru[] = {"МАЛЫЕ", "СРЕДНИЕ", "БОЛЬШИЕ"};
static const char *const sizes_en[] = {"SMALL", "MEDIUM", "LARGE"};
static const char *const opacity_amounts[] = {"25%", "50%", "75%", "100%"};
static const char *const off_on_ru[] = {"ВЫКЛ", "ВКЛ"};
static const char *const off_on_en[] = {"OFF", "ON"};
static const char *const pad_mode_ru[] = {"КРЕСТОВИНА", "ДЖОЙСТИК"};
static const char *const pad_mode_en[] = {"D-PAD", "STICK"};

void Menu_LoadSettings(void)
{
	Uint8 data[8];
	// Version 2 adds opacity, haptics and touch mode. Older files are still
	// read with their defaults so an app update never resets the settings.
	if (Storage_Read("settings.bin", data, sizeof(data)) && data[0] == 2 &&
	    data[1] <= 4 && data[2] <= 4 && data[3] <= 2 && data[4] <= 1 &&
	    data[5] <= 3 && data[6] <= 1 && data[7] <= 1) {
		music = data[1];
		effects = data[2];
		control_size = data[3];
		language = data[4];
		Input_SetOpacity(data[5]);
		Input_SetHaptics(data[6]);
		Input_SetTouchMode(data[7]);
	} else {
		Uint8 old[6];
		// 6-byte files stored a now-removed icon choice; 4-byte files predate
		// the language setting. Both use magic 1.
		if ((Storage_Read("settings.bin", old, 6) || Storage_Read("settings.bin", old, 5)) &&
		    old[0] == 1 && old[1] <= 4 && old[2] <= 4 && old[3] <= 2 && old[4] <= 1) {
			music = old[1];
			effects = old[2];
			control_size = old[3];
			language = old[4];
		} else if (Storage_Read("settings.bin", old, 4) && old[0] == 1 &&
		           old[1] <= 4 && old[2] <= 4 && old[3] <= 2) {
			music = old[1];
			effects = old[2];
			control_size = old[3];
		}
	}
	Sound_SetLevels(music * 25, effects * 25);
	Input_LoadKeys();
	Input_LoadControls();
	Gamepad_LoadButtons();
}

static void SaveSettings(void)
{
	Uint8 data[8] = {
		2, (Uint8)music, (Uint8)effects, (Uint8)control_size, (Uint8)language,
		(Uint8)Input_GetOpacity(), (Uint8)Input_GetHaptics(), (Uint8)Input_GetTouchMode()
	};
	Storage_Write("settings.bin", data, sizeof(data));
}

void Menu_Open(MenuPage page)
{
	menu_page = page;
	if (page != MenuControls) binding = -1;
	if (page == MenuHome) has_save = SaveGame_Read(&saved_zone, &saved_act);
	selected = page == MenuHome ? 1 : 0;
	tapped = -1;
	slot_delete_tapped = SDL_FALSE;
	back_requested = SDL_FALSE;
	if (page != MenuControls && page != MenuPadControls) pad_binding = -1;
	Input_ClearTouch();
}

static int RowCount(void)
{
	switch (menu_page) {
	case MenuHome: return 5; // Save slot plus a 2x2 button block.
	case MenuSlots: return SAVE_SLOT_COUNT + 1;
	case MenuSlotActions: return 3;
	case MenuDeleteConfirm: return 2;
	case MenuNewGameSlot: return 3;
	case MenuPause: return 4;
	case MenuOptions: return SDL_arraysize(option_rows);
	// Touch builds position the on-screen buttons; desktop rebinds keys.
	// Both get a GAMEPAD row, a RESET row and BACK.
	case MenuControls: return (SCP_TOUCH_UI ? TouchControlCount : CtrlCount) + 3;
	case MenuPadControls: return PadCount + 2;
	case MenuStages: return 4;
	default: return 0;
	}
}

static int IsStepper(int row)
{
	if (menu_page == MenuStages) return row < 2;
	if (menu_page == MenuOptions) return option_rows[row] != OptBack;
	return 0;
}

static float RowHeight(void)
{
	if (menu_page == MenuControls || menu_page == MenuPadControls) return 20;
	if (menu_page == MenuOptions) return 21;
	return 31;
}

static SDL_FRect Panel(void)
{
	SDL_FRect area = screen_layout.safe;
	float w = SDL_min(area.w - 16, menu_page == MenuHome ? 372 : 310);
	bool compact = menu_page == MenuOptions || menu_page == MenuControls || menu_page == MenuPadControls;
	float h = menu_page == MenuHome ? 96 : (compact ? 30 : 38) + RowCount() * RowHeight();
	float y = menu_page == MenuHome ? area.y + area.h - h - 6 : area.y + (area.h - h) / 2;
	return (SDL_FRect){area.x + (area.w - w) / 2, y, w, h};
}

static SDL_FRect Row(int index)
{
	SDL_FRect p = Panel();
	if (menu_page == MenuHome) {
		if (index == 0) return (SDL_FRect){p.x + 8, p.y + 61, p.w - 16, 28};
		// The upper block is a 2x2 grid of equal halves.
		float w = (p.w - 36) / 2;
		int cell = index - 1;
		return (SDL_FRect){p.x + 16 + (cell % 2) * (w + 4),
		                   p.y + 8 + (cell / 2) * 25, w, 22};
	}
	if (menu_page == MenuControls || menu_page == MenuPadControls)
		return (SDL_FRect){p.x + 7, p.y + 24 + index * RowHeight(), p.w - 14, RowHeight() - 2};
	float rh = RowHeight();
	return (SDL_FRect){p.x + 7, p.y + (rh < 25 ? 24 : 31) + index * rh, p.w - 14, rh - 3};
}

void Menu_Pointer(float x, float y)
{
	// A tap is the only way to abort a pending key/button binding on touch.
	if (menu_page == MenuControls && binding >= 0) {
		binding = -1;
		return;
	}
	if (menu_page == MenuPadControls && pad_binding >= 0) {
		pad_binding = -1;
		return;
	}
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
			menu_zone = Cycle(menu_zone, step, StageList_GroupCount());
			menu_act = 0;
		} else {
			menu_act = Cycle(menu_act, step, StageList_Group(menu_zone)->count);
		}
	} else {
		row = option_rows[row];
		if (row == OptMusic) music = SDL_clamp(music + step, 0, 4);
		else if (row == OptSfx) effects = SDL_clamp(effects + step, 0, 4);
		else if (row == OptSize) control_size = SDL_clamp(control_size + step, 0, 2);
		else if (row == OptLanguage) language = (language + 1) % 2;
		else if (row == OptOpacity) Input_SetOpacity(Input_GetOpacity() + step);
		else if (row == OptHaptics) Input_SetHaptics(!Input_GetHaptics());
		else if (row == OptStick) Input_SetTouchMode(!Input_GetTouchMode());
		Sound_SetLevels(music * 25, effects * 25);
		SaveSettings();
		if (row == OptSfx || row == OptHaptics || row == OptStick)
			Sound_PlaySfx(sfx_Ring);
		if (row == OptHaptics || row == OptStick)
			Feedback_Tap(0.30f, 25); // Let the player feel a toggle immediately.
	}
}

// Movement inside the main menu: the save bar is full width, the buttons form
// a 2x2 grid above it. Horizontal stays inside a grid row, vertical moves
// between rows and drops out to the save bar.
static int HomeStep(int index, int horizontal, int vertical)
{
	if (horizontal) {
		if (index >= 1 && index <= 4) {
			int cell = index - 1;
			if ((cell % 2) + horizontal >= 0 && (cell % 2) + horizontal <= 1)
				return index + horizontal;
		}
		return index;
	}
	if (vertical) {
		if (vertical > 0) {
			if (index == 0) return 1;          // Save bar -> first button row.
			if (index <= 2) return index + 2;  // Upper row -> lower row.
			return 0;                          // Lower row -> save bar.
		}
		if (index == 0) return 3;              // Save bar -> lower row.
		if (index >= 3) return index - 2;      // Lower row -> upper row.
		return 0;                              // Upper row -> save bar.
	}
	return index;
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
		selected = focused_slot;
		return;
	}
	Menu_Open(replacement == MenuPlayStage ? MenuStages : MenuHome);
}

MenuAction Menu_Update(uint8_t pressed)
{
	int count = RowCount();
	if (!count) return MenuStay;
#if SCP_TOUCH_UI
	// While a button is being repositioned only BACK is honoured.
	if (Input_TouchMoveActive()) {
		if (back_requested) {
			back_requested = SDL_FALSE;
			Input_TouchMoveCancel();
		}
		return MenuStay;
	}
#endif
	if (menu_page == MenuControls && binding >= 0) {
		int scancode = Input_TakePressedScancode();
		// Escape, a tap, or a five-second timeout cancels rebinding; any
		// other key press is the new binding (even the old "back" key).
		if (scancode == SDL_SCANCODE_ESCAPE || scancode == SDL_SCANCODE_AC_BACK) {
			back_requested = SDL_FALSE;
			binding = -1;
			return MenuStay;
		}
		if (scancode >= 0) {
			if (Input_SetKey((ControlKey)binding, scancode))
				Sound_PlaySfx(sfx_Ring);
			binding = -1;
			return MenuStay;
		}
		if (back_requested || SDL_GetTicks() - bind_start > 5000) {
			back_requested = SDL_FALSE;
			binding = -1;
		}
		return MenuStay;
	}
	if (menu_page == MenuPadControls && pad_binding >= 0) {
		int button = Gamepad_TakePressedButton();
		// BACK/HOME, Escape, a tap or five seconds cancels the rebinding.
		if (button == SDL_CONTROLLER_BUTTON_BACK || button == SDL_CONTROLLER_BUTTON_GUIDE) {
			back_requested = SDL_FALSE;
			pad_binding = -1;
			return MenuStay;
		}
		if (button >= 0) {
			if (Gamepad_SetButton((PadAction)pad_binding, button))
				Sound_PlaySfx(sfx_Ring);
			pad_binding = -1;
			return MenuStay;
		}
		if (back_requested || SDL_GetTicks() - pad_bind_start > 5000) {
			back_requested = SDL_FALSE;
			pad_binding = -1;
		}
		return MenuStay;
	}
	if (back_requested || (pressed & JPAD_B)) {
		back_requested = SDL_FALSE;
		if (menu_page == MenuPause) return MenuResume;
		if (menu_page == MenuNewGameSlot) CancelReplacement();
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
		else if (menu_page == MenuControls || menu_page == MenuPadControls) Menu_Open(controls_parent);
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
		if (menu_page == MenuHome) {
			// Row 0 is the wide save bar; rows 1-4 are the 2x2 button grid.
			selected = HomeStep(selected, horizontal, vertical);
		} else {
			selected = Cycle(selected, vertical, count);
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
		case 3: controls_parent = MenuHome; Menu_Open(MenuControls); break;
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
				Menu_Open(MenuNewGameSlot);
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
	case MenuNewGameSlot:
		// An occupied slot reached from "New Game" offers to continue it,
		// overwrite it, or go back to the slot list.
		if (selected == 0) {
			replace_from_new_save = false;
			Menu_Open(MenuHome);
			return MenuContinue;
		}
		if (selected == 1) {
			replace_from_new_save = false;
			return replacement;
		}
		CancelReplacement();
		break;
	case MenuOptions:
		// Every other row is a stepper, so only BACK lands here.
		Menu_Open(options_parent);
		break;
	case MenuControls: {
#if SCP_TOUCH_UI
		int pad_row = TouchControlCount;
#else
		int pad_row = CtrlCount;
#endif
		if (selected < pad_row) {
#if SCP_TOUCH_UI
			// Hide the panel and let the next drag place the button.
			Input_TouchMoveStart(selected);
#else
			binding = selected;
			bind_start = SDL_GetTicks();
			Input_DiscardPressedScancode(); // The activating key isn't the new binding.
#endif
		} else if (selected == pad_row) {
			Menu_Open(MenuPadControls);
		} else if (selected == pad_row + 1) {
#if SCP_TOUCH_UI
			Input_ResetControlLayout();
#else
			Input_ResetKeys();
#endif
			Sound_PlaySfx(sfx_Ring);
		} else {
			Menu_Open(controls_parent);
		}
		break;
	}
	case MenuPadControls:
		if (selected < PadCount) {
			pad_binding = selected;
			pad_bind_start = SDL_GetTicks();
			Gamepad_DiscardPressedButton();
		} else if (selected == PadCount) {
			Gamepad_ResetButtons();
			Sound_PlaySfx(sfx_Ring);
		} else {
			Menu_Open(controls_parent);
		}
		break;
	case MenuPause:
		if (selected == 0) return MenuResume;
		if (selected == 1) {
			options_parent = MenuPause;
			Menu_Open(MenuOptions);
			break;
		}
		if (selected == 2) {
			controls_parent = MenuPause;
			Menu_Open(MenuControls);
			break;
		}
		return MenuExitLevel;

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
		else if (*s == 0xD0 && s[1] == 0x81) { s++; glyph = letters[5]; }      // Ё -> Е
		else if (*s == 0xD1 && s[1] == 0x91) { s++; glyph = letters[5]; }      // ё -> Е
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

// Width of a pixel-font string, in the same units Text() advances by.
static float TextWidth(const char *str, float size)
{
	int count = 0;
	for (const Uint8 *p = (const Uint8 *)str; *p; p++)
		if ((*p & 0xC0) != 0x80) count++;
	return (6 * count - 1) * size;
}

// Right-align a label so its last pixel stops at `right`.
static void TextRight(SDL_Renderer *r, const char *str, float right, float y, float size,
                      SDL_Color color)
{
	Text(r, str, right - TextWidth(str, size) / 2, y, size, color, 1);
}


static const SDL_Color navy = {9, 25, 52, 248}, blue = {30, 55, 87, 255};
static const SDL_Color gold = {255, 206, 74, 255}, white = {236, 248, 255, 255};

// Shown while a touch button is being repositioned: the panel is hidden so the
// overlay stays visible, and this bar explains what the next tap does.
void Menu_DrawMoveHint(SDL_Renderer *r)
{
	SDL_FRect area = screen_layout.safe;
	float w = SDL_min(area.w - 16, 300), h = 22;
	SDL_FRect bar = {area.x + (area.w - w) / 2, area.y + 6, w, h};
	Fill(r, bar, navy);
	Fill(r, (SDL_FRect){bar.x, bar.y, bar.w, 1.5f}, gold);
	Text(r, LanguageText("ПЕРЕТАЩИТЕ КНОПКУ И ОТПУСТИТЕ", "DRAG THE BUTTON AND RELEASE"),
	     bar.x + bar.w / 2, bar.y + (h - 7) / 2, 0.72f, gold, 1);
}

// Explicit short labels: the pixel font has no glyph for many characters
// returned by SDL_GetKeyName, which used to render as dots/question marks.
#if !SCP_TOUCH_UI
static const char *ScancodeLabel(int sc)
{
	switch (sc) {
	case SDL_SCANCODE_A: return "A";
	case SDL_SCANCODE_B: return "B";
	case SDL_SCANCODE_C: return "C";
	case SDL_SCANCODE_D: return "D";
	case SDL_SCANCODE_E: return "E";
	case SDL_SCANCODE_F: return "F";
	case SDL_SCANCODE_G: return "G";
	case SDL_SCANCODE_H: return "H";
	case SDL_SCANCODE_I: return "I";
	case SDL_SCANCODE_J: return "J";
	case SDL_SCANCODE_K: return "K";
	case SDL_SCANCODE_L: return "L";
	case SDL_SCANCODE_M: return "M";
	case SDL_SCANCODE_N: return "N";
	case SDL_SCANCODE_O: return "O";
	case SDL_SCANCODE_P: return "P";
	case SDL_SCANCODE_Q: return "Q";
	case SDL_SCANCODE_R: return "R";
	case SDL_SCANCODE_S: return "S";
	case SDL_SCANCODE_T: return "T";
	case SDL_SCANCODE_U: return "U";
	case SDL_SCANCODE_V: return "V";
	case SDL_SCANCODE_W: return "W";
	case SDL_SCANCODE_X: return "X";
	case SDL_SCANCODE_Y: return "Y";
	case SDL_SCANCODE_Z: return "Z";
	case SDL_SCANCODE_0: return "0";
	case SDL_SCANCODE_1: return "1";
	case SDL_SCANCODE_2: return "2";
	case SDL_SCANCODE_3: return "3";
	case SDL_SCANCODE_4: return "4";
	case SDL_SCANCODE_5: return "5";
	case SDL_SCANCODE_6: return "6";
	case SDL_SCANCODE_7: return "7";
	case SDL_SCANCODE_8: return "8";
	case SDL_SCANCODE_9: return "9";
	case SDL_SCANCODE_SPACE: return "SPACE";
	case SDL_SCANCODE_RETURN: return "ENTER";
	case SDL_SCANCODE_ESCAPE: return "ESC";
	case SDL_SCANCODE_TAB: return "TAB";
	case SDL_SCANCODE_BACKSPACE: return "BACK";
	case SDL_SCANCODE_LSHIFT: return "LSHIFT";
	case SDL_SCANCODE_RSHIFT: return "RSHIFT";
	case SDL_SCANCODE_LCTRL: return "LCTRL";
	case SDL_SCANCODE_RCTRL: return "RCTRL";
	case SDL_SCANCODE_LALT: return "LALT";
	case SDL_SCANCODE_RALT: return "RALT";
	case SDL_SCANCODE_UP: return "UP";
	case SDL_SCANCODE_DOWN: return "DOWN";
	case SDL_SCANCODE_LEFT: return "LEFT";
	case SDL_SCANCODE_RIGHT: return "RIGHT";
	default: return "KEY";
	}
}

static void KeyLabel(char *dst, size_t size, ControlKey key)
{
	const char *label = ScancodeLabel(Input_GetKey(key));
	SDL_strlcpy(dst, label, size);
}
#endif

static const char *OptionValue(int option_row)
{
	switch (option_row) {
	case OptMusic: return amounts[music];
	case OptSfx: return amounts[effects];
	case OptSize: return language ? sizes_en[control_size] : sizes_ru[control_size];
	case OptLanguage: return language ? "ENGLISH" : "РУССКИЙ";
	case OptOpacity: return opacity_amounts[Input_GetOpacity()];
	case OptHaptics: return language ? off_on_en[Input_GetHaptics() != 0] : off_on_ru[Input_GetHaptics() != 0];
	case OptStick: return language ? pad_mode_en[Input_GetTouchMode() != 0] : pad_mode_ru[Input_GetTouchMode() != 0];
	default: return "";
	}
}

// Two pixel steps at each corner give the panel and its controls a tile-like edge.
static void HomePlate(SDL_Renderer *r, SDL_FRect b, SDL_Color color)
{
	Fill(r, (SDL_FRect){b.x + 3, b.y, b.w - 6, b.h}, color);
	Fill(r, (SDL_FRect){b.x + 1, b.y + 1, b.w - 2, b.h - 2}, color);
	Fill(r, (SDL_FRect){b.x, b.y + 3, b.w, b.h - 6}, color);
}

static SDL_FRect Inset(SDL_FRect b, float n)
{
	return (SDL_FRect){b.x+n, b.y+n, b.w-2*n, b.h-2*n};
}

// Each row describes eight pixels, from the leftmost bit to the rightmost.
static void HomeIcon(SDL_Renderer *r, int button, float x, float y, SDL_Color ink)
{
	static const Uint8 icons[][8] = {
		{0x80,0xc0,0xf0,0xfc,0xfc,0xf0,0xc0,0x80}, // Play
		{0x18,0x3c,0x24,0xbd,0xdb,0x99,0x81,0xff}, // Map with pin
		{0x18,0x5a,0x7e,0xe7,0xe7,0x7e,0x5a,0x18}, // Gear
		{0x00,0x66,0x7e,0xdb,0x8d,0xdb,0xe7,0xc3}, // Gamepad
	};
	for (int row = 0; row < 8; row++)
		for (int col = 0; col < 8; col++)
			if (icons[button][row] & (0x80 >> col))
				Fill(r, (SDL_FRect){x + col*1.5f,y + row*1.5f,1.5f,1.5f}, ink);
}

static void DrawHome(SDL_Renderer *r)
{
	static const char *const home_ru[] = {"НОВАЯ ИГРА", "ВЫБОР ЗОНЫ", "НАСТРОЙКИ", "УПРАВЛЕНИЕ"};
	static const char *const home_en[] = {"NEW GAME", "SELECT ZONE", "SETTINGS", "CONTROLS"};
	const SDL_Color outline = {7, 12, 40, 255}, panel_blue = {9, 29, 80, 255};
	const SDL_Color border = {88, 132, 224, 255}, button_blue = {16, 46, 114, 255};
	const SDL_Color yellow = {255, 202, 39, 255};
	SDL_FRect panel = Panel();
	HomePlate(r, panel, outline);
	HomePlate(r, Inset(panel, 1), border);
	HomePlate(r, Inset(panel, 2), panel_blue);
	for (int i = 1; i <= 4; i++) {
		SDL_FRect b = Row(i);
		bool focus = selected == i;
		HomePlate(r, b, focus ? yellow : border);
		HomePlate(r, Inset(b, focus ? 2 : 1), button_blue);
		HomeIcon(r, i-1, b.x + 12, b.y + 5, focus ? yellow : white);
		const char *label = LanguageText(home_ru[i-1], home_en[i-1]);
		float size = SDL_min(1.55f, (b.w - 37) / TextWidth(label, 1));
		Text(r, label, b.x + 32, b.y + (b.h - 7*size)/2, size, white, 0);
	}

	SDL_FRect slot = Row(0);
	HomePlate(r, slot, selected == 0 ? white : outline);
	HomePlate(r, Inset(slot, selected == 0 ? 2 : 1), yellow);
	float x = slot.x + 12, y = slot.y + 6;
	Fill(r, (SDL_FRect){x,y,16,16}, outline);
	Fill(r, (SDL_FRect){x+1,y+1,14,14}, button_blue);
	Fill(r, (SDL_FRect){x+4,y+1,8,5}, white);
	Fill(r, (SDL_FRect){x+9,y+1,2,3}, outline);
	Fill(r, (SDL_FRect){x+3,y+9,10,6}, white);
	Fill(r, (SDL_FRect){x+5,y+11,6,1}, border);
	char title[24], location[80];
	SDL_snprintf(title, sizeof(title), LanguageText("СЛОТ %d", "SLOT %d"), SaveGame_GetSlot() + 1);
	if (has_save)
		SaveLocation(location, sizeof(location), saved_zone, saved_act);
	else
		SDL_strlcpy(location, LanguageText("ПУСТО - ВЫБЕРИТЕ СЛОТ", "EMPTY - SELECT A SAVE"), sizeof(location));
	Text(r, title, slot.x + 39, slot.y + 4, 1.45f, outline, 0);
	float detail_size = SDL_min(1.0f, (slot.w - 62) / TextWidth(location, 1));
	Text(r, location, slot.x + 39, slot.y + 17, detail_size, outline, 0);
	for (int i = 0; i < 5; i++) {
		Fill(r, (SDL_FRect){slot.x+slot.w-17+i,slot.y+8+i,3,2}, outline);
		Fill(r, (SDL_FRect){slot.x+slot.w-17+i,slot.y+17-i,3,2}, outline);
	}
}

void Menu_Draw(SDL_Renderer *r)
{
#if SCP_TOUCH_UI
	// Repositioning a button hides the panel so the overlay stays visible.
	if (Input_TouchMoveActive()) return;
#endif
	if (menu_page == MenuHome) {
		DrawHome(r);
		return;
	}
	static const char *const replace_ru[] = {"ИГРАТЬ", "ЗАМЕНИТЬ", "НАЗАД"};
	static const char *const replace_en[] = {"PLAY", "REPLACE", "BACK"};
	static const char *const stages_ru[] = {"ЗОНА", "АКТ", "ИГРАТЬ", "НАЗАД"};
	static const char *const stages_en[] = {"ZONE", "ACT", "PLAY", "BACK"};
	static const char *const options_ru[] = {"МУЗЫКА", "ЭФФЕКТЫ", "РАЗМЕР", "ЯЗЫК", "ПРОЗРАЧНОСТЬ", "ВИБРАЦИЯ", "ДЖОЙСТИК", "НАЗАД"};
	static const char *const options_en[] = {"MUSIC", "SFX", "SIZE", "LANGUAGE", "OPACITY", "HAPTICS", "STICK", "BACK"};
	static const char *const pause_ru[] = {"ПРОДОЛЖИТЬ", "НАСТРОЙКИ", "УПРАВЛЕНИЕ", "В ГЛАВНОЕ МЕНЮ"};
	static const char *const pause_en[] = {"RESUME", "SETTINGS", "CONTROLS", "MAIN MENU"};
	const char *const *replace = language ? replace_en : replace_ru;
	const char *const *stages = language ? stages_en : stages_ru;
	const char *const *options = language ? options_en : options_ru;
	const char *const *pause = language ? pause_en : pause_ru;
	SDL_FRect panel = Panel();
	Fill(r, (SDL_FRect){0, 0, screen_layout.width, screen_layout.height}, (SDL_Color){5,14,33,145});
	Fill(r, panel, navy);
	Fill(r, (SDL_FRect){panel.x, panel.y, panel.w, 1.5f}, gold);
	{
		const char *heading = menu_page == MenuNewGameSlot ? LanguageText("СЛОТ", "SAVE SLOT") :
		                      menu_page == MenuDeleteConfirm ? LanguageText("УДАЛИТЬ СОХРАНЕНИЕ?", "DELETE SAVE?") :
		                      menu_page == MenuSlotActions ? LanguageText("СЛОТ", "SAVE SLOT") :
		                      menu_page == MenuSlots ? (choose_new_save ? LanguageText("НОВАЯ ИГРА", "NEW GAME") : LanguageText("СОХРАНЕНИЯ", "SAVES")) :
		                      menu_page == MenuOptions ? LanguageText("НАСТРОЙКИ", "SETTINGS") :
		                      menu_page == MenuControls ? LanguageText("УПРАВЛЕНИЕ", "CONTROLS") :
		                      menu_page == MenuPadControls ? LanguageText("ГЕЙМПАД", "GAMEPAD") :
	                      menu_page == MenuStages ? LanguageText("ВЫБОР ЗОНЫ", "SELECT ZONE") : LanguageText("ПАУЗА", "PAUSE");
		if (menu_page == MenuSlotActions || menu_page == MenuDeleteConfirm) {
			char slot_title[24];
			SDL_snprintf(slot_title, sizeof(slot_title), language ? "SLOT %d" : "СЛОТ %d", focused_slot + 1);
			Text(r, menu_page == MenuDeleteConfirm ? LanguageText("УДАЛИТЬ СОХРАНЕНИЕ?", "DELETE SAVE?") : slot_title, panel.x + 12, panel.y + 10, 1.8f, gold, 0);
		} else if (menu_page == MenuControls || menu_page == MenuPadControls) {
			Text(r, heading, panel.x + 10, panel.y + 5, 1.3f, gold, 0);
		} else {
		Text(r, heading, panel.x + 12, panel.y + 10, 1.8f, gold, 0);
		}
	}
	int count = RowCount();
	for (int i = 0; i < count; i++) {
		SDL_FRect row = Row(i);
		SDL_Color fg = i == selected ? navy : white;
		SDL_Color button = i == selected ? gold : blue;
		if ((menu_page == MenuSlotActions || menu_page == MenuNewGameSlot) && i == 1)
			button = i == selected ? (SDL_Color){235, 102, 79, 255} : (SDL_Color){100, 45, 50, 255};
		Fill(r, row, button);
		if (menu_page == MenuControls || menu_page == MenuPadControls) {
			float cy = row.y + row.h / 2;
			static const char *const actions_ru[] = {"ВЛЕВО", "ВПРАВО", "ВВЕРХ", "ВНИЗ", "ПРЫЖОК", "РАЗВОРОТ", "ПАУЗА"};
			static const char *const actions_en[] = {"LEFT", "RIGHT", "UP", "DOWN", "JUMP", "SPIN DASH", "PAUSE"};
			const char *const *actions = language ? actions_en : actions_ru;
			if (menu_page == MenuPadControls) {
				if (i < PadCount) {
					Text(r, actions[i], row.x + 7, cy - 3.5f, 0.85f, fg, 0);
					if (pad_binding == i)
						TextRight(r, LanguageText("КНОПКА...", "PRESS BUTTON..."), row.x + row.w - 7, cy - 3.5f, 0.85f, gold);
					else
						TextRight(r, Gamepad_ButtonName(Gamepad_GetButton((PadAction)i)),
						          row.x + row.w - 7, cy - 3.5f, 0.85f, fg);
				} else {
					const char *action = i == PadCount ? LanguageText("СБРОС", "RESET") : LanguageText("НАЗАД", "BACK");
					Text(r, action, row.x + row.w / 2, cy - 3.5f, 0.85f, fg, 1);
				}
			} else {
#if SCP_TOUCH_UI
				// Touch builds move the drawn buttons instead of rebinding keys.
				static const char *const touch_ru[] = {"КНОПКА ХОДЬБЫ", "КНОПКА ПРЫЖКА", "КНОПКА ПАУЗЫ"};
				static const char *const touch_en[] = {"MOVEMENT PAD", "JUMP BUTTON", "PAUSE BUTTON"};
				const char *const *touch = language ? touch_en : touch_ru;
				if (i < TouchControlCount) {
					Text(r, touch[i], row.x + 7, cy - 3.5f, 0.85f, fg, 0);
					TextRight(r, LanguageText("ДВИГАТЬ", "MOVE"), row.x + row.w - 7, cy - 3.5f, 0.85f, fg);
				} else if (i == TouchControlCount) {
					Text(r, LanguageText("ГЕЙМПАД", "GAMEPAD"), row.x + row.w / 2, cy - 3.5f, 0.85f, fg, 1);
				} else {
					const char *action = i == TouchControlCount + 1 ? LanguageText("СБРОС", "RESET") : LanguageText("НАЗАД", "BACK");
					Text(r, action, row.x + row.w / 2, cy - 3.5f, 0.85f, fg, 1);
				}
#else
				if (i < CtrlCount) {
					char key[32];
					Text(r, actions[i], row.x + 7, cy - 3.5f, 0.85f, fg, 0);
					if (binding == i)
						TextRight(r, LanguageText("КЛАВИША...", "PRESS KEY..."), row.x + row.w - 7, cy - 3.5f, 0.85f, gold);
					else {
						KeyLabel(key, sizeof(key), (ControlKey)i);
						TextRight(r, key, row.x + row.w - 7, cy - 3.5f, 0.85f, fg);
					}
				} else if (i == CtrlCount) {
					Text(r, LanguageText("ГЕЙМПАД", "GAMEPAD"), row.x + row.w / 2, cy - 3.5f, 0.85f, fg, 1);
				} else {
					const char *action = i == CtrlCount + 1 ? LanguageText("СБРОС", "RESET") : LanguageText("НАЗАД", "BACK");
					Text(r, action, row.x + row.w / 2, cy - 3.5f, 0.85f, fg, 1);
				}
#endif
			}
			continue;
		}
		if (menu_page == MenuSlots && i < SAVE_SLOT_COUNT) {
			uint8_t zone, act;
			char label[64];
			const bool occupied = SaveGame_ReadSlot((uint8_t)i, &zone, &act);
			SDL_snprintf(label, sizeof(label), language ? "SLOT %d" : "СЛОТ %d", i + 1);
			Text(r, label, row.x + 12, row.y + 5, 1.25f, fg, 0);
			if (occupied) {
				char location[64];
				SaveLocationShort(location, sizeof(location), zone, act);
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
		                    menu_page == MenuNewGameSlot ? replace[i] :
		                    menu_page == MenuStages ? stages[i] : menu_page == MenuPause ? pause[i] :
		                    menu_page == MenuOptions ? options[option_rows[i]] : "";
		float cy = row.y + row.h / 2;
		if (IsStepper(i)) {
			char act[4];
			SDL_snprintf(act, sizeof(act), "%d", menu_act + 1);
			const char *value = menu_page == MenuStages ?
			                    (i == 0 ? (language ? StageList_Group(menu_zone)->en : StageList_Group(menu_zone)->ru) : act) :
			                    menu_page == MenuOptions ? OptionValue(option_rows[i]) : act;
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
