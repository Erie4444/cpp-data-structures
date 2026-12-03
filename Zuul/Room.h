#ifndef ROOM_H
#define ROOM_H

#include <unordered_map>
#include <vector>
#include "Item.h"

class Room{
 private:
  char* name;
  char* description;
  std::unordered_map<char, Room*> hallways;
  std::unordered_map<Item*, char> locks;
  std::vector<Item*> inventory;
public:
  Room(char* name, char* description);
  Room(const Room& source);
  Room& operator=(const Room& source);
  ~Room();
  char* getName();
  void addHallway(char direction,Room* room);
  void addLock(Item* item,char direction);
  void addItem(Item* item);
  void removeItem(Item* item);
  std::unordered_map<char,Room*> getValidHallways();
  Room* getOtherRoom(char direction);
  void removeLock(Item* item);
  void printRoom();
  
};

#endif
