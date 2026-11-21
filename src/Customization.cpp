#include "Customization.h"
#include <stdexcept>
std::string GiftWrap::description() const { return "Gift wrap"; }
double GiftWrap::addedCost() const noexcept { return 2.00; }
Engraving::Engraving(std::string text) : text_(std::move(text)) {
    if (text_.empty() || text_.size() > 30) throw std::invalid_argument("Engraving must contain 1 to 30 characters.");
}
std::string Engraving::description() const { return "Engraving: " + text_; }
double Engraving::addedCost() const noexcept { return 5.00; }

