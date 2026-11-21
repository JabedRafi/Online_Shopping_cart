#include "Catalog.h"
#include "FileManager.h"
#include "ShoppingCart.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <stdexcept>
int main(){
    assert(checkedSum(std::vector<int>{1,2,3})==6);
    assert(checkedSum(std::vector<double>{1.25,2.75})==4.0);
    Catalog catalog; ShoppingCart cart;
    cart.add("P100","Notebook",3.49,2); cart.add("P100","Notebook",3.49,3);
    assert(cart.distinctProducts()==1 && cart.totalUnits()==5);
    cart.customize("P100",std::make_unique<GiftWrap>()); assert(cart.subtotal()>27.44 && cart.subtotal()<27.46);
    try{cart.setQuantity("P100",0);assert(false);}catch(const std::invalid_argument&){}
    try{cart.setQuantity("P100",CartItem::MaxQuantity+1);assert(false);}catch(const std::invalid_argument&){}
    assert(cart.totalUnits()==5);
    const char* path="shopping_cart_test.txt"; FileManager::save(cart,path); ShoppingCart loaded;FileManager::load(loaded,path);std::remove(path);
    assert(loaded.totalUnits()==5 && loaded.subtotal()==cart.subtotal());
    const char* malformedPath="shopping_cart_malformed_test.txt";
    {std::ofstream malformed(malformedPath);malformed<<"CARTv1\n\"P200\" \"Bottle\" 1.0 1 \"\"\n\"P300\"";}
    try{FileManager::load(loaded,malformedPath);assert(false);}catch(const std::runtime_error&){}
    std::remove(malformedPath);
    assert(loaded.totalUnits()==5 && loaded.subtotal()==cart.subtotal());
    assert(catalog.find("P300").category()=="Premium");
    return 0;
}


