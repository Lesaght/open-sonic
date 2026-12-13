<div align="center">

[![Open-Sonic — Соник на фоне пальм и водопадов Green Hill](docs/assets/open-sonic-hero.png)](https://github.com/Lesaght/open-sonic/releases/latest)

**Open-Sonic** · Неофициальный порт *Sonic the Hedgehog* на C и SDL2<br>Windows · macOS · Linux · Android · iOS

**[Скачать игру](#скачать-игру)**　·　[Скриншоты](#скриншоты)　·　[Управление](#управление)　·　[Сборка](#сборка)　·　[Сообщить об ошибке](https://github.com/Lesaght/open-sonic/issues)

</div>

## Скриншоты

<table>
  <tr>
    <td width="50%" align="center">
      <a href="docs/menu.png"><img src="docs/menu.png" alt="Русское главное меню с выбором зоны и слотом сохранения" width="100%"></a>
      <br><strong>Главное меню</strong> · Русский интерфейс
    </td>
    <td width="50%" align="center">
      <a href="docs/assets/green-hill.png"><img src="docs/assets/green-hill.png" alt="Соник бежит к кольцам мимо пальм и водопада в Green Hill" width="100%"></a>
      <br><strong>Green Hill</strong> · Акт 1
    </td>
  </tr>
  <tr>
    <td width="50%" align="center">
      <a href="docs/assets/spring-yard.png"><img src="docs/assets/spring-yard.png" alt="Соник и краб на фоне города в Spring Yard, внизу видны экранные кнопки" width="100%"></a>
      <br><strong>Spring Yard</strong> · Сенсорное управление
    </td>
    <td width="50%" align="center">
      <a href="docs/assets/special-stage.png"><img src="docs/assets/special-stage.png" alt="Кольца и цветные блоки во вращающемся лабиринте первого спецэтапа" width="100%"></a>
      <br><strong>Special Stage</strong> · Вращающийся лабиринт
    </td>
  </tr>
</table>

## С чего начать

- **Новая игра** — начните с Green Hill. Если текущий слот занят, выберите свободный, чтобы сохранить прежнее прохождение. Игра сохраняет прогресс в начале актов, на контрольных точках и при входе на спецэтап.
- **Выбор зоны** — переходите сразу к нужному акту, финальной битве или одному из шести спецэтапов.
- **Продолжить** — откройте жёлтую панель внизу главного меню и выберите один из трёх слотов. Старый файл `progress.bin` игра читает как первый слот.
- **Настройки** — переключайтесь между русским и английским интерфейсом, меняйте громкость музыки и эффектов по отдельности.

## Скачать игру

В [релизе 1.1.0](https://github.com/Lesaght/open-sonic/releases/tag/v1.1.0) игра называется **SoniCPort**. Выберите файл для своего устройства. На компьютере распакуйте архив целиком, чтобы игра нашла музыку и звуковые эффекты в `audio_source/`.

| Платформа | Скачать | Как запустить |
| :--- | :--- | :--- |
| **Windows** · x64 | [ZIP](https://github.com/Lesaght/open-sonic/releases/download/v1.1.0/SoniCPort-Windows-x86_64.zip) | Откройте `Play.bat`. |
| **macOS** · Apple Silicon | [ZIP](https://github.com/Lesaght/open-sonic/releases/download/v1.1.0/SoniCPort-macOS-arm64.zip) | Откройте `Play.command`. |
| **Linux** · x86-64 | [TAR.GZ](https://github.com/Lesaght/open-sonic/releases/download/v1.1.0/SoniCPort-Linux-x86_64.tar.gz) | Установите SDL2 и mpg123, затем выполните `./Play.sh`. Нужна glibc 2.36 или новее. |
| **Android** · ARMv7, ARM64, x86-64 | [APK](https://github.com/Lesaght/open-sonic/releases/download/v1.1.0/SoniCPort-Android.apk) | Откройте APK на устройстве. Тестовая сборка подписана отладочным ключом. |
| **iOS 17+** · arm64 | [IPA](https://github.com/Lesaght/open-sonic/releases/download/v1.1.0/SoniCPort-iOS-arm64.ipa) | Перед установкой переподпишите приложение с помощью сертификата Apple и профиля подготовки. |

[Все версии](https://github.com/Lesaght/open-sonic/releases) · [Контрольные суммы SHA-256](https://github.com/Lesaght/open-sonic/releases/download/v1.1.0/SHA256SUMS.txt)

## Управление

| Действие | Клавиатура | Геймпад |
| :--- | :--- | :--- |
| Бежать | <kbd>A</kbd> <kbd>D</kbd> или <kbd>←</kbd> <kbd>→</kbd> | Крестовина или левый стик |
| Смотреть вверх / присесть | <kbd>W</kbd> <kbd>S</kbd> или <kbd>↑</kbd> <kbd>↓</kbd> | Вверх / вниз |
| Прыгнуть | <kbd>Пробел</kbd>, <kbd>Z</kbd> или <kbd>C</kbd> | <kbd>A</kbd> или <kbd>X</kbd> |
| Разворот | <kbd>X</kbd> | <kbd>B</kbd> |
| Пауза | <kbd>P</kbd> или <kbd>Enter</kbd> | <kbd>Start</kbd> |

В меню работают мышь и стрелки. Нажмите <kbd>Enter</kbd> для выбора или <kbd>Esc</kbd> для возврата. Клавиши и кнопки геймпада можно переназначить в разделе **Управление**. Геймпад можно подключить во время игры.

**На телефоне** управляйте движением слева, а для прыжка нажимайте кнопку со стрелкой справа. В **Настройках** можно заменить крестовину стиком, изменить размер и прозрачность кнопок или отключить вибрацию. Чтобы передвинуть кнопки, откройте **Управление**.

## Сборка

Клонируйте репозиторий и выберите свою платформу. Исходники SDL2 уже входят в проект.

```sh
git clone https://github.com/Lesaght/open-sonic.git
cd open-sonic
```

<details>
<summary><strong>macOS</strong> · Apple Silicon</summary>

Установите инструменты командной строки Xcode и Homebrew. Команды сборки выполняйте из корня проекта.

```sh
brew install cmake pkg-config mpg123
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_POLICY_VERSION_MINIMUM=3.5
cmake --build build --config Release --parallel
./bin/SoniCPort
```

</details>

<details>
<summary><strong>Linux</strong> · x86-64</summary>

Нужны компилятор C99, CMake, Ninja, pkg-config, заголовки mpg123 и зависимости SDL2. Для Debian и Ubuntu подойдут следующие команды.

```sh
sudo apt install build-essential cmake ninja-build pkg-config libmpg123-dev libsdl2-dev
cmake -S . -B build-linux -G Ninja -DCMAKE_BUILD_TYPE=Release -DSDL_PIPEWIRE=OFF -DCMAKE_POLICY_VERSION_MINIMUM=3.5
cmake --build build-linux --parallel
./bin/SoniCPort
```

</details>

<details>
<summary><strong>Windows</strong> · кросс-компиляция из Linux</summary>

Установите MinGW-w64 для x86-64, CMake и Ninja. [Скрипт сборки](scripts/build-windows-mingw.sh) использует исходники mpg123 из `android/app/jni/mpg123/`.

```sh
./scripts/build-windows-mingw.sh
```

Готовый файл — `build-win-mingw/bin/SoniCPort.exe`. При переносе на Windows скопируйте вместе с ним папку `audio_source/`.

</details>

<details>
<summary><strong>Android</strong> · APK</summary>

Потребуются JDK 11, Android SDK Platform 31, NDK 23.1.7779620, CMake и Ninja. Укажите путь к SDK в `android/local.properties` через `sdk.dir` или задайте переменную `ANDROID_SDK_ROOT`.

```sh
cd android
./gradlew assembleDebug
```

APK появится в `android/app/build/outputs/apk/debug/`. Подробности есть в [инструкции для Android](android/README.md).

</details>

<details>
<summary><strong>iOS</strong> · arm64, iOS 17+</summary>

На Mac с Xcode, iOS SDK и CMake запустите [скрипт сборки](ios/build.sh).

```sh
DEVELOPER_DIR="$(xcode-select -p)" ./ios/build.sh Release
```

Результат — `ios/build/Release-iphoneos/SoniCPort.app`. Для установки на устройство нужна подпись.

</details>

<details>
<summary><strong>Параметры CMake и отладка</strong></summary>

По умолчанию собирается REV01. Для ранней ревизии REV00 задайте `-DREV01=OFF` при конфигурации.

```sh
cmake -S . -B build-rev00 -DREV01=OFF -DCMAKE_BUILD_TYPE=Release -DCMAKE_POLICY_VERSION_MINIMUM=3.5
cmake --build build-rev00 --parallel
```

| Параметр | По умолчанию | Назначение |
| :--- | :---: | :--- |
| `REV01` | `ON` | Поздняя ревизия игры |
| `JAPANESE` | `OFF` | Японская версия |
| `FIX_BUGS` | `OFF` | Технические исправления |
| `SPLASH` | `OFF` | Заставка SSRG |
| `TOUCH_UI_TEST` | `OFF` | Проверка сенсорного интерфейса на компьютере |
| `SANITIZE` | `OFF` | AddressSanitizer |
| `LTO` | `OFF` | Оптимизация на этапе компоновки |
| `MSVC_LINK_STATIC_RUNTIME` | `OFF` | Статическая компоновка среды выполнения MSVC |

Вместе с игрой собирается **DeveloperConsole**. Откройте игру, затем запустите `./bin/DeveloperConsole` во втором терминале. Команда `status` покажет текущую зону и координаты, `level GHZ 1` загрузит первый акт Green Hill, а `help` выведет список команд.

</details>

<details>
<summary><strong>Где искать код и ресурсы</strong></summary>

| Раздел | Файлы |
| :--- | :--- |
| Игровой цикл и уровни | [Game.c](src/Game.c) · [Level.c](src/Level.c) · [StageList.c](src/StageList.c) |
| Персонаж и объекты | [Sonic.c](src/Object/Sonic.c) · [Object](src/Object/) |
| Меню, графика, звук и ввод | [Backend/SDL2](src/Backend/SDL2/) |
| Сохранения | [SaveGame.c](src/SaveGame.c) |
| Графика, карты и аудио | [res](res/) · [levels](levels/) · [audio_source](audio_source/) |
| Сборка и проверка ресурсов | [CMakeLists.txt](CMakeLists.txt) · [scripts](scripts/) · [tools](tools/) |

</details>

## Если что-то пошло не так

- **Нет музыки или звуков.** Проверьте, что папка `audio_source/` лежит рядом с исполняемым файлом или на уровень выше. В ней должны остаться MP3-файлы и папка `sfx/` с WAV-эффектами.
- **CMake не находит mpg123.** Проверьте установку командой `pkg-config --modversion libmpg123`. В Linux для сборки нужен пакет с заголовками библиотеки.
- **Игра не запускается.** Сверьте архитектуру устройства с таблицей загрузок. Если проблема осталась, проверьте [список ошибок](https://github.com/Lesaght/open-sonic/issues) и укажите в отчёте версию игры, платформу и шаги для повторения ошибки.

Предложения по коду приветствуются в [Pull Requests](https://github.com/Lesaght/open-sonic/pulls). Опишите, что изменилось и как вы это проверили.

---

Код проекта распространяется по [лицензии MIT](https://github.com/Lesaght/open-sonic/blob/main/LICENSE). Open-Sonic — неофициальный фанатский проект. Права на Sonic the Hedgehog, персонажей, музыку и игровые материалы принадлежат их правообладателям. SDL2 и mpg123 распространяются на условиях собственных лицензий.
