# UML

```mermaid
classDiagram
  Product <|-- StandardProduct
  Product <|-- PremiumProduct
  Customization <|-- GiftWrap
  Customization <|-- Engraving
  Catalog o-- Product
  ShoppingCart *-- CartItem
  CartItem o-- Customization
  FileManager ..> ShoppingCart
  CartWindow ..> Catalog
  CartWindow ..> ShoppingCart
  Order o-- PersonalInfo
  Order ..> ShoppingCart
```

