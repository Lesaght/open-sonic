#pragma once

#include <stdint.h>

typedef enum { MenuClosed, MenuHome, MenuSlots, MenuSlotActions, MenuDeleteConfirm, MenuStages, MenuOptions, MenuControls, MenuPadControls, MenuPause, MenuNewGameSlot } MenuPage;
typedef enum { MenuStay, MenuPlay, MenuPlayStage, MenuResume, MenuExitLevel, MenuContinue } MenuAction;

extern MenuPage menu_page;
extern int control_size;
void Menu_ResetStage(void);
void Menu_GetStage(int *zone, int *act);

void Menu_Open(MenuPage page);
MenuAction Menu_Update(uint8_t pressed);
void Menu_LoadSettings(void);
