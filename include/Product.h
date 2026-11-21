#pragma once
#include <string>

class Product {
public:
    Product(std::string id, std::string name, double price);
    virtual ~Product() = default;
    const std::string& id() const noexcept;
    const std::string& name() const noexcept;
    double price() const noexcept;
    virtual std::string category() const = 0;
    virtual double unitPrice() const noexcept;
private:
    std::string id_, name_;
    double price_;
};

class StandardProduct final : public Product {
public:
    using Product::Product;
    std::string category() const override;
};

class PremiumProduct final : public Product {
public:
    PremiumProduct(std::string id, std::string name, double price, double premiumRate = 0.10);
    std::string category() const override;
    double unitPrice() const noexcept override;
private:
    double premiumRate_;
};

