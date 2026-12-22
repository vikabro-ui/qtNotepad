# Qt Notepad

Кроссплатформенный текстовый редактор с графическим интерфейсом на C++ и Qt (Qt Widgets).

## Возможности

- Создание, открытие и сохранение текстовых файлов (TXT, MD, CPP, H и др.)
- Сохранение файла под новым именем (*Сохранить как...*)
- Операции с буфером обмена: вырезать, копировать, вставить
- Отмена и повтор действий (Undo / Redo)
- Выбор шрифта и размера (QFontDialog)
- Печать документов (Qt PrintSupport)
- Горячие клавиши для основных команд
- Отображение имени текущего файла в заголовке окна

## Требования

- Компилятор с поддержкой C++17 (GCC, Clang или MSVC)
- Qt 5.15+ или Qt 6.x (Core, Gui, Widgets, PrintSupport)
- CMake 3.16+ или qmake

## Сборка и запуск

`bash
git clone [https://github.com/vikabro-ui/qt-notepad.git](https://github.com/vikabro-ui/qt-notepad.git)
cd qt-notepad
mkdir build && cd build
cmake ..
cmake --build .
