#include <iostream>
#include <fstream>
#include <set>
#include <sstream>
#include <vector>
#include <iomanip>
#include <algorithm>
#include "product.h"
#include "db_parser.h"
#include "product_parser.h"
#include "util.h"
#include "mydatastore.h"

using namespace std;
struct ProdNameSorter {
    bool operator()(Product* p1, Product* p2) {
        return (p1->getName() < p2->getName());
    }
};
void displayProducts(vector<Product*>& hits);

int main(int argc, char* argv[])
{
    if(argc < 2) {
        cerr << "Please specify a database file" << endl;
        return 1;
    }

    /****************
     * Declare your derived DataStore object here replacing
     *  DataStore type to your derived type
     ****************/
    MyDataStore ds;



    // Instantiate the individual section and product parsers we want
    ProductSectionParser* productSectionParser = new ProductSectionParser;
    productSectionParser->addProductParser(new ProductBookParser);
    productSectionParser->addProductParser(new ProductClothingParser);
    productSectionParser->addProductParser(new ProductMovieParser);
    UserSectionParser* userSectionParser = new UserSectionParser;

    // Instantiate the parser
    DBParser parser;
    parser.addSectionParser("products", productSectionParser);
    parser.addSectionParser("users", userSectionParser);

    // Now parse the database to populate the DataStore
    if( parser.parse(argv[1], ds) ) {
        cerr << "Error parsing!" << endl;
        return 1;
    }

    cout << "=====================================" << endl;
    cout << "Menu: " << endl;
    cout << "  AND term term ...                  " << endl;
    cout << "  OR term term ...                   " << endl;
    cout << "  ADD username search_hit_number     " << endl;
    cout << "  VIEWCART username                  " << endl;
    cout << "  BUYCART username                   " << endl;
    cout << "  QUIT new_db_filename               " << endl;
    cout << "====================================" << endl;

    vector<Product*> hits;
    bool done = false;
    while(!done) {
        cout << "\nEnter command: " << endl;
        string line;
        getline(cin,line);
        stringstream ss(line);
        string cmd;
        if((ss >> cmd)) {
            if( cmd == "AND") {
                string term;
                vector<string> terms;
                while(ss >> term) {
                    term = convToLower(term);
                    terms.push_back(term);
                }
                hits = ds.search(terms, 0);
                displayProducts(hits);
            }
            else if ( cmd == "OR" ) {
                string term;
                vector<string> terms;
                while(ss >> term) {
                    term = convToLower(term);
                    terms.push_back(term);
                }
                hits = ds.search(terms, 1);
                displayProducts(hits);
            }
            else if ( cmd == "QUIT") {
                string filename;
                if(ss >> filename) {
                    ofstream ofile(filename.c_str());
                    ds.dump(ofile);
                    ofile.close();
                }
                done = true;
            }
	    /* Add support for other commands here */
            else if (cmd == "ADD") {
              std::string username; 
              int hitIndex; //index of result that is chosen
              //read in username and number 
              if (ss >> username >> hitIndex) {
                //make sure hitIndex is betweeen 1 and number of results
                if (hitIndex >= 1 && (size_t)hitIndex <= hits.size()) {
                  //get product that user selects
                  Product* selected = hits[hitIndex-1]; //need to -1
                  //attempt to add product to cart 
                  if (!ds.addToCart(username, selected)) {
                  std::cout << "Invalid request" << std::endl; 
                  }
                } else {
                  //invalid number 
                  std::cout << "Invalid request" << std::endl;               
                  }
              } else {
              //wrong format
              std::cout << "Invalid request" << std::endl; 
            }
           } 
           else if (cmd == "VIEWCART") {
            std::string username; 
            //read username 
            if (ss >> username) {
              std::vector<Product*> cart; 
              //get cart content 
              if (ds.viewCart(username, cart)) {
                //show each item in cart
                for (size_t i=0; i < cart.size(); ++i) {
                  std::cout << "Item " << (i+1) << std::endl; 
                  std::cout << cart[i]->displayString() << std::endl << std::endl; 
                }
              } else {
                //could not find username
                std::cout << "Invalid username" << std::endl; 
              }
            } else {
              //format problem 
              std::cout << "Invalid request" << std::endl; 
            }
          }
          else if (cmd == "BUYCART") {
            std::string username; 
            //read username 
            if (ss >> username) {
              //try and buy all valid items in cart 
              if (!ds.buyCart(username)) {
                //could not find username 
                std::cout << "Invalid username" << std::endl; 
              }
            } else {
              //format problem 
              std::cout << "Invalid request" << std::endl; 
            }
          }




            else {
                cout << "Unknown command" << endl;
            }
        }

    }
    return 0;
}


void displayProducts(vector<Product*>& hits)
{
    int resultNo = 1;
    if (hits.begin() == hits.end()) {
    	cout << "No results found!" << endl;
    	return;
    }
    std::sort(hits.begin(), hits.end(), ProdNameSorter());
    for(vector<Product*>::iterator it = hits.begin(); it != hits.end(); ++it) {
        cout << "Hit " << setw(3) << resultNo << endl;
        cout << (*it)->displayString() << endl;
        cout << endl;
        resultNo++;
    }
}
