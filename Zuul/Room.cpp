#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cstring>
#include "Item.h"
#include "Room.h"

using namespace std;

Room::Room(const char* name, const char* description){
  this -> name = name;
  this -> description = description;
}

Room::Room(const Room& source){
  this -> name = source.name;
  this -> description = source.description;
}

Room& Room::operator=(const Room& source){
  if (this == &source){
    return (*this);
  }
  this -> name = source.name;
  this -> description = source.description;
  return (*this);
}

Room::~Room(){}

const char* Room::getName(){
  return this -> name;
}

void Room::addHallway(char direction, Room* room){
  this -> hallways[direction] = room;
}

void Room::addLock(Item* item, char direction){
  this -> locks[item] = direction;
}

void Room::addItem(Item* item){
  this -> inventory.push_back(item);
}

void Room::removeItem(Item* item){
  this -> inventory.erase(remove(this -> inventory.begin(), this -> inventory.end(), item), this -> inventory.end());
}

Item* Room::getItem(const char* itemName){
  for (Item* item : this -> inventory){
    if (!strcmp(itemName,item -> getName())){
      return item;
    }
  }
  return nullptr;
}

unordered_map<char, Room*> Room::getValidHallways(){
  vector<char> lockedDirections;
  unordered_map<char, Room*> validDirections;
  for (const auto& [item,direction] : this -> locks){
    lockedDirections.push_back(direction);
  }
  for (const auto& [direction, room] : this -> hallways){
    if (find(lockedDirections.begin(), lockedDirections.end(), direction) == lockedDirections.end()){
      validDirections[direction] = room;
    }
  }

  return validDirections;
}

Room* Room::getOtherRoom(char direction){
  for (const auto& [validDirection, room] : this -> getValidHallways()){
    if (direction == validDirection){
      return room;
    }
  }
  return nullptr;
		   
}

int Room::removeLock(Item* item){
  return this -> locks.erase(item);
}

void Room::printRoom(){
  cout << this -> name << endl;
  cout << this -> description << endl;
  cout << "items:" << endl;
  for (Item* item : this -> inventory){
    cout << item -> getName() << endl;
  }
  cout << endl;
  cout << "actions:" << endl;
  for (const char* action : this -> customCommands){
    cout << action << endl;
  }
  cout << endl;
  cout << "directions:" << endl;
  for (const auto& [key, value] : this -> getValidHallways()){
    cout << key << ": " << value -> getName() << endl;
  }
}

void Room::addCommand(const char* command){
  this -> customCommands.push_back(command);
}

vector<const char*> Room::getCustomCommands(){
  return this -> customCommands;
}
