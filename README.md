# Shopping Cart Management System

A beginner-friendly C++17 desktop shopping cart built with Qt Widgets. The interface uses a Qt Designer form, while the cart rules and file persistence live in a separate C++ library.

## What the app can do

- Browse a small product catalog and add products to the cart.
- Change the selected product's quantity or apply gift wrap and engraving.
- Review unit prices, customizations, line totals, product count, unit count, and subtotal.
- Save a cart to a text file and load it again later.

## What you need

- CMake 3.16 or newer.
- C++17 compiler.
- Qt 5 or Qt 6 with the **Widgets** component.
- On Windows, use a compiler kit that matches the Qt kit. For example, a Qt MinGW kit must be paired with its matching MinGW compiler.

## Build on Windows

Open PowerShell in this project folder. Replace the sample Qt path with the Qt kit installed on your computer:

```powershell
cmake -S . -B build -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/mingw_64"
cmake --build build --config Release
```

Run `shopping_cart.exe` from the generated build folder. Its exact location depends on the CMake generator and Qt kit.

To use Visual Studio's compiler, install a Qt kit built for MSVC and use the matching Qt path. Do not mix an MSVC compiler with a MinGW Qt kit.

## First Qt project? Start here

Read [docs/Qt-Beginner-Guide.md](docs/Qt-Beginner-Guide.md) for a quick tour of Qt Designer, signals and slots, the C++ window class, and the core shopping cart code.

## Project layout

- `gui/CartWindow.ui`: the visual layout, editable in Qt Designer.
- `gui/CartWindow.h` and `gui/CartWindow.cpp`: button actions and updates to the visible cart.
- `include/` and `src/`: products, cart rules, customizations, and file saving/loading.
- `tests/`: checks for the GUI-independent shopping cart core.
- `docs/`: product requirements, architecture, UML, and the Qt beginner guide.
- `data/cart.txt`: a sample cart file.

