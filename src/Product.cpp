#include "Product.h"
#include <cmath>
#include <stdexcept>
#include <utility>
Product::Product(std::string id, std::string name, double price) : id_(std::move(id)), name_(std::move(name)), price_(price) {
    if (id_.empty() || name_.empty() || !std::isfinite(price_) || price_ < 0) throw std::invalid_argument("Product requires an ID, name, and non-negative finite price.");
}
const std::string& Product::id() const noexcept { return id_; }
const std::string& Product::name() const noexcept { return name_; }
double Product::price() const noexcept { return price_; }
double Product::unitPrice() const noexcept { return price_; }
std::string StandardProduct::category() const { return "Standard"; }
PremiumProduct::PremiumProduct(std::string id, std::string name, double price, double premiumRate) : Product(std::move(id), std::move(name), price), premiumRate_(premiumRate) {
    if (!std::isfinite(premiumRate_) || premiumRate_ < 0 || premiumRate_ > 1) throw std::invalid_argument("Premium rate must be between 0 and 1.");
}
std::string PremiumProduct::category() const { return "Premium"; }
double PremiumProduct::unitPrice() const noexcept { return price() * (1.0 + premiumRate_); }

