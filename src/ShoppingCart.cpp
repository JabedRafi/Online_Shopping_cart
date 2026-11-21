#include "ShoppingCart.h"
#include <algorithm>
#include <stdexcept>
void ShoppingCart::add(const std::string& id,const std::string& name,double price,int q){
    if(q<=0 || q>CartItem::MaxQuantity)throw std::invalid_argument("Quantity must be between 1 and 1,000,000.");
    auto it=std::find_if(items_.begin(),items_.end(),[&](const CartItem& i){return i.productId()==id;});
    if(it!=items_.end()){if(it->quantity()>CartItem::MaxQuantity-q)throw std::overflow_error("Quantity limit exceeded."); it->setQuantity(it->quantity()+q);}
    else items_.emplace_back(id,name,price,q);
}
void ShoppingCart::setQuantity(const std::string& id,int q){if(q<=0)throw std::invalid_argument("Quantity must be positive; remove the item to set it to zero."); for(auto& i:items_)if(i.productId()==id){i.setQuantity(q);return;} throw std::out_of_range("Cart item not found.");}
void ShoppingCart::remove(const std::string& id){auto it=std::find_if(items_.begin(),items_.end(),[&](const CartItem&i){return i.productId()==id;});if(it==items_.end())throw std::out_of_range("Cart item not found.");items_.erase(it);}
void ShoppingCart::customize(const std::string& id,std::unique_ptr<Customization> c){for(auto& i:items_)if(i.productId()==id){i.setCustomization(std::move(c));return;}throw std::out_of_range("Cart item not found.");}
const std::vector<CartItem>& ShoppingCart::items()const noexcept{return items_;}
double ShoppingCart::subtotal()const noexcept{double total=0;for(const auto&i:items_)total+=i.lineTotal();return total;}
std::size_t ShoppingCart::distinctProducts()const noexcept{return items_.size();}
int ShoppingCart::totalUnits()const noexcept{int n=0;for(const auto&i:items_)n+=i.quantity();return n;}
void ShoppingCart::replaceItems(std::vector<CartItem> items){items_.swap(items);}
void ShoppingCart::clear()noexcept{items_.clear();}


