#pragma once

#include <stdint.h>

// Native iOS haptics. SDL2 ships no haptic backend for iOS, so Feedback_Tap()
// forwards short buzzes here instead of opening an SDL_Haptic device.
// On every other platform these are inert stubs (see Haptics.m).
void iOS_HapticInit(void);
void iOS_HapticQuit(void);
void iOS_HapticTap(float strength, uint32_t length_ms);
