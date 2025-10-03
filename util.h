#ifndef UTIL_H
#define UTIL_H

#include <string>
#include <iostream>
#include <set>


/** Complete the setIntersection and setUnion functions below
 *  in this header file (since they are templates).
 *  Both functions should run in time O(n*log(n)) and not O(n^2)
 */
template <typename T>
std::set<T> setIntersection(std::set<T>& s1, std::set<T>& s2)
{
  std::set<T>* smaller = &s1; //smaller set pointers
  std::set<T>* larger = &s2; //larger set pointers

  //find the smaller set with less elements
  if (s1.size() < s2.size()){
    smaller = &s1; 
    larger = &s2; 
  } else {
    smaller = &s2; 
    larger = &s1; 
  }

  std::set<T> output; //to hold the output 
  //to go through the smaller set 
  for (typename std::set<T>::iterator it = smaller->begin(); it != smaller->end(); ++it) {
    if (larger->find(*it) != larger->end()) { //looks for the element from the smaller set in the larger set
      output.insert(*it); //puts it in output set
    } 
  }
  return output; 




}
template <typename T>
std::set<T> setUnion(std::set<T>& s1, std::set<T>& s2)
{
  std::set<T> output; //to hold the output
  //go through s1 and put them into the output set 
  for (typename std::set<T>::iterator it = s1.begin(); it != s1.end(); ++it) {
    output.insert(*it);
  } 
  //go through s2 and put them into the output set
  for (typename std::set<T>::iterator it = s2.begin(); it != s2.end(); ++it) {
    output.insert(*it);
  } 
  return output; 
}

/***********************************************/
/* Prototypes of functions defined in util.cpp */
/***********************************************/

std::string convToLower(std::string src);

std::set<std::string> parseStringToWords(std::string line);

// Used from http://stackoverflow.com/questions/216823/whats-the-best-way-to-trim-stdstring
// Removes any leading whitespace
std::string &ltrim(std::string &s) ;

// Removes any trailing whitespace
std::string &rtrim(std::string &s) ;

// Removes leading and trailing whitespace
std::string &trim(std::string &s) ;
#endif
