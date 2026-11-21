#pragma once
#include <string>
class Customization {
public:
    virtual ~Customization() = default;
    virtual std::string description() const = 0;
    virtual double addedCost() const noexcept = 0;
};
class GiftWrap final : public Customization {
public:
    std::string description() const override;
    double addedCost() const noexcept override;
};
class Engraving final : public Customization {
public:
    explicit Engraving(std::string text);
    std::string description() const override;
    double addedCost() const noexcept override;
private:
    std::string text_;
};

