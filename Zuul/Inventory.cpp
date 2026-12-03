#include "Inventory.h"
#include "Item.h"
#include <vector>
#include <iterator>
#include <iostream>
#include <algorithm>

using namespace std;

Inventory::Inventory(vector<Item*> inventory){
  this -> inventory = inventory;
}

Inventory::Inventory(const Inventory& source){
  this -> inventory = source.inventory;
}

Inventory& Inventory::operator=(const Inventory& source){
  if (this == &source){
    return (*this);
  }
  this -> inventory = source.inventory;
  return (*this);
}

Inventory::~Inventory(){}

void Inventory::removeItem(Item* item){
  this -> inventory.erase(remove(this -> inventory.begin(), this -> inventory.end(), item), this -> inventory.end());
}

void Inventory::addItem(Item* item){
  this -> inventory.push_back(item);
}

void Inventory::displayInventory(){
  cout << "Inventory:" << endl;
  for (auto it = this -> inventory.begin(); it != this -> inventory.end(); ++it){
    cout << (*it) -> getName() << ' ';
  }
  cout << endl;
}
