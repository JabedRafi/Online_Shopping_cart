#pragma once
#include "Product.h"
#include <memory>
#include <vector>
class Catalog {
public:
    Catalog();
    void add(std::unique_ptr<Product> product);
    const Product& find(const std::string& id) const;
    const std::vector<std::unique_ptr<Product>>& products() const noexcept;
private:
    std::vector<std::unique_ptr<Product>> products_;
};

