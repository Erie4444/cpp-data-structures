#ifndef ROOM_H
#define ROOM_H

#include <unordered_map>
#include <vector>
#include "Item.h"

class Room{
 private:
  const char* name;
  const char* description;
  std::unordered_map<char, Room*> hallways;
  std::unordered_map<Item*, char> locks;
  std::vector<Item*> inventory;
  std::vector<const char*> customCommands;
public:
  Room(const char* name, const char* description);
  Room(const Room& source);
  Room& operator=(const Room& source);
  ~Room();
  const char* getName();
  void addHallway(char direction,Room* room);
  void addLock(Item* item,char direction);
  void addItem(Item* item);
  void addCommand(const char* command);
  std::vector<const char*> getCustomCommands();
  void removeItem(Item* item);
  std::unordered_map<char,Room*> getValidHallways();
  Room* getOtherRoom(char direction);
  int removeLock(Item* item);
  void printRoom();
  Item* getItem(const char* itemName);
  
};

#endif
