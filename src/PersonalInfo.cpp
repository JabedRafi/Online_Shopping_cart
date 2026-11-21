#include "PersonalInfo.h"
#include <stdexcept>
#include <utility>
PersonalInfo::PersonalInfo(std::string n,std::string e):name_(std::move(n)),email_(std::move(e)){if(name_.empty()||email_.find('@')==std::string::npos)throw std::invalid_argument("Name and a valid email address are required.");}
const std::string& PersonalInfo::name()const noexcept{return name_;} const std::string& PersonalInfo::email()const noexcept{return email_;}

