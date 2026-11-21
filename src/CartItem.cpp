#include "CartItem.h"
#include <cmath>
#include <stdexcept>
#include <utility>
CartItem::CartItem(std::string id, std::string name, double price, int q) : productId_(std::move(id)), name_(std::move(name)), unitPrice_(price), quantity_(q) {
    if(productId_.empty() || name_.empty() || !std::isfinite(price) || price < 0 || q <= 0 || q > MaxQuantity) throw std::invalid_argument("Cart item data is invalid or the quantity is outside the allowed range.");
}
const std::string& CartItem::productId() const noexcept{return productId_;}
const std::string& CartItem::name() const noexcept{return name_;}
double CartItem::unitPrice() const noexcept{return unitPrice_ + (customization_ ? customization_->addedCost() : 0);}
double CartItem::baseUnitPrice() const noexcept{return unitPrice_;}
int CartItem::quantity() const noexcept{return quantity_;}
double CartItem::lineTotal() const noexcept{return unitPrice()*quantity_;}
const Customization* CartItem::customization() const noexcept{return customization_.get();}
const std::string& CartItem::customizationDescription() const noexcept{return customizationDescription_;}
void CartItem::setQuantity(int q){if(q<=0 || q>MaxQuantity)throw std::invalid_argument("Quantity must be between 1 and 1,000,000."); quantity_=q;}
void CartItem::setCustomization(std::unique_ptr<Customization> c){const std::string description=c?c->description():std::string{}; customization_=std::move(c); customizationDescription_=description;}


