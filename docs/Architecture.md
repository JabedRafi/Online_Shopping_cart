# Architecture

`Product` is an abstract catalog entry. `StandardProduct` reports its base price; `PremiumProduct` applies a configurable price premium. `Catalog` owns entries using `unique_ptr`.

`ShoppingCart` composes `CartItem` values. Each item owns an optional polymorphic `Customization`; the provided `GiftWrap` and `Engraving` variants supply descriptions and per-unit costs. Validation occurs before changing state. `FileManager` parses a complete temporary item list and swaps it into the cart only after successful parsing.

`CartWindow` is a Qt adapter: it gathers inputs, invokes domain operations, and renders results. It does not own cart persistence rules. `Order` snapshots customer data and cart total.

## Persistence format

Header `CARTv1`, then quoted product ID, quoted name, unit price, quantity, quoted customization description. Unknown versions, malformed records, invalid values, or I/O failures report exceptions. Loading rejects the whole file instead of partially replacing the cart.

