# Android port

This directory contains an SDL2 Android project for SoniCPort.

## Requirements

- Android SDK + NDK (23.x recommended)
- Java 11+
- CMake (Android SDK CMake) / Ninja

## Build

1. Set `sdk.dir` in `local.properties` (or export `ANDROID_SDK_ROOT`).
2. Open this project’s `android/` directory in Android Studio, or build from CLI:

```sh
cd android
./gradlew assembleDebug
```

## Notes

- Native entry point is `libmain.so` built from project sources in `../src`.
- Audio assets are packaged by Gradle from the shared `../audio_source/` directory.
- SDL2 is built from `../lib/SDL`.
- mpg123 source is expected in `app/jni/mpg123` (libmpg123 + headers + config). If missing, provide libmpg123 for Android ABIs.
