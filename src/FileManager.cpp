#include "FileManager.h"

#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <unordered_set>

void FileManager::save(const ShoppingCart& cart, const std::string& path) {
    std::ofstream file(path, std::ios::trunc);
    if (!file) {
        throw std::runtime_error("Could not open cart file for writing.");
    }

    file << "CARTv1\n" << std::setprecision(17);
    for (const auto& item : cart.items()) {
        file << std::quoted(item.productId()) << ' '
             << std::quoted(item.name()) << ' '
             << item.baseUnitPrice() << ' '
             << item.quantity() << ' '
             << std::quoted(item.customizationDescription()) << '\n';
    }
    file.flush();
    if (!file) {
        throw std::runtime_error("Failed while writing cart file.");
    }
}

void FileManager::load(ShoppingCart& cart, const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Could not open cart file for reading.");
    }

    std::string header;
    if (!std::getline(file, header) || header != "CARTv1") {
        throw std::runtime_error("Unsupported or invalid cart file.");
    }

    std::vector<CartItem> parsed;
    std::unordered_set<std::string> productIds;
    std::string line;
    std::size_t lineNumber = 1;
    while (std::getline(file, line)) {
        ++lineNumber;
        std::istringstream record(line);
        std::string id, name, customization;
        double price = 0.0;
        int quantity = 0;
        if (!(record >> std::quoted(id) >> std::quoted(name) >> price
                     >> quantity >> std::quoted(customization))) {
            throw std::runtime_error("Malformed cart file at line " +
                                     std::to_string(lineNumber) + ".");
        }

        record >> std::ws;
        if (record.peek() != std::char_traits<char>::eof()) {
            throw std::runtime_error("Unexpected data at line " +
                                     std::to_string(lineNumber) + ".");
        }
        if (!productIds.insert(id).second) {
            throw std::runtime_error("Duplicate product in cart file at line " +
                                     std::to_string(lineNumber) + ".");
        }

        parsed.emplace_back(id, name, price, quantity);
        if (customization == "Gift wrap") {
            parsed.back().setCustomization(std::make_unique<GiftWrap>());
        } else if (customization.rfind("Engraving: ", 0) == 0) {
            parsed.back().setCustomization(
                std::make_unique<Engraving>(customization.substr(11)));
        } else if (!customization.empty()) {
            throw std::runtime_error("Unknown saved customization at line " +
                                     std::to_string(lineNumber) + ".");
        }
    }

    if (file.bad()) {
        throw std::runtime_error("Failed while reading cart file.");
    }

    // Replace only after the complete file has been parsed and validated.
    cart.replaceItems(std::move(parsed));
}


