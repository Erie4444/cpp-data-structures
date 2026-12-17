 #ifndef INV_H
#define INV_H

#include "Item.h"
#include <vector>

class Inventory{
 private:
  std::vector<Item*> inventory; //contains the items in the inventory
public:
  Inventory(std::vector<Item*> inventory); //constructor
  Inventory(const Inventory& source); //copy constructor
  Inventory& operator=(const Inventory& source); //overloaded assignment operator
  ~Inventory(); //destructor
  std::vector<Item*>::iterator removeItem(Item* item); //removes an item from the inventory
  void addItem(Item* item); //adds an item to the inventory
  void displayInventory(); //outputs the inventory
  Item* getItem(const char* name); //gets an item from the inventory based on the name of the item
};

#endif
