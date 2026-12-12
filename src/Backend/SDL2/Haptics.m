#import <UIKit/UIKit.h>

#include "Haptics.h"

/*
 * UIKit's feedback generators drive the Taptic Engine directly. This is the
 * only way to get vibration on iOS: SDL's haptic subsystem has no iOS driver,
 * so SDL_NumHaptics() is always zero there. Generators are created per tap
 * because they are cheap and a single impact is what a short buzz needs.
 */
void iOS_HapticInit(void)
{
    // Nothing to keep alive: UIFeedbackGenerator prepares itself on demand.
}

void iOS_HapticQuit(void)
{
    // Nothing to release.
}

void iOS_HapticTap(float strength, uint32_t length_ms)
{
    (void)length_ms; // UIKit impacts are fixed-length; taps here are 20-30 ms.
    if (strength <= 0.0f) return;

    UIImpactFeedbackStyle style;
    if (strength < 0.25f)      style = UIImpactFeedbackStyleSoft;
    else if (strength < 0.5f)  style = UIImpactFeedbackStyleLight;
    else if (strength < 0.75f) style = UIImpactFeedbackStyleMedium;
    else                       style = UIImpactFeedbackStyleHeavy;

    UIImpactFeedbackGenerator *generator =
        [[UIImpactFeedbackGenerator alloc] initWithStyle:style];
    [generator prepare];
    [generator impactOccurred];
#if !__has_feature(objc_arc)
    [generator release];
#endif
}
