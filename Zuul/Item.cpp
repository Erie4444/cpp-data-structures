#include "Item.h"
#include <iostream>
#include <cstring>

using namespace std;

//constructor
Item::Item(const char* name, const char* description){
  this -> name = name;
  this -> description = description;
}

//copy constructor
Item::Item(const Item& source){
  this -> name = source.name;
  this -> description = source.description;
}

//overloaded assignment operator
Item& Item::operator=(const Item& source){
  if (this == &source){
    return (*this);
  }
  this -> name = source.name;
  this -> description = source.description;
  return (*this);
}

//destructor
Item::~Item(){}

//getter for the name of the item
const char* Item::getName(){
  return this -> name;
}

//getter for the description of the item
const char* Item::getDescription(){
  return this -> description;
}
  
