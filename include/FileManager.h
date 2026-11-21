#pragma once
#include "ShoppingCart.h"
#include <string>
class FileManager {
public:
    static void save(const ShoppingCart& cart, const std::string& path);
    static void load(ShoppingCart& cart, const std::string& path);
};

