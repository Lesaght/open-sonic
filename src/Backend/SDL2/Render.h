#pragma once

#include "SDL.h"

#if defined(__ANDROID__) || defined(__IPHONEOS__) || defined(SCP_FORCE_TOUCH_UI)
#define SCP_TOUCH_UI 1
#else
#define SCP_TOUCH_UI 0
#endif

// All overlay geometry uses these scaled, full-window coordinates.
typedef struct {
	float width, height;
	SDL_FRect safe;
} ScreenLayout;

extern ScreenLayout screen_layout;
void Menu_Draw(SDL_Renderer *renderer);
void Menu_DrawMoveHint(SDL_Renderer *renderer);
void Menu_Pointer(float x, float y);
void Menu_Back(void);
void Input_ClearTouch(void);
void Input_DrawControls(SDL_Renderer *renderer);
const char *Render_AppIconName(void);
const unsigned char *Render_AppIconPixels(void);
int Render_AppIconWidth(void);
int Render_AppIconHeight(void);

// On-screen controls (touch builds only). The Controls tab lets the player
// drag each button to a comfortable spot instead of rebinding keys.
typedef enum { TouchPad, TouchJump, TouchPause, TouchControlCount } TouchControl;

int Input_TouchMoveActive(void);
void Input_TouchMoveStart(int control);
void Input_TouchMoveTo(float x, float y);
void Input_TouchMoveNudge(float dx, float dy);
void Input_TouchMoveFinish(void);
void Input_TouchMoveCancel(void);
void Input_ResetControlLayout(void);
void Input_LoadControls(void);
void Input_SaveControls(void);

// Remappable PC keyboard controls.
typedef enum {
	CtrlLeft, CtrlRight, CtrlUp, CtrlDown, CtrlJump, CtrlSpin, CtrlPause, CtrlCount
} ControlKey;
int Input_GetKey(ControlKey key);
int Input_SetKey(ControlKey key, int scancode);
const char *Input_GetKeyName(ControlKey key);
void Input_ResetKeys(void);
void Input_LoadKeys(void);
void Input_SaveKeys(void);
int Input_TakePressedScancode(void);
void Input_DiscardPressedScancode(void);

// Touch overlay preferences, persisted in settings.bin by the menu.
// opacity: 0..3 = 25/50/75/100%, touch_mode: 0 = D-pad, 1 = virtual stick.
int Input_GetOpacity(void);
void Input_SetOpacity(int value);
int Input_GetTouchMode(void);
void Input_SetTouchMode(int value);
int Input_GetHaptics(void);
void Input_SetHaptics(int value);
