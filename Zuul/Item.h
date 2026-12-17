#ifndef ITEM_H
#define ITEM_H

class Item{
private:
  const char* name; //name of item
  const char* description; //description of item
public:
  Item(const char* name, const char* description); //constructor
  Item(const Item& source); //copy constructor
  Item& operator=(const Item& source); //overloaded assignment operator
  ~Item(); //destructor
  const char* getName(); //gets the name of the item
  const char* getDescription(); //gets the description of the item
};

#endif
