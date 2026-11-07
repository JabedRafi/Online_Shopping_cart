#pragma once
#include "CartItem.h"
#include <string>
#include <vector>
template<class T> T checkedSum(const std::vector<T>& values) { T sum{}; for (const auto& v : values) sum += v; return sum; }
class ShoppingCart {
public:
    void add(const std::string& id, const std::string& name, double unitPrice, int quantity);
    void setQuantity(const std::string& id, int quantity);
    void remove(const std::string& id);
    void customize(const std::string& id, std::unique_ptr<Customization> customization);
    const std::vector<CartItem>& items() const noexcept;
    double subtotal() const noexcept;
    std::size_t distinctProducts() const noexcept;
    int totalUnits() const noexcept;
    void replaceItems(std::vector<CartItem> items);
    void clear() noexcept;
private:
    std::vector<CartItem> items_;
};

