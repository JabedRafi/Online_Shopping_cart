#include "Order.h"
#include <stdexcept>
Order::Order(PersonalInfo p,const ShoppingCart& c):customer_(std::move(p)),total_(c.subtotal()){if(c.items().empty())throw std::invalid_argument("Cannot create an order from an empty cart.");}
const PersonalInfo& Order::customer()const noexcept{return customer_;} double Order::total()const noexcept{return total_;}

