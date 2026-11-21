#pragma once
#include "Customization.h"
#include <memory>
#include <string>
class CartItem {
public:
    static constexpr int MaxQuantity = 1'000'000;
    CartItem(std::string productId, std::string name, double unitPrice, int quantity);
    const std::string& productId() const noexcept;
    const std::string& name() const noexcept;
    double unitPrice() const noexcept;
    double baseUnitPrice() const noexcept;
    int quantity() const noexcept;
    double lineTotal() const noexcept;
    const std::string& customizationDescription() const noexcept;
    const Customization* customization() const noexcept;
    void setQuantity(int quantity);
    void setCustomization(std::unique_ptr<Customization> customization);
private:
    std::string productId_, name_;
    double unitPrice_;
    int quantity_;
    std::unique_ptr<Customization> customization_;
    std::string customizationDescription_;
};


