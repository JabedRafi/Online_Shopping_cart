#pragma once
#include <string>
class PersonalInfo {
public:
    PersonalInfo(std::string name, std::string email);
    const std::string& name() const noexcept;
    const std::string& email() const noexcept;
private: std::string name_, email_;
};

