#pragma once

#include <SDL.h>
#include <stdint.h>

// Actions that can be rebound to an SDL game controller button. The D-pad and
// left stick always drive directions; these bindings add/alternate buttons.
typedef enum {
	PadLeft, PadRight, PadUp, PadDown, PadJump, PadSpin, PadPause, PadCount
} PadAction;

void Gamepad_Init(void);
void Gamepad_Quit(void);

// Feed every SDL event here so controllers can be hot-plugged and button
// presses can be captured by the binding screen.
void Gamepad_Event(const SDL_Event *event);

// Mega Drive joypad bits (JPAD_* from Joypad.h), ready to be OR-ed into the
// state returned by Input_GetState1.
uint8_t Gamepad_GetState(void);

int Gamepad_IsConnected(void);
const char *Gamepad_Name(void);

// -1 means "unbound" (only used for directions, which use the D-pad/stick).
int Gamepad_GetButton(PadAction action);
int Gamepad_SetButton(PadAction action, int button);
void Gamepad_ResetButtons(void);
void Gamepad_LoadButtons(void);
void Gamepad_SaveButtons(void);
const char *Gamepad_ButtonName(int button);

int Gamepad_TakePressedButton(void);
void Gamepad_DiscardPressedButton(void);

// Short rumble on the connected controller, when SDL supports it.
void Gamepad_Rumble(Uint16 low, Uint16 high, Uint32 length_ms);
