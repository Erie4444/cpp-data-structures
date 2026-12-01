#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include "Item.h"

using namespace std;

Room::Room(char* name, char* description){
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
}

Room::~Room(){}

char* Room::getName(){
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
  erase(this -> inventory, item);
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

void removeLock(Item* item){
  this -> locks.erase(item);
}

void printRoom(){
  cout << this -> (*name) << endl;
  cout << this -> (*description) << endl;
}
  
