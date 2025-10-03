#include "clothing.h"
#include "util.h"
#include <iomanip> 
#include <sstream> 

Clothing::Clothing (const std::string& name, double price, int qty, const std::string& size, const std::string& brand)
    : Product ("clothing", name, price, qty), size_(size), brand_(brand)
{ 

}

std::set<std::string> Clothing::keywords() const {
  std::set<std::string> output; 
  //add words from product name 
  std::set<std::string> nameOutput = parseStringToWords(convToLower(getName()));
  output.insert(nameOutput.begin(), nameOutput.end()); 
  //add words from brand 
  std::set<std::string> brandOutput = parseStringToWords(convToLower(brand_));
  output.insert(brandOutput.begin(), brandOutput.end());
  return output; 
}

std::string Clothing::displayString() const{
  std::stringstream ss; 
  ss << getName() << "\n"; //name and newline 
  ss << "Size: " << size_ << " Brand: " << brand_ << "\n"; //size, brand, and newline 
  ss << std::fixed << std::setprecision(2) << getPrice() << " " << getQty() << " left."; //price with 2 decimals, quantity, and "left"
  return ss.str(); //return full string 
}

void Clothing::dump(std::ostream& os) const{ 
  os << "clothing\n" << getName() << "\n" << price_ << "\n" << qty_ << "\n" << size_ << "\n" << brand_ << "\n"; 
}