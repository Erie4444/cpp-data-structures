#include "Item.h"
#include <iostream>
#include <cstring>

using namespace std;

Item::Item(char* name, char* description){
  this -> name = name;
  this -> description = description;
}

Item::Item(const Item& source){
  this -> name = source.name;
  this -> description = source.description;
}

Item& Item::operator=(const Item& source){
  if (this == &source){
    return (*this);
  }
  this -> name = source.name;
  this -> description = source.description;
  return (*this);
}

Item::~Item(){}

char* Item::getName(){
  return this -> name;
}

char* Item::getDescription(){
  return this -> description;
}
  
