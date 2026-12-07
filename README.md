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
</table>

[Скачать](https://github.com/Lesaght/open-sonic/releases) · [Issues](https://github.com/Lesaght/open-sonic/issues)

</div>

---

## ✨ Что внутри

- **Классический Sonic 1** — уровни, противники, объекты и механики оригинальной игры.
- **Два языка интерфейса** — русский и английский.
- **Три слота сохранения** и автосохранение; совместимость с progress.bin.
- **MP3-музыка и WAV-эффекты** с раздельной регулировкой громкости.
- **Сенсорное управление** на мобильных: крестовик, прыжок и пауза.
- **Четыре платформы** — macOS, Windows x86-64, iOS 17+ и Android.
- **Открытый код на C** со встроенным SDL2 и инструментами сборки.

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

## 🚀 Запуск

Нужны macOS, CMake, компилятор C99, SDL2 и mpg123. Для iOS-сборки минимальная версия — iOS 17.0.

```bash
git clone https://github.com/Lesaght/open-sonic.git
cd open-sonic
brew install cmake pkg-config mpg123
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_POLICY_VERSION_MINIMUM=3.5
cmake --build build --config Release --parallel
./bin/SoniCPort
```

Исполняемый файл создаётся в `bin/`. Каталог `audio_source/` должен лежать рядом с ним или на уровень выше.

### Готовые сборки

Скачайте архив для своей платформы на странице [Releases](https://github.com/Lesaght/open-sonic/releases).

| Платформа | Архив |
| --- | --- |
| macOS | `SoniCPort-macOS-lite.zip` |
| Windows x64 | `SoniCPort-Windows-lite.zip` |
| iOS | `SoniCPort-iOS-lite.zip` |
| Android | `SoniCPort-Android-lite.zip` |

Распакуйте архив, запустите приложение и не удаляйте `audio_source/` рядом с ним. Имена вложений могут меняться от релиза к релизу.

### Другие платформы

**Windows**, MinGW-w64:

```powershell
cmake -S . -B build-win -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build-win --config Release --parallel
```

**Android**, JDK 11+, NDK 23.1.7779620, SDK Platform 31:

```bash
cd android
./gradlew assembleDebug
```

**iOS**, Xcode, iOS SDK и mpg123:

```bash
./ios/build.sh Release
```

Подробности по мобильным сборкам — в [android/README.md](android/README.md).

## 🕹️ Управление

### В меню

| Действие | Клавиши |
| --- | --- |
| Перемещение по пунктам | <kbd>↑</kbd> <kbd>↓</kbd> |
| Подтвердить | <kbd>Enter</kbd> |
| Назад | <kbd>Esc</kbd> |
| Выбор мышью | курсор |

### В матче

| Действие | Клавиши |
| --- | --- |
| Движение | <kbd>←</kbd> <kbd>↑</kbd> <kbd>→</kbd> <kbd>↓</kbd> |
| Прыжок | <kbd>Space</kbd> |
| Пауза | <kbd>Enter</kbd> |
| Назад / отмена | <kbd>Esc</kbd> |

### На сенсорном экране

- **Крестовик слева** — движение.
- **Кнопка справа** — прыжок.
- **Кнопка в правом верхнем углу** — пауза.

Крестовик и прыжок рассчитаны на одновременное нажатие.

## 📁 Структура

```text
open-sonic/
├── src/            игровой код на C
│   ├── Object/     Соник, противники, боссы
│   └── Backend/    платформенный слой и SDL2
├── res/            игровые ресурсы
├── levels/         данные уровней
├── audio_source/   MP3-музыка и WAV-эффекты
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
- Не удаляйте и не переименовывайте `audio_source/` и её содержимое.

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

Проверьте, что `audio_source/` лежит рядом с исполняемым файлом или на уровень выше. Не меняйте имя папки и имена файлов внутри.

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

Убедитесь, что сборка соответствует платформе и архитектуре, а ресурсы лежат рядом с приложением. Для настольной версии проверьте рабочий каталог и доступность `audio_source/`.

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

## 📜 Лицензия

Проект распространяется под лицензией [MIT](LICENSE).
