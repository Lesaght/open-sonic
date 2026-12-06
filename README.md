<div align="center">

# 🌀 openSonic

### Sonic the Hedgehog · классический Sonic 1 на современных платформах

<p>
  <a href="https://github.com/Lesaght/open-sonic/releases"><img src="https://img.shields.io/github/v/release/Lesaght/open-sonic?style=flat-square&logo=github&label=Latest%20release" alt="Latest release"></a>
  <img src="https://img.shields.io/badge/language-C-555555?style=flat-square&logo=c" alt="C">
  <img src="https://img.shields.io/badge/graphics-SDL2-1f6feb?style=flat-square" alt="SDL2">
  <img src="https://img.shields.io/badge/build-CMake-064F8C?style=flat-square&logo=cmake" alt="CMake">
  <img src="https://img.shields.io/badge/platforms-macOS%20%7C%20Windows%20%7C%20iOS%20%7C%20Android-2ea44f?style=flat-square" alt="Platforms">
</p>

**Беги, прыгай и исследуй знакомые уровни — теперь на компьютере и мобильных устройствах.**

[⬇ Скачать игру](https://github.com/Lesaght/open-sonic/releases) · [✨ Возможности](#-возможности) · [🔧 Сборка](#-сборка-из-исходников) · [🐛 Сообщить об ошибке](https://github.com/Lesaght/open-sonic/issues)

</div>

<table>
<tr>
<td align="center" width="25%"><strong>🌍 Языки</strong><br>Русский / English</td>
<td align="center" width="25%"><strong>💾 Сохранения</strong><br>3 слота + автосохранение</td>
<td align="center" width="25%"><strong>🎵 Звук</strong><br>MP3 + WAV</td>
<td align="center" width="25%"><strong>📱 Платформы</strong><br>Desktop + Mobile</td>
</tr>
</table>

> **В двух словах:** SoniCPort — неофициальный порт Sonic 1 на C и SDL2. Исходный код, игровые ресурсы и инструкции по сборке находятся в этом репозитории.


---

## 📖 Содержание

- [О проекте](#-о-проекте)
- [Возможности](#-возможности)
- [Поддерживаемые платформы](#-поддерживаемые-платформы)
- [Скачать и установить](#-скачать-и-установить)
- [Управление](#-управление)
- [Сборка из исходников](#-сборка-из-исходников)
- [Настройки CMake](#-настройки-сборки-cmake)
- [Структура репозитория](#-структура-репозитория)
- [Сохранения и данные](#-сохранения-и-данные)
- [Разработка и отладка](#-разработка-и-отладка)
- [Решение проблем](#-решение-проблем)
- [Участие в проекте](#-участие-в-проекте)
- [Благодарности и права](#-благодарности-и-права)
- [English](#-english)

---

## 🎮 О проекте

**openSonic** — порт оригинальной игры **Sonic the Hedgehog (Sonic 1)**, написанный на языке **C**. Для работы с графикой, звуком, вводом и окнами используется **SDL2**.

Проект переносит классический игровой процесс на современные платформы: настольные компьютеры и мобильные устройства. В репозитории находятся исходный код игры, игровые ресурсы, данные уровней, встроенная SDL2, а также конфигурации и вспомогательные инструменты для сборки.

## ✨ Возможности

- 🕹️ **Классический игровой процесс Sonic 1** — уровни, противники, объекты и игровые механики оригинальной игры.
- 🌍 **Два языка интерфейса** — русский и английский.
- 💾 **Три слота сохранения** и автоматическое сохранение прогресса.
- 🔁 **Совместимость с прежними сохранениями** формата progress.bin.
- 🎵 **Музыка и звуковые эффекты** — музыкальные файлы MP3 и эффекты WAV.
- 🔊 **Раздельная регулировка громкости** музыки и звуковых эффектов.
- 📱 **Сенсорное управление** — виртуальный крестовик и отдельная кнопка прыжка.
- ⏸️ **Пауза на мобильных устройствах** — отдельная экранная кнопка.
- 🧩 **Несколько вариантов исходной ревизии игры** — выбор REV00/REV01 при сборке CMake.
- 🛠️ **Исходный код и инструменты** — можно изучать реализацию, собирать проект и работать с игровыми данными.

> Набор функций и поведение могут отличаться в зависимости от платформы и конкретной сборки.

## 💻 Поддерживаемые платформы

| Платформа | Архитектура / версия | Формат |
|---|---|---|
| macOS | Зависит от используемого компилятора и SDL2 | Исполняемый файл |
| Windows | x86-64 | .exe |
| iOS | iOS 17+, arm64 | App / архив сборки |
| Android | Минимальная версия API 16 в Gradle-конфигурации | APK |

Готовые сборки публикуются на странице [GitHub Releases](https://github.com/Lesaght/open-sonic/releases).

## 📥 Скачать и установить

### Готовые сборки

Перейдите на страницу **[Releases](https://github.com/Lesaght/open-sonic/releases)** и скачайте архив для своей платформы.

| Платформа | Название архива в релизах |
|---|---|
| 🍎 macOS | SoniCPort-macOS-lite.zip |
| 🪟 Windows x64 | SoniCPort-Windows-lite.zip |
| 📱 iOS | SoniCPort-iOS-lite.zip |
| 🤖 Android | SoniCPort-Android-lite.zip |

Названия файлов приведены для ориентира: фактический состав и имена вложений могут меняться от релиза к релизу.

### Установка на компьютере

1. Скачайте архив для своей операционной системы.
2. Распакуйте его в отдельную папку.
3. Оставьте папку audio_source/ рядом с исполняемым файлом — именно оттуда игра загружает музыку и эффекты.
4. Запустите приложение (в архивах релиза исполняемый файл лежит в корне распакованной папки).

**Запуск из исходного репозитория:**

~~~sh
./bin/SoniCPort
~~~

В Windows запустите bin/SoniCPort.exe. Игра проверяет оба варианта расположения аудио: рядом с исполняемым файлом и на один уровень выше, поэтому старая раскладка с `bin/` тоже работает.

### iOS и Android

iOS-сборка рассчитана на iOS 17 и архитектуру arm64. Сборка без собственного сертификата подписывается ad-hoc. Для установки на устройство потребуется переподписать приложение своим сертификатом — например, через Xcode, AltStore или Sideloadly.

Android APK можно установить на устройство после скачивания из релиза. APK, собранный стандартной debug-конфигурацией, подписывается отладочным ключом и предназначен прежде всего для тестирования.

### Полные версии аудио

Сборки с полным качеством оригинального звука публикуются отдельно в [Telegram](https://t.me/sonic28/107).

---

## 🎹 Управление

### Клавиатура

| Действие | Клавиша |
|---|---|
| Движение | Стрелки ← ↑ → ↓ |
| Прыжок | Пробел |
| Пауза | Enter |
| Назад / отмена | Esc |

В меню можно перемещаться с помощью клавиатуры или мыши. Для подтверждения выбора используется Enter.

### Сенсорное управление

- **Крестовик слева** — перемещение персонажа.
- **Кнопка справа** — прыжок.
- **Кнопка в правом верхнем углу** — пауза.

Крестовик и прыжок рассчитаны на одновременное нажатие.

---

## 🛠️ Сборка из исходников

Для обычной игры без разработки проще скачать готовый архив из [Releases](https://github.com/Lesaght/open-sonic/releases).

### Общие требования

Для настольной сборки понадобятся:

- Git;
- CMake;
- C-компилятор с поддержкой C99;
- SDL2 и необходимые для выбранной платформы библиотеки;
- mpg123 — библиотека декодирования MP3;
- pkg-config — для обнаружения библиотек там, где он используется.

Клонирование репозитория:

~~~sh
git clone https://github.com/Lesaght/open-sonic.git
cd open-sonic
~~~

### macOS

Установите инструменты командной строки Xcode и Homebrew, затем зависимости:

~~~sh
brew install cmake pkg-config mpg123
~~~

Сконфигурируйте и соберите проект:

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_POLICY_VERSION_MINIMUM=3.5
cmake --build build --config Release --parallel
~~~

Запустите игру из корня репозитория:

~~~sh
./bin/SoniCPort
~~~

Исполняемый файл создаётся в bin/. Каталог audio_source/ должен оставаться доступен по ожидаемому относительному пути.

### Windows

Для сборки под Windows используется CMake. В репозитории также присутствует каталог build-win/ с конфигурацией ранее созданной сборки.

Понадобятся Windows 10/11, CMake, MinGW-w64 (x86-64) либо совместимая среда сборки, библиотека mpg123 и SDL2 с зависимостями для выбранного backend.

Пример конфигурации при установленном MinGW-w64 и доступных зависимостях:

~~~powershell
cmake -S . -B build-win -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build-win --config Release --parallel
~~~

Если зависимости установлены не в стандартных каталогах, укажите пути к ним через параметры CMake или переменные окружения используемого toolchain. Результат сборки игры размещается в bin/SoniCPort.exe.

### Android

Android-проект находится в каталоге android/. Он использует Gradle, Android NDK, CMake и SDL2 из каталога lib/SDL.

**Требования:**

- Android Studio или Android SDK;
- JDK 11 или новее;
- Android NDK **23.1.7779620**;
- Android SDK Platform 31;
- CMake и Ninja из Android SDK;
- исходники mpg123 для Android.

Создайте файл android/local.properties и укажите путь к Android SDK:

~~~properties
sdk.dir=/путь/к/Android/Sdk
~~~

Вместо этого можно задать переменную окружения ANDROID_SDK_ROOT.

Сборка APK на macOS/Linux:

~~~sh
cd android
./gradlew assembleDebug
~~~

На Windows:

~~~bat
cd android
gradlew.bat assembleDebug
~~~

APK будет создан внутри android/app/build/outputs/apk/.

**Примечания:**

- Нативная часть игры собирается в библиотеку libmain.so.
- SDL2 берётся из ../lib/SDL.
- Музыкальные файлы и звуковые эффекты автоматически копируются из общего каталога audio_source/ в ресурсы приложения.
- Исходники mpg123 ожидаются в android/app/jni/mpg123. Если их нет, необходимо подготовить исходники или библиотеки mpg123 для целевых Android ABI.
- В конфигурации Gradle указаны ABI: arm64-v8a, armeabi-v7a и x86_64.

Подробности также можно посмотреть в [android/README.md](android/README.md).

### iOS

Для iOS используется скрипт ios/build.sh, который собирает SDL2, mpg123, игровые исходники и формирует приложение.

**Требования:** macOS, Xcode и Xcode Command Line Tools, iOS SDK, Python 3, CMake и исходники mpg123 в android/app/jni/mpg123.

Минимальная версия iOS — **17.0**, целевая архитектура — **arm64**.

Сборка Release:

~~~sh
./ios/build.sh Release
~~~

Сборка Debug:

~~~sh
./ios/build.sh Debug
~~~

Результат по умолчанию:

~~~text
ios/build/Release-iphoneos/SoniCPort.app
~~~

Для сборки под симулятор:

~~~sh
SDK=iphonesimulator ./ios/build.sh Release
~~~

Для подписи сертификатом разработчика укажите Team ID:

~~~sh
TEAM_ID=YOUR_TEAM_ID ./ios/build.sh Release
~~~

Без TEAM_ID скрипт выполняет ad-hoc подпись. Для установки на физическое устройство может потребоваться собственная подпись и соответствующий provisioning profile.

---

## ⚙️ Настройки сборки CMake

В корневом CMakeLists.txt доступны параметры:

| Параметр | По умолчанию | Назначение |
|---|---:|---|
| BACKEND | SDL2 | Выбор backend |
| REV01 | ON | Сборка ревизии REV01 вместо REV00 |
| JAPANESE | OFF | Японский вариант ROM |
| FIX_BUGS | OFF | Технические исправления кода |
| SPLASH | OFF | Экран SSRG splash |
| SANITIZE | OFF | AddressSanitizer |
| LTO | OFF | Link-time optimization |
| MSVC_LINK_STATIC_RUNTIME | OFF | Статическая MSVC runtime-библиотека |

Пример сборки REV00:

~~~sh
cmake -S . -B build-rev00 -DREV01=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build build-rev00 --parallel
~~~

Пример сборки с LTO:

~~~sh
cmake -S . -B build-lto -DLTO=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-lto --parallel
~~~

Параметры задаются на этапе конфигурации CMake. После их изменения повторно выполните конфигурацию или используйте отдельный каталог сборки.

---

## 🗂️ Структура репозитория

| Каталог / файл | Назначение |
|---|---|
| src/ | Основной исходный код игры на C |
| src/Object/ | Игровые объекты, персонажи, противники и боссы |
| src/Backend/ | Платформенный backend |
| src/Backend/SDL2/ | SDL2-реализация ввода, графики и системных функций |
| res/ | Игровые ресурсы и данные, используемые при сборке |
| levels/ | Данные уровней |
| audio_source/ | Музыка и звуковые эффекты |
| lib/SDL/ | Исходный код SDL2 |
| android/ | Android-проект и Gradle-конфигурация |
| ios/ | Скрипты и ресурсы iOS-сборки |
| bin2h/ | Генерация C-заголовков из бинарных ресурсов |
| tools/ | Вспомогательные скрипты |
| _maps/ | Карты и исходные данные |
| map16/, map256/ | Таблицы отображения тайлов |
| collide/ | Данные коллизий |
| demodata/ | Данные демонстрационных последовательностей |
| sound/ | Данные звуковой части |
| build/, build-win/ | Каталоги конфигурации и результатов сборки |
| CMakeLists.txt | Основная конфигурация CMake |
| project.yml | Конфигурация генерации Xcode-проекта |

### Где искать нужный код

- Игровой цикл и инициализация: src/Main.c, src/Game.c.
- Игрок и его поведение: src/Object/Sonic.c.
- Уровни и их отрисовка: src/Level.c, src/LevelDraw.c, src/LevelScroll.c.
- Столкновения: src/LevelCollision.c.
- Главное меню и игровые режимы: файлы src/GM_*.c.
- Сохранения: src/SaveGame.c.
- Платформенный слой: src/Backend/.

## 💾 Сохранения и данные

- В проекте предусмотрены три слота сохранения.
- Прогресс сохраняется автоматически.
- Для совместимости с предыдущими версиями поддерживается формат progress.bin.
- Музыка хранится в MP3, звуковые эффекты — в WAV.
- Для корректной загрузки аудио не удаляйте и не переименовывайте audio_source/ и её содержимое.

Расположение файла сохранения может зависеть от платформы и способа запуска приложения.

## 🧪 Разработка и отладка

В репозитории есть отдельная цель DeveloperConsole, собираемая CMake вместе с игрой. Она предназначена для вспомогательной разработки и не является самой игрой.

В tools/ находятся скрипты для проверки игровых данных и анализа ресурсов:

- audit_layouts.py — проверка данных раскладки;
- audit_plc.py — проверка PLC-данных;
- sprite_mapping.py — вспомогательная работа с mapping спрайтов.

Для сборки с AddressSanitizer:

~~~sh
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug -DSANITIZE=ON
cmake --build build-debug --parallel
~~~

## 🧰 Решение проблем

<details>
<summary><strong>Игра не находит музыку или звуковые эффекты</strong></summary>

Проверьте, что каталог audio_source/ лежит рядом с исполняемым файлом или на один уровень выше (старая раскладка с `bin/`). Имя папки и имена файлов внутри не меняйте.

</details>

<details>
<summary><strong>CMake не находит SDL2 или mpg123</strong></summary>

Установите зависимости для своей платформы и проверьте, что CMake и pkg-config видят их. Если библиотеки установлены нестандартно, укажите пути к заголовкам и библиотекам в конфигурации сборки.

</details>

<details>
<summary><strong>Android-сборка завершается ошибкой при компиляции mpg123</strong></summary>

Проверьте наличие исходников mpg123 в android/app/jni/mpg123 и соответствие библиотек целевым ABI. Подробности описаны в [android/README.md](android/README.md).

</details>

<details>
<summary><strong>iOS-приложение не устанавливается на устройство</strong></summary>

Ad-hoc подпись не заменяет полноценную подпись для распространения на конкретном устройстве. Переподпишите приложение своим Apple Development сертификатом и настройте provisioning profile.

</details>

<details>
<summary><strong>Сборка прошла, но приложение не запускается</strong></summary>

Убедитесь, что используете сборку для своей платформы и архитектуры, а необходимые ресурсы находятся рядом с приложением. Для настольной версии проверьте рабочий каталог и доступность audio_source/.

</details>

## 🤝 Участие в проекте

Будем рады сообщениям об ошибках, предложениям и улучшениям.

1. Проверьте, нет ли уже похожего сообщения в [Issues](https://github.com/Lesaght/open-sonic/issues).
2. Если нашли ошибку — создайте Issue и укажите платформу, версию сборки и шаги для воспроизведения.
3. Для изменений в коде создайте отдельную ветку.
4. Отправьте Pull Request с описанием изменений и проверок, которые вы выполнили.

При отправке отчёта об ошибке по возможности приложите лог сборки или сообщения об ошибке, но не публикуйте личные данные и секреты.

## 🙏 Благодарности и права

Проект использует **SDL2** для кроссплатформенного слоя и **mpg123** для работы с MP3. Благодарность авторам и сопровождающим этих библиотек.

**Sonic the Hedgehog**, персонажи, музыка и связанные с игрой материалы являются интеллектуальной собственностью их соответствующих правообладателей. SoniCPort — неофициальный проект и не заявляет о принадлежности этих прав. Перед распространением сборок и игровых ресурсов учитывайте применимые лицензии и права правообладателей.

---

## 🌐 English

**SoniCPort** is a C port of the original **Sonic the Hedgehog (Sonic 1)** using **SDL2**. The project targets desktop and mobile platforms and includes the game source code, resources, level data, build configurations and helper tools.

### Features

- Classic Sonic 1 gameplay.
- Russian and English interface.
- Three save slots with automatic progress saving.
- Compatibility with legacy progress.bin saves.
- Separate music and sound-effects volume controls.
- MP3 soundtrack and WAV sound effects.
- Touch controls for mobile devices.
- CMake-based desktop builds and dedicated Android/iOS build configurations.

### Platforms

- macOS
- Windows (x86-64)
- iOS 17+ (arm64)
- Android

### Quick start

Download a ready-to-use build from [GitHub Releases](https://github.com/Lesaght/open-sonic/releases).

To build on macOS:

~~~sh
brew install cmake pkg-config mpg123
git clone https://github.com/Lesaght/open-sonic.git
cd open-sonic
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_POLICY_VERSION_MINIMUM=3.5
cmake --build build --config Release --parallel
./bin/SoniCPort
~~~

The game looks for audio_source/ next to the executable or one level above it; keep the folder in one of those places.

- **Downloads:** [GitHub Releases](https://github.com/Lesaght/open-sonic/releases)
- **Full-quality audio builds:** [Telegram](https://t.me/sonic28/107)
- **Issues and bug reports:** [GitHub Issues](https://github.com/Lesaght/open-sonic/issues)

---

<div align="center">

**Made with ❤️ for fans of classic Sonic**

[⬆ Наверх](#-содержание)

</div>
