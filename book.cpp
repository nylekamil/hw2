#include "book.h"
#include "util.h"
#include <iomanip> 
#include <sstream> 


Book::Book (const std::string& name, double price, int qty, const std::string& isbn, const std::string& author)
    : Product ("book", name, price, qty), isbn_(isbn), author_(author)
{ }



std::set<std::string> Book::keywords() const {
  std::set<std::string> output; 

  //add words from book name 
  std::set<std::string> nameOutput = parseStringToWords(convToLower(getName()));
  output.insert(nameOutput.begin(), nameOutput.end()); 
  //add words from author 
  std::set<std::string> authorOutput = parseStringToWords(convToLower(author_));
  output.insert(authorOutput.begin(), authorOutput.end());
  //add ISBN
  output.insert(convToLower(isbn_)); 

  return output; 
}

std::string Book::displayString() const{
  std::stringstream ss; 
  ss << getName() << "\n"; //name and newline 
  ss << "Author: " << author_ << " ISBN: " << isbn_ << "\n"; //author, isbn, and newline 
  ss << std::fixed << std::setprecision(2) << getPrice() << " " << getQty() << " left."; //price with 2 decimals, quantity, and "left"
  return ss.str(); //return full string
}

void Book::dump(std::ostream& os) const{ 
  os << category_ << "\n" << getName() << "\n" << price_ << "\n" << qty_ << "\n" << isbn_ << "\n" << author_ << "\n"; 
}