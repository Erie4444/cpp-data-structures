#ifndef ROOM_H
#define ROOM_H

#include <unordered_map>
#include <vector>
#include "Item.h"

class Room{
 private:
  const char* name; //name of room
  const char* description; //description of room
  std::unordered_map<char, Room*> hallways; //rooms that this room is connected in with the direction to that room
  std::unordered_map<Item*, char> locks; //keeps track of the locked direction until an item is used
  std::vector<Item*> inventory; //contains the items in the room
  std::vector<const char*> customCommands; //any custom commands usable for this room
public:
  Room(const char* name, const char* description); //constructor
  Room(const Room& source); //copy constructor
  Room& operator=(const Room& source); //overloaded assignment operator
  ~Room(); //destructor
  const char* getName(); //gets the name of the room
  void addHallway(char direction,Room* room); //adds a hallway to the hallway map
  void addLock(Item* item,char direction); //adds a lock to the lock map
  void addItem(Item* item); //adds an item to the inventory vector
  void addCommand(const char* command); //adds a custom command to the custom commands vector
  std::vector<const char*> getCustomCommands(); //gets the custom commands for a room
  void removeItem(Item* item); //removes an item from the inventory vector
  std::unordered_map<char,Room*> getValidHallways(); //gets the valid hallway accounting for the locked hallways
  Room* getOtherRoom(char direction); //gets the other room based on an inputted direction
  int removeLock(Item* item); //removes a lock from the lock map
  void printRoom(); //prints the room information
  Item* getItem(const char* itemName); //gets an item based on its name
  
};

#endif
