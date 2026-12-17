#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cstring>
#include "Item.h"
#include "Room.h"

using namespace std;

//constructor
Room::Room(const char* name, const char* description){
  this -> name = name;
  this -> description = description;
}

//copy constructor
Room::Room(const Room& source){
  this -> name = source.name;
  this -> description = source.description;
}

//overloaded assignment operator
Room& Room::operator=(const Room& source){
  if (this == &source){
    return (*this);
  }
  this -> name = source.name;
  this -> description = source.description;
  return (*this);
}

//destructor
Room::~Room(){}

//gets the name of the room
const char* Room::getName(){
  return this -> name;
}

//adds a hallway to another room
void Room::addHallway(char direction, Room* room){
  this -> hallways[direction] = room;
}

//adds a lock on a specific direction that needs an item
void Room::addLock(Item* item, char direction){
  this -> locks[item] = direction;
}

//adds an item to the room
void Room::addItem(Item* item){
  this -> inventory.push_back(item);
}

//removes an item from the room
void Room::removeItem(Item* item){
  this -> inventory.erase(remove(this -> inventory.begin(), this -> inventory.end(), item), this -> inventory.end());
}

//gets an item based on its name
Item* Room::getItem(const char* itemName){
  for (Item* item : this -> inventory){ //checking through every item
    if (!strcmp(itemName,item -> getName())){ //if the name matches, then return the item pointer
      return item;
    }
  }
  return nullptr; //else retur nullptr
}

//gets the valid hallways that the user can access currently
unordered_map<char, Room*> Room::getValidHallways(){
  vector<char> lockedDirections;
  unordered_map<char, Room*> validDirections;
  //takes note of all directions that the user can't access
  for (const auto& [item,direction] : this -> locks){
    lockedDirections.push_back(direction);
  }
  //adds the direction to valid directions if that direction isn't in lockedDirections
  for (const auto& [direction, room] : this -> hallways){
    if (find(lockedDirections.begin(), lockedDirections.end(), direction) == lockedDirections.end()){
      validDirections[direction] = room;
    }
  }
  return validDirections;
}

//gets the other room pointer based on the direction
Room* Room::getOtherRoom(char direction){
  //checks if the user can access that direction
  for (const auto& [validDirection, room] : this -> getValidHallways()){
    if (direction == validDirection){
      return room; //if yes, then return the corresponding room
    }
  }
  return nullptr; //else return nullptr
		   
}

//removes a lock using an item
int Room::removeLock(Item* item){
  return this -> locks.erase(item);
}

//prints out the information for the room
void Room::printRoom(){
  cout << this -> name << endl;
  cout << this -> description << endl;
  cout << "items:" << endl;
  for (Item* item : this -> inventory){ //prints out all items
    cout << item -> getName() << endl;
  }
  cout << endl;
  cout << "actions:" << endl;
  for (const char* action : this -> customCommands){ //prints out all custom actions
    cout << action << endl;
  }
  cout << endl;
  cout << "directions:" << endl;
  for (const auto& [key, value] : this -> getValidHallways()){ //prints out all valid directions
    cout << key << ": " << value -> getName() << endl;
  }
}

//adds a custom command to a room
void Room::addCommand(const char* command){
  this -> customCommands.push_back(command);
}

//gets all custom commands from a room
vector<const char*> Room::getCustomCommands(){
  return this -> customCommands;
}
