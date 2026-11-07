# Shopping Cart Management System

COP 3003 C++17 desktop shopping cart using Qt Widgets. Cart rules and file persistence live in a GUI independent library; the Qt window is enabled automatically when Qt 5 or 6 Widgets is available.

## Requirements

- CMake 3.16 or newer.
- A C++17 compiler supported by the selected Qt version (for Qt 6, use a current MinGW-w64 toolchain matching the Qt kit).
- Qt Widgets 5 or 6 for the desktop GUI. Without Qt, CMake still builds the core and tests.

The environment originally inspected for this project has MinGW.org GCC 6.3 and no CMake or Qt tools on `PATH`, so the full build has not been verified there. Install a Qt-supported MinGW-w64 kit and CMake before building the GUI.

## Build

```powershell
cmake -S . -B build -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/mingw_64"
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

For a Qt 5 kit, point `CMAKE_PREFIX_PATH` at that kit's root. Open `build/shopping_cart.exe` (location can vary by generator). Save and Load let you select a cart file; the default sample path is `data/cart.txt` from the working directory.

## Project layout

- `include/`, `src/`: domain model, cart operations, and persistence.
- `gui/`: Qt main window and designer form.
- `tests/`: small assertion-based core test executable.
- `docs/`: requirements, design, UML, and verification notes.
- `data/`: sample cart data.

