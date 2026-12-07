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

</div>

---

## ✨ Что внутри

- **Классический Sonic 1** — уровни, противники и механики оригинальной игры.
- **Два языка интерфейса** — русский и английский.
- **Три слота сохранения** и автосохранение; совместимость с progress.bin.
- **MP3-музыка и WAV-эффекты** с раздельной регулировкой громкости.
- **Сенсорное управление** на мобильных: крестовик, прыжок, пауза.
- **macOS, Windows, iOS 17+ и Android**.
- **Открытый код на C** со встроенным SDL2 и инструментами сборки.

## 🎚 Режимы сборки

| Режим | Поведение | Ощущения / Кому подойдёт |
| --- | --- | --- |
| **REV01** · по умолчанию | Поздняя ревизия оригинальной игры | Привычный опыт; большинству игроков |
| **REV00** · `-DREV01=OFF` | Ранняя ревизия | Тем, кому нужна первая версия |
| **JAPANESE** · `-DJAPANESE=ON` | Японский вариант ROM | Тем, кто хочет японскую версию |

> Параметры задаются при конфигурации CMake: после изменения пересоздайте каталог сборки.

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

Готовые сборки для всех платформ лежат в [Releases](https://github.com/Lesaght/open-sonic/releases).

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
├── docs/           скриншоты
├── CMakeLists.txt  основная конфигурация сборки
├── project.yml     конфигурация Xcode
└── LICENSE         MIT
```

## 📜 Лицензия

Проект распространяется под лицензией [MIT](LICENSE).
