#ifndef ITEM_H
#define ITEM_H

class Item{
private:
  char* name;
  char* description;
public:
  Item(char* name, char* description);
  Item(const Item& source);
  Item& operator=(const Item& source);
  ~Item();
  char* getName();
  char* getDescription();
};

#endif
