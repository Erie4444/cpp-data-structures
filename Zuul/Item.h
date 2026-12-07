#ifndef ITEM_H
#define ITEM_H

class Item{
private:
  const char* name;
  const char* description;
public:
  Item(const char* name, const char* description);
  Item(const Item& source);
  Item& operator=(const Item& source);
  ~Item();
  const char* getName();
  const char* getDescription();
};

#endif
