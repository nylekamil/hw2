#include "mydatastore.h"
#include "util.h"
#include <iostream> 
#include <iomanip> 
#include <map>
#include <vector> 
#include <string> 
#include <set> 


MyDataStore::MyDataStore() {}
MyDataStore::~MyDataStore() {
  for (size_t i = 0; i < products_.size(); ++i) {
    delete products_[i]; 
  }
  for (std::map<std::string, User*>::iterator it = userMap.begin(); it !=userMap.end(); ++it) {
    delete it->second; 
  }
}

void MyDataStore::addProduct(Product* product){
  //to keep product and index keywords
  if (product == nullptr) { //check to see if the product does not exist
    return; 
  }
  products_.push_back(product); //if it does exist, put it to end 
  //index keywords if the product exists
  std::set<std::string> keys = product->keywords(); //gets keywords
  for (std::set<std::string>::iterator it = keys.begin(); it != keys.end(); ++it){ //goes through all keywords returned by product 
    wordsIndex[*it].insert(product); //insert the product in set with the current keyword
  }
}

void MyDataStore::addUser(User* user){
  //to keep user 
  if (user == nullptr) { //check to see if the user does not exist
    return; 
  } 
  users_.push_back(user); 

  std::string username = norm(user->getName());
  userMap[username] = user; //indexes by lowercase username 

  //makes sure cart exists 
  if (carts_.find(username) == carts_.end()) {
    carts_[username] = std::vector<Product*>(); 
  }
}




std::vector<Product*> MyDataStore::search(std::vector<std::string>& words, int type) {
  //search 
  std::vector<Product*> results; //to hold items that match keyword
  if (words.empty()) { //checks to see if there are no results
    return results;
  } 
  std::vector<std::string> searchWords; //holds words searched by user 
  for (size_t i = 0; i < words.size(); i++) {
    searchWords.push_back(convToLower(words[i])); //puts each search word from words to searchWords (and makes lowercase)
  }

  std::vector<std::set<Product*>> groups; //to hold items that are associated with keyword

  for (size_t i = 0; i < searchWords.size(); ++i) {
    //looks up items associated with the wordsIndex 
    std::map<std::string, std::set<Product*>>::iterator it = wordsIndex.find(searchWords[i]); 
    //if the word exists then add product set to groups 
    if (it != wordsIndex.end()) {
      groups.push_back(it->second); 
    } else {  //if the word does not exist then add empty set to groups 
      groups.push_back(std::set<Product*>()); 
    }
  }

  std::set<Product*> matches; //holds matched products 
  //AND search 
  if (type == 0) { 
    matches = groups[0]; //intializes matches as product set for first keyword 
    //deals with other keyword sets
    for (size_t i = 1; i < groups.size(); ++i) {
      matches = setIntersection(matches, groups[i]); //makes sure to only use products that are in both sets
      if (matches.empty()) { //checks to see if there are none
        break; 
      }
    }
  } else { //OR search 
    for (size_t i = 0; i < groups.size(); ++i) {
      matches = setUnion(matches, groups[i]); //makes sure to only use products in either set 
    }
  }
  results.clear(); //takes out old content 
  //copy product pointer from the matches set into results 
  for (std::set<Product*>::iterator it = matches.begin(); it != matches.end(); ++it) {
    results.push_back(*it); 
  }
  return results; 
}

void MyDataStore::dump(std::ostream& ofile) {
  //make products and users

  //open products 
  ofile << "<products>\n"; 
  //go through every product 
  for (size_t i = 0; i < products_.size(); ++i) {
    if (products_[i]) {
      products_[i]->dump(ofile); //dump 
    }
  }
  ofile << "</products>\n"; //close file 

  //open users
  ofile << "<users>\n"; 
  //go through users and output 
  for (size_t i = 0; i < users_.size(); ++i) {
    User* currUser = users_[i];
    if (currUser) {
      currUser->dump(ofile); 
    }
  }
  ofile << "</users>\n";  //close
}

std::string MyDataStore::norm(const std::string& text) const {
  return convToLower(text); //makes lowercase
}

bool MyDataStore::addToCart(const std::string& username, Product* product){
  std::string normalName = norm(username); //makes sure lowercase
  //makes sure user exists 
  if(userMap.find(normalName) == userMap.end()) {
    return false; 
  }

  carts_[normalName].push_back(product); //add product to cart 
  return true;
}

bool MyDataStore::viewCart(const std::string& username, std::vector<Product*>& out) const {
  std::string normalName = norm(username); //makes sure lowercase 
  //makes sure user exists
  std::map<std::string, User*>::const_iterator uIt = userMap.find(normalName); 
  if (uIt == userMap.end()) {
    return false; 
  }

  //copy cart into out 
  std::map<std::string, std::vector<Product*>>::const_iterator cIt = carts_.find(normalName);
  if (cIt != carts_.end()) {
    out = cIt->second; //copy
  } else {
    out.clear(); 
  }
  return true; 
}

bool MyDataStore::buyCart(const std::string& username) {
  std::string normalName = norm(username); //makes sure lowercase

  //makes sure user exists 
  std::map<std::string, User*>::iterator uIt = userMap.find(normalName);
  if (uIt == userMap.end()) {
    return false; 
  }

  User* currentUser = uIt->second; //allows access to users data 

  //get users cart 
  std::vector<Product*>& cart = carts_[normalName]; 

  //build new cart of items not bought 
  std::vector<Product*> otherItems;

  //go through cart
  for (size_t i = 0; i < cart.size(); ++i) {
    Product* product = cart[i]; 
    //see if item can be bought --> not nullptr, product is in stock, balance is enough
    if (product != NULL && product->getQty() > 0 && currentUser->getBalance() >= product->getPrice()) {
      //buy 
      product->subtractQty(1); //reduce product stock by 1 
      currentUser->deductAmount(product->getPrice()); //redunce product price from user balance 
    } else { //keep item in the cart
      otherItems.push_back(product); 
    }
  }
  cart = otherItems; //replace cart with items not purchased
  return true; 
}


