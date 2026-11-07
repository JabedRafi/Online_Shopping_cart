#include "FileManager.h"
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
void FileManager::save(const ShoppingCart& c,const std::string& path){std::ofstream f(path,std::ios::trunc);if(!f)throw std::runtime_error("Could not open cart file for writing.");f<<"CARTv1\n"<<std::setprecision(17);for(const auto&i:c.items()){f<<std::quoted(i.productId())<<' '<<std::quoted(i.name())<<' '<<i.baseUnitPrice()<<' '<<i.quantity()<<' '<<std::quoted(i.customizationDescription())<<'\n';}f.flush();if(!f)throw std::runtime_error("Failed while writing cart file.");}
void FileManager::load(ShoppingCart& c,const std::string& path){std::ifstream f(path);if(!f)throw std::runtime_error("Could not open cart file for reading.");std::string header;if(!std::getline(f,header)||header!="CARTv1")throw std::runtime_error("Unsupported or invalid cart file.");std::vector<CartItem> parsed;std::string id,name,custom;double price;int q;while(f>>std::quoted(id)>>std::quoted(name)>>price>>q>>std::quoted(custom)){parsed.emplace_back(id,name,price,q);if(custom=="Gift wrap")parsed.back().setCustomization(std::make_unique<GiftWrap>());else if(custom.rfind("Engraving: ",0)==0)parsed.back().setCustomization(std::make_unique<Engraving>(custom.substr(11)));else if(!custom.empty())throw std::runtime_error("Unknown saved customization.");}if(!f.eof())throw std::runtime_error("Malformed cart file; current cart was preserved.");c.replaceItems(std::move(parsed));}

