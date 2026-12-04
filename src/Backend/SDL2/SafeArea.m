#import <UIKit/UIKit.h>
#include "SDL_syswm.h"

// UIKit reports in window points even when the SDL drawable uses Retina pixels.
void UIKit_SafeFractions(SDL_Window *window, float edges[4])
{
	SDL_SysWMinfo info;
	SDL_VERSION(&info.version);
	if (!SDL_GetWindowWMInfo(window, &info)) return;
	UIWindow *native = info.info.uikit.window;
	CGSize size = native.bounds.size;
	if (size.width <= 0 || size.height <= 0) return;
	UIEdgeInsets inset = native.safeAreaInsets;
	edges[0] = inset.left / size.width;
	edges[1] = inset.top / size.height;
	edges[2] = inset.right / size.width;
	edges[3] = inset.bottom / size.height;
}
