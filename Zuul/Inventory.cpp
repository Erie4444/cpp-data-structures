#include "Inventory.h"
#include "Item.h"
#include <vector>
#include <iterator>
#include <iostream>
#include <cstring>
#include <algorithm>

using namespace std;

//constructor
Inventory::Inventory(vector<Item*> inventory){
  this -> inventory = inventory;
}

//copy constructor
Inventory::Inventory(const Inventory& source){
  this -> inventory = source.inventory;
}

//overloaded assignment operator
Inventory& Inventory::operator=(const Inventory& source){
  if (this == &source){
    return (*this);
  }
  this -> inventory = source.inventory;
  return (*this);
}

//destructor
Inventory::~Inventory(){}

//gets an item from the inventory
Item* Inventory::getItem(const char* name){
  //goes through the inventory and returns the item pointer if it finds it. nullptr if not
  for (auto it = this -> inventory.begin(); it != this -> inventory.end(); ++it){
    if (!strcmp((*it) -> getName(), name)){
      return (*it);
    }
  }
  return nullptr;
}

//removes an item from the inventory
vector<Item*>::iterator Inventory::removeItem(Item* item){
  return this -> inventory.erase(remove(this -> inventory.begin(), this -> inventory.end(), item), this -> inventory.end());
}

//adds an item to the inventory
void Inventory::addItem(Item* item){
  this -> inventory.push_back(item);
}

//prints out the inventory
void Inventory::displayInventory(){
  cout << "Inventory:" << endl;
  //goes through the inventory and prints out the item names
  for (auto it = this -> inventory.begin(); it != this -> inventory.end(); ++it){
    cout << (*it) -> getName() << ' ';
  }
  cout << endl;
}
