#ifndef MYDATASTORE_H 
#define MYDATASTORE_H 

#include <vector> 
#include <string>
#include <set>
#include <map>
#include <ostream>
#include "datastore.h"
#include "product.h"
#include "user.h"

class MyDataStore : public DataStore {
  public:
  MyDataStore();
  ~MyDataStore(); 

  void addProduct(Product* product); 
  void addUser(User* user); 
  std::vector<Product*> search(std::vector<std::string>& words, int type); //search based on words and type
  void dump(std::ostream& ofile); 
  
  bool addToCart(const std::string& username, Product* product); //false if username not found or product == null
  bool viewCart(const std::string& username, std::vector<Product*>& out) const; //copies users cart into out and returns true 
  bool buyCart(const std::string& username); //to buy items in cart 

  private:
  std::vector<Product*> products_; //to store all products 
  std::vector<User*> users_; //to store all users 
  std::map<std::string, std::set<Product*>> wordsIndex; //maps keyword to set of products for the search
  std::map<std::string, User*> userMap; 
  std::map<std::string, std::vector<Product*>> carts_; 
  std::string norm(const std::string& text) const; //to make sure to be consistent with lowercase
};

#endif
