#pragma once

#include <SDL.h>

// Small haptic-feedback abstraction: a short buzz on the device's vibrator
// (Android) or rumble-capable controller/pad. Missing hardware is a no-op.
void Feedback_Init(void);
void Feedback_Quit(void);
void Feedback_Enable(int enabled);
void Feedback_Tap(float strength, Uint32 length_ms);
