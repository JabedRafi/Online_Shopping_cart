#pragma once
#include "PersonalInfo.h"
#include "ShoppingCart.h"
#include <string>
class Order {
public:
    Order(PersonalInfo customer, const ShoppingCart& cart);
    const PersonalInfo& customer() const noexcept;
    double total() const noexcept;
private: PersonalInfo customer_; double total_;
};

