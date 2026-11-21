# Product Requirements

The Shopping Cart Management System is a single-window Qt Widgets desktop app for browsing a fixed catalog, building a cart, applying optional item customizations, reviewing totals, and saving/restoring cart contents.

## User tasks

1. Add catalog products in positive quantities; repeated additions increase quantity.
2. Change an existing quantity, remove an item, or apply gift wrap/engraving. Invalid requests leave valid cart data intact. Setting quantity to zero requests confirmation to remove.
3. Review item price, quantity, customization, line total, distinct products, units, and subtotal. An empty cart shows $0.00.

## Constraints

C++17, CMake, Qt Widgets, Windows 10/VS Code/MinGW-w64 intended. Core logic must remain independently testable. Cart files use a versioned text format and loading must be transactional.

