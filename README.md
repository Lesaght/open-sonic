<div align="center">

# 🌀 openSonic

**Sonic the Hedgehog · классический Sonic 1 на современных платформах**

<table>
  <tr>
    <td><img src="docs/menu.png" width="392" alt="Главное меню"></td>
    <td><img src="docs/gameplay.png" width="392" alt="Геймплей"></td>
  </tr>
  <tr>
    <td align="center"><sub>Меню</sub></td>
    <td align="center"><sub>Геймплей</sub></td>
  </tr>
  <tr>
    <td><img src="docs/green-hill-16x9.png" width="392" alt="Green Hill в формате 16:9"></td>
    <td></td>
  </tr>
  <tr>
    <td align="center"><sub>Green Hill · Акт 1, 16:9</sub></td>
    <td></td>
  </tr>
</table>

[Скачать](#скачать-игру) · [Issues](https://github.com/Lesaght/open-sonic/issues)

</div>

---

## ✨ Что внутри

- **Классический Sonic 1** — уровни, противники, объекты и механики оригинальной игры.
- **Два языка интерфейса** — русский и английский.
- **Три слота сохранения** и автосохранение; совместимость с `progress.bin`.
- **MP3-музыка и WAV-эффекты** с раздельной регулировкой громкости.
- **Сенсорное управление** на мобильных: крестовик, прыжок и пауза.
- **Четыре платформы** — macOS, Windows x86-64, iOS 17+ и Android.
- **Открытый код на C** со встроенным SDL2 и инструментами сборки.

## 🆕 Что нового в версии 1.2.0

- **Широкий экран 16:9.** Игровая область расширена с 320×224 до 400×224 пикселей — по горизонтали видно на 25% больше уровня.
- **Начальное окно 800×450.** На компьютере игра открывается в окне 800×450 (16:9).
- **Игра без чёрных полос.** Изображение заполняет окно целиком; на экранах с другими пропорциями картинка может растягиваться.
- **Расширенный обзор уровней.** Больше игрового поля viewpoint на одном экране.
- **Исправлено отображение воды, бонусных уровней и экранов результатов.** Теперь они корректно отображаются на широком экране.
- **Нет экранного джойстика на ПК.** Виртуальный джойстик, кнопки прыжка и паузы убраны из Windows, macOS и Linux. В настройках скрыты размер, прозрачность и тип экранных кнопок.
- **Управление клавиатурой и физическим геймпадом** на компьютерах; мышь работает в меню.
- **Сенсорное управление на Android и iOS** сохранено — крестовик или виртуальный стик, настраиваемый размер, прозрачность и расположение кнопок.
- **Встроенная музыка и звуковые эффекты.** 19 музыкальных треков и 50 звуковых эффектов встроены в исполняемый файл.
- **Автономные исполняемые файлы.** На компьютере достаточно одного файла — не нужно распаковывать архивы и качать отдельные ресурсы.
- Все остальные функции и исправления версии v1.2.0.

## 🎚 Режимы сборки

| Режим | Поведение | Ощущения / Кому подойдёт |
| --- | --- | --- |
| **REV01** · по умолчанию | Поздняя ревизия оригинальной игры | Привычный опыт; большинству игроков |
| **REV00** · `-DREV01=OFF` | Ранняя ревизия | Тем, кому нужна первая версия |
| **JAPANESE** · `-DJAPANESE=ON` | Японский вариант ROM | Тем, кто хочет японскую версию |

> Параметры задаются при конфигурации CMake: после изменения выполните конфигурацию заново или пересоздайте каталог сборки.

Остальные параметры CMake:

| Параметр | По умолчанию | Назначение |
| --- | ---: | --- |
| `BACKEND` | SDL2 | Выбор backend |
| `FIX_BUGS` | OFF | Технические исправления кода |
| `SPLASH` | OFF | Экран SSRG splash |
| `SANITIZE` | OFF | AddressSanitizer |
| `LTO` | OFF | Link-time optimization |
| `MSVC_LINK_STATIC_RUNTIME` | OFF | Статическая MSVC runtime |

## 📥 Скачать и запустить

Релиз **v1.2.0** (Latest) — https://github.com/Lesaght/open-sonic/releases/tag/v1.2.0

На компьютере достаточно **одного исполняемого файла**. Музыка и звуки уже встроены, отдельные ресурсы качать не нужно. Экранных кнопок на ПК нет — играйте с клавиатуры или геймпада.

| Платформа | Файл | Как запустить |
| :--- | :--- | :--- |
| **Windows x64** | [SoniCPort-Windows-x86_64.exe](https://github.com/Lesaght/open-sonic/releases/download/v1.2.0/SoniCPort-Windows-x86_64.exe) | Запустите `.exe`. |
| **macOS · Apple Silicon** | [SoniCPort-macOS-arm64](https://github.com/Lesaght/open-sonic/releases/download/v1.2.0/SoniCPort-macOS-arm64) | `chmod +x SoniCPort-macOS-arm64 && ./SoniCPort-macOS-arm64` |
| **Linux x64** | [SoniCPort-Linux-x86_64](https://github.com/Lesaght/open-sonic/releases/download/v1.2.0/SoniCPort-Linux-x86_64) | Для glibc 2.34 и новее: `chmod +x SoniCPort-Linux-x86_64 && ./SoniCPort-Linux-x86_64` |
| **Android** | [SoniCPort-Android.apk](https://github.com/Lesaght/open-sonic/releases/download/v1.2.0/SoniCPort-Android.apk) | Откройте APK на устройстве. Тестовая сборка подписана отладочным ключом. |
| **iOS 17+ · arm64** | [SoniCPort-iOS-arm64.ipa](https://github.com/Lesaght/open-sonic/releases/download/v1.2.0/SoniCPort-iOS-arm64.ipa) | Переподпишите приложение своим сертификатом Apple и профилем подготовки. |

[Контрольные суммы SHA-256](https://github.com/Lesaght/open-sonic/releases/download/v1.2.0/SHA256SUMS.txt)

## 🔨 Сборка из исходников

### Настольные платформы (macOS, Windows, Linux)

Нужны CMake, компилятор C99, SDL2 и mpg123. Для iOS — Xcode и iOS 17.0+.

```bash
git clone https://github.com/Lesaght/open-sonic.git
cd open-sonic
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_POLICY_VERSION_MINIMUM=3.5
cmake --build build --config Release --parallel
./build/SoniCPort   # или ./bin/SoniCPort, в зависимости от набора инструментов
```

**Windows (MinGW-w64):**

```powershell
cmake -S . -B build-win -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build-win --config Release --parallel
```

**Android** (JDK 11+, NDK 23.1.7779620, SDK Platform 31):

```bash
cd android
./gradlew assembleDebug
```

**iOS** (Xcode, iOS SDK, mpg123):

```bash
./ios/build.sh Release
```

Подробности по мобильным сборкам — в [android/README.md](android/README.md).

## 🕹️ Управление

### В меню

| Действие | Клавиши |
| :--- | :--- |
| Перемещение по пунктам | <kbd>↑</kbd> <kbd>↓</kbd> |
| Подтвердить | <kbd>Enter</kbd> |
| Назад | <kbd>Esc</kbd> |
| Выбор мышью | курсор |

### В матче

| Действие | Клавиши |
| :--- | :--- |
| Движение | <kbd>←</kbd> <kbd>↑</kbd> <kbd>→</kbd> <kbd>↓</kbd> |
| Прыжок | <kbd>Space</kbd> |
| Пауза | <kbd>Enter</kbd> |
| Назад / отмена | <kbd>Esc</kbd> |

### На сенсорном экране

- **Крестовик слева** — движение.
- **Кнопка справа** — прыжок.
- **Кнопка в правом верхнем углу** — пауза.

Крестовик и прыжок рассчитаны на одновременное нажатие. На Android и iOS размер, прозрачность и тип кнопок настраиваются.

## 📁 Структура

```text
open-sonic/
├── src/            игровой код на C
│   ├── Object/     Соник, противники, боссы
│   └── Backend/    платформенный слой и SDL2
├── res/            игровые ресурсы
├── levels/         данные уровней
├── audio_source/   MP3-музыка и WAV-эффекты (для сборки из исходников)
├── lib/SDL/        встроенный SDL2
├── android/        Android-проект на Gradle
├── ios/            скрипты сборки для iOS
├── bin2h/          генерация C-заголовков из ресурсов
├── tools/          вспомогательные скрипты
├── _maps/          карты и исходные данные
├── map16/          таблицы тайлов 16×16
├── map256/         таблицы тайлов 256×256
├── collide/        данные коллизий
├── demodata/       демо-последовательности
├── sound/          звуковые данные
├── docs/           скриншоты
├── CMakeLists.txt  основная конфигурация сборки
├── project.yml     конфигурация Xcode
└── LICENSE         MIT
```

Где искать нужный код:

- Игровой цикл и инициализация: `src/Main.c`, `src/Game.c`.
- Соник: `src/Object/Sonic.c`.
- Уровни и отрисовка: `src/Level.c`, `src/LevelDraw.c`, `src/LevelScroll.c`.
- Коллизии: `src/LevelCollision.c`.
- Меню и режимы: `src/GM_*.c`.
- Сохранения: `src/SaveGame.c`.

## 💾 Сохранения и данные

- Три слота сохранения и автосохранение прогресса.
- Поддержка прежнего формата `progress.bin`.
- Музыка хранится в MP3, звуковые эффекты — в WAV.
- Не удаляйте и не переименовывайте `audio_source/` и её содержимое (при сборке из исходников).

Расположение файла сохранения зависит от платформы и способа запуска.

## 🧪 Разработка и отладка

CMake собирает вместе с игрой отдельную цель **DeveloperConsole** — она нужна для разработки и не является самой игрой.

В `tools/` лежат скрипты проверки данных и анализа ресурсов: `audit_layouts.py`, `audit_plc.py`, `sprite_mapping.py`.

Сборка с AddressSanitizer:

```bash
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug -DSANITIZE=ON
cmake --build build-debug --parallel
```

## 🧰 Решение проблем

<details>
<summary><strong>Игра не находит музыку или звуковые эффекты</strong></summary>

При сборке из исходников проверьте, что `audio_source/` лежит рядом с исполняемым файлом или на уровень выше. Не меняйте имя папки и имена файлов внутри. В готовых сборках для ПК звук уже встроен в исполняемый файл.

</details>

<details>
<summary><strong>CMake не находит SDL2 или mpg123</strong></summary>

Установите зависимости для своей платформы и проверьте, что CMake и pkg-config их видят. Нестандартные пути укажите в конфигурации сборки.

</details>

<details>
<summary><strong>Android-сборка падает на mpg123</strong></summary>

Проверьте исходники в `android/app/jni/mpg123` и соответствие библиотек целевым ABI. Подробности — в [android/README.md](android/README.md).

</details>

<details>
<summary><strong>iOS-приложение не устанавливается на устройство</strong></summary>

Ad-hoc подписи недостаточно для распространения. Переподпишите приложение своим Apple Development сертификатом и provisioning profile.

</details>

<details>
<summary><strong>Сборка прошла, но приложение не запускается</strong></summary>

Убедитесь, что сборка соответствует платформе и архитектуре, а ресурсы лежат рядом с приложением. Для настольной версии проверьте рабочий каталог.

</details>

## 🤝 Участие

1. Проверьте, нет ли уже похожего сообщения в [Issues](https://github.com/Lesaght/open-sonic/issues).
2. Для ошибки создайте Issue с платформой, версией сборки и шагами воспроизведения.
3. Изменения делайте в отдельной ветке.
4. Отправьте Pull Request с описанием изменений и выполненных проверок.

Не публикуйте в отчётах личные данные и секреты.

## 🙏 Благодарности и права

Проект использует **SDL2** для кроссплатформенного слоя и **mpg123** для MP3. Спасибо авторам и сопровождающим этих библиотек.

**Sonic the Hedgehog**, персонажи, музыка и связанные материалы принадлежат их правообладателям. SoniCPort — неофициальный проект и не претендует на эти права.

В проекте отсутствуют упоминания Codex и других ИИ, подписи «Generated by AI» и служебные файлы ИИ (`.codex`, `.claude`, `AGENTS.md`).

## 📜 Лицензия

Проект распространяется под лицензией [MIT](LICENSE).
