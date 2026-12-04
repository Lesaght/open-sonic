<div align="center">

# 🌀 SoniCPort

**Открытый порт Sonic the Hedgehog (Sonic 1) на C с SDL2**

[![Release](https://img.shields.io/github/v/release/Lesaght/open-sonic?style=for-the-badge&logo=github&label=release)](https://github.com/Lesaght/open-sonic/releases)
[![Platforms](https://img.shields.io/badge/platforms-macOS%20%7C%20Windows%20%7C%20iOS%20%7C%20Android-blue?style=for-the-badge)](https://github.com/Lesaght/open-sonic/releases)
[![Telegram](https://img.shields.io/badge/full%20builds-Telegram-2AABEE?style=for-the-badge&logo=telegram)](https://t.me/sonic28/107)

</div>

---

## 📌 О проекте

SoniCPort — это порт классического **Sonic the Hedgehog** на язык C с использованием SDL2. Игра запускается на компьютерах и мобильных устройствах, сохраняет прогресс и поддерживает русский и английский интерфейс.

Репозиторий содержит полный исходный код, ресурсы, инструменты генерации данных и проекты сборки для всех поддерживаемых платформ.

## ✨ Возможности

- 🎬 Меню, выбор зоны и спецэтапов, три слота сохранений с автосохранением
- 🌍 Переключение языка интерфейса: русский / английский
- 🔊 Отдельная регулировка музыки и звуковых эффектов
- 📱 Сенсорное управление на телефоне: круглый крестовик и кнопка прыжка работают одновременно
- 💾 Совместимость со старыми сохранениями `progress.bin`
- 🎵 Оригинальный саундтрек Sonic 1 в формате MP3 и эффекты в WAV

## 📥 Готовые сборки

Готовые архивы для скачивания — на [странице релизов](https://github.com/Lesaght/open-sonic/releases).

| Платформа | Архив в релизе |
|---|---|
| 🍎 macOS | `SoniCPort-macOS-lite.zip` |
| 🪟 Windows x64 | `SoniCPort-Windows-lite.zip` |
| 📱 iOS 17+ (arm64) | `SoniCPort-iOS-lite.zip` |
| 🤖 Android 5.0+ | `SoniCPort-Android-lite.zip` |

> 💡 **Полные версии с оригинальным качеством звука** доступны в Telegram:
> **[https://t.me/sonic28/107](https://t.me/sonic28/107)**
>
> iOS-сборка подписана ad-hoc — для установки её нужно переподписать своим сертификатом
> (Xcode, AltStore, Sideloadly). Android APK подписан debug-ключом.

## 🎮 Управление

| Действие | Клавиша |
|---|---|
| Движение | ← ↑ → ↓ |
| Прыжок | Пробел |
| Пауза | Enter |
| Назад | Esc |

В меню работают мышь, стрелки и Enter. На телефоне — виртуальный крестовик слева и кнопка прыжка справа; кнопка в правом верхнем углу открывает паузу.

## 🛠 Сборка из исходников

### macOS

```sh
brew install cmake pkg-config mpg123
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_POLICY_VERSION_MINIMUM=3.5
cmake --build build --config Release --parallel
```

Запускай `./bin/SoniCPort` **из корня проекта**: исполняемый файл лежит в `bin/`, а папка `audio_source/` — рядом с ним. Оттуда игра загружает музыку и эффекты.

### Windows

Нужны MinGW-w64 (x86_64) и `libmpg123`. Сборка ведётся через CMake с toolchain-файлом для MinGW, Output — `bin/SoniCPort.exe`.

### iOS

Используется `project.yml` (XcodeGen) и полный Xcode. Минимальная версия — iOS 17, архитектура arm64. SDL2 и mpg123 собираются как часть проекта.

### Android

Проект Gradle лежит в `android/` (compileSdk 31, NDK 23.1.7779620). Нужен JDK и Android SDK.

## 📁 Структура

| Папка | Назначение |
|---|---|
| `src/` | Исходный код игры и бэкенды SDL2 |
| `res/`, `levels/` | Ресурсы и раскладки уровней |
| `audio_source/` | Музыка и звуковые эффекты |
| `lib/SDL/` | Встроенный SDL2 |
| `bin2h/`, `tools/` | Генерация заголовков и служебные скрипты |
| `android/`, `ios/` | Проекты мобильных сборок |
| `_maps/`, `map16/`, `map256/`, `collide/`, `demodata/`, `sound/` | Исходные данные дизассемблированной ROM |

## 📝 English summary

SoniCPort is an open-source port of Sonic the Hedgehog (Sonic 1) written in C with SDL2. It runs on macOS, Windows, iOS and Android, supports Russian/English UI, three save slots, separate music/SFX volume and touch controls.

- **Downloads:** [GitHub Releases](https://github.com/Lesaght/open-sonic/releases)
- **Full-quality versions with original audio:** https://t.me/sonic28/107
- **Run on desktop:** execute `bin/SoniCPort` from the repo root — `audio_source/` must stay next to `bin/`.
- **iOS:** ad-hoc signed IPA; re-sign with your own certificate to install.
