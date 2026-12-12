#pragma once

// Keep the desktop launcher icon in sync with the in-game icon choice.
//
// On Linux desktops (X11 and Wayland alike) the dock/launcher icon comes from
// the application's .desktop entry, not from the window (Wayland has no
// client-side window icon at all). This installs/updates that entry and writes
// the selected icon into the hicolor theme. No-op on other platforms.
void DesktopIcon_Sync(void);
