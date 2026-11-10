# Qt Beginner Guide

This project uses **Qt Widgets**, Qt's toolkit for desktop windows, buttons, tables, and forms. You do not need to know all of Qt to follow this application. Start by tracing one button click from the form to the cart model.

## The three pieces

1. **`gui/CartWindow.ui`** is the window layout. Open it in Qt Creator's Designer to move controls, change labels, and adjust their properties. This file is XML generated and understood by Qt Designer; you usually edit it visually.
2. **`gui/CartWindow.h` and `gui/CartWindow.cpp`** define the window and its behavior. The header lists the window's actions. The source file connects buttons to those actions and refreshes the table.
3. **`include/` and `src/`** contain the cart's rules. `ShoppingCart` adds and removes items and calculates totals. Keeping these rules separate from the window makes the core easier to reason about and test.

## Follow the Add button

The `addButton` control is named in `CartWindow.ui`. In `CartWindow.cpp`, the constructor connects its click event to `addSelected()`:

```cpp
connect(ui_->addButton, &QPushButton::clicked, this, &CartWindow::addSelected);
```

This is Qt's **signals and slots** pattern. A signal announces something happened (the button was clicked); a slot is the function that responds. `addSelected()` reads the chosen product and quantity, asks `ShoppingCart` to add it, and calls `updateSummary()` so the table and subtotal show the latest data.

## Edit the form in Designer

Open `gui/CartWindow.ui` with Qt Creator. The **Object Inspector** lists controls by their object names, such as `productCombo`, `quantitySpin`, and `cartTable`. The **Property Editor** changes the selected control's text, size, and other settings.

Keep an existing control's object name when changing its appearance. The C++ code finds controls by those names (for example, `ui_->addButton`). If you rename or delete one, update the C++ references too. Save the `.ui` file and rebuild so Qt regenerates the form code.

## Where to look next

- To change the product list, edit the starter products in `src/Catalog.cpp`.
- To change the layout or labels, use `gui/CartWindow.ui` in Designer.
- To change what a button does, follow its `connect(...)` line to the matching slot in `gui/CartWindow.cpp`.
- To change a cart rule or total, inspect `src/ShoppingCart.cpp` and `src/CartItem.cpp`.
- To adjust the colors and spacing, edit the form's stylesheet property in Designer.

## Build reminder

Qt, CMake, and the C++ compiler must use compatible kits. The `README.md` has the Windows CMake commands. If CMake cannot find Qt, point `CMAKE_PREFIX_PATH` at the installed Qt kit directory. If a compiler or linker error mentions incompatible object files or libraries, check that the compiler matches the Qt kit.

