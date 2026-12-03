#include <iostream>
#include "Item.h"
#include "Inventory.h"
#include "Room.h"

using namespace std;

void printHallwayOptions(Room* room){
  for (const auto& [direction, room] : room -> getValidHallways()){
    cout << direction << ": " << room -> getName() << endl;
  }
}



int main(){
  //Inventory inventory;
  bool running = true;
  Room* currentRoom;

  while (running){
    
  }
  
  return 0;
}
