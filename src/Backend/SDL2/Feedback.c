#include "Feedback.h"
#include "Gamepad.h"

// SDL has no haptic driver on iOS. Feedback.h includes SDL.h, so __IPHONEOS__
// is defined there before this check.
#if defined(__IPHONEOS__)
#include "Haptics.h"
#endif

static SDL_Haptic *haptic = NULL;
static int enabled = 1;

void Feedback_Init(void)
{
#if defined(__IPHONEOS__)
	iOS_HapticInit();
	Feedback_Enable(1);
	return;
#else
	if (SDL_InitSubSystem(SDL_INIT_HAPTIC) < 0) return;
	Feedback_Enable(1);
#endif
}

void Feedback_Quit(void)
{
#if defined(__IPHONEOS__)
	iOS_HapticQuit();
#endif
	if (haptic) {
		SDL_HapticClose(haptic);
		haptic = NULL;
	}
}

void Feedback_Enable(int value)
{
	enabled = value != 0;
}

void Feedback_Tap(float strength, Uint32 length_ms)
{
	if (!enabled) return;

#if defined(__IPHONEOS__)
	// No SDL haptics on iOS - use the Taptic Engine through UIKit.
	iOS_HapticTap(strength, length_ms);
#else
	// Devices can appear a moment after SDL starts (Android polls them).
	if (!haptic && SDL_NumHaptics() > 0) {
		haptic = SDL_HapticOpen(0);
		if (haptic && SDL_HapticRumbleInit(haptic) != 0) {
			SDL_HapticClose(haptic);
			haptic = NULL;
		}
	}
	if (haptic) SDL_HapticRumblePlay(haptic, strength, length_ms);
#endif
	// Rumble the gamepad too when one is connected.
	Uint16 magnitude = (Uint16)(65535.0f * (strength > 1.0f ? 1.0f : strength));
	Gamepad_Rumble(magnitude, magnitude, length_ms);
}
