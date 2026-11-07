#include "Catalog.h"
#include <stdexcept>
Catalog::Catalog() {
    add(std::make_unique<StandardProduct>("P100", "Notebook", 3.49));
    add(std::make_unique<StandardProduct>("P200", "Water Bottle", 12.95));
    add(std::make_unique<PremiumProduct>("P300", "Wireless Headphones", 49.99));
    add(std::make_unique<PremiumProduct>("P400", "Desk Lamp", 24.50, 0.05));
}
void Catalog::add(std::unique_ptr<Product> p) {
    if (!p) throw std::invalid_argument("Cannot add an empty product.");
    for (const auto& existing : products_) if (existing->id() == p->id()) throw std::invalid_argument("Duplicate product ID.");
    products_.push_back(std::move(p));
}
const Product& Catalog::find(const std::string& id) const {
    for (const auto& p : products_) if (p->id() == id) return *p;
    throw std::out_of_range("Product was not found in the catalog.");
}
const std::vector<std::unique_ptr<Product>>& Catalog::products() const noexcept { return products_; }

