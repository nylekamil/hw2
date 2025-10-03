#include "movie.h"
#include "util.h"
#include <iomanip> 
#include <sstream>
 

Movie::Movie (const std::string& name, double price, int qty, const std::string& genre, const std::string& rating)
    : Product ("movie", name, price, qty), genre_(genre), rating_(rating)
{ 

}

std::set<std::string> Movie::keywords() const {
  std::set<std::string> output; 
  //add words from movie name 
  std::set<std::string> nameOutput = parseStringToWords(convToLower(getName()));
  output.insert(nameOutput.begin(), nameOutput.end()); 
  //add genre  
  output.insert(convToLower(genre_));
  //add rating 
  output.insert(convToLower(rating_)); 
  return output; 
}

std::string Movie::displayString() const{
  std::stringstream ss; 
  ss << getName() << "\n"; //name and newline 
  ss << "Genre: " << genre_ << " Rating: " << rating_ << "\n"; //genre, rating, and newline 
  ss << std::fixed << std::setprecision(2) << getPrice() << " " << getQty() << " left."; //price with 2 decimals, quantity, and "left"
  return ss.str(); //return full string 
}

void Movie::dump(std::ostream& os) const{ 
  os << "movie\n" << getName() << "\n" << price_ << "\n" << qty_ << "\n" << genre_ << "\n" << rating_ << "\n";
}