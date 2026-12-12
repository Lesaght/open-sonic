#!/bin/sh
# Keep audio_source/ next to the executable from the game's point of view.
cd /app/share/SoniCPort || exit 1
exec /app/bin/SoniCPort "$@"
