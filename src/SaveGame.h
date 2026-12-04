#pragma once

#include <stdbool.h>
#include <stdint.h>

#define SAVE_SLOT_COUNT 3

// Refresh the slot when entering the title screen. A special stage uses zone 6.
bool SaveGame_Read(uint8_t *zone, uint8_t *act);
bool SaveGame_ReadSlot(uint8_t slot, uint8_t *zone, uint8_t *act);
void SaveGame_SelectSlot(uint8_t slot);
bool SaveGame_DeleteSlot(uint8_t slot);
uint8_t SaveGame_GetSlot(void);
void SaveGame_SetActive(bool active);
void SaveGame_NewRun(void);
void SaveGame_Resume(void);
void SaveGame_AtLevelStart(void);
void SaveGame_AtCheckpoint(void);
void SaveGame_AtSpecialStart(void);
void SaveGame_RestoreCheckpointStats(void);
void SaveGame_RestoreObjects(void);
