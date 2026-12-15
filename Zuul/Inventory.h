 #ifndef INV_H
#define INV_H

#include "Item.h"
#include <vector>

class Inventory{
 private:
  std::vector<Item*> inventory;
public:
  Inventory(std::vector<Item*> inventory);
  Inventory(const Inventory& source);
  Inventory& operator=(const Inventory& source);
  ~Inventory();
  std::vector<Item*>::iterator removeItem(Item* item);
  void addItem(Item* item);
  void displayInventory();
  Item* getItem(const char* name);
};

#endif
