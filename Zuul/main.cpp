#include <iostream>
#include <cstring>
#include "Item.h"
#include "Inventory.h"
#include "Room.h"
#include "../utils/utils.h"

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

  Item* workLetter = new Item("Letter","Hello,\n    Clean up 7 bodies around the ship\n    Throw the 7 bodies down the trash chute    \nFind and take the 3 weapons around the ship");
  
  Inventory* inventory = new Inventory(vector<Item*>{workLetter});

  Room* admin = new Room("Admin","Admin desc");
  currentRoom = admin;
  
  char quitCommand[5] = "quit";
  char goCommand[3] = "go";
  char takeCommand[5] = "take";
  char inspectCommand[8] = "inspect";
  char inventoryCommand[10] = "inventory";
  char dropCommand[5] = "drop";
  char helpCommand[5] = "help";
  char useCommand[4] = "use";
  char viewCommand[5] = "view";
  
  char westCommand[5] = "west";
  char northCommand[6] = "north";
  char eastCommand[5] = "east";
  char southCommand[6] = "south";

  char promptMsg[4] = ">> ";

  //first word in the command
  char primaryCommand[81] = "";
  char secondaryCommand[81] = "";
  Item* usedItem;

  
  cout << "Welcome to Zuul!" << endl;

  while (running){
    //getting user input
    cout << promptMsg;
    cin >> primaryCommand;
    if (!strcmp(primaryCommand, quitCommand)){
      running = false;
    }
    else if (!strcmp(primaryCommand, inventoryCommand)){
      inventory -> displayInventory();
    }
    else if (!strcmp(primaryCommand,useCommand)){
      cin >> secondaryCommand;
      usedItem = inventory -> getItem(secondaryCommand);
      if (usedItem){
	if (currentRoom -> removeLock(usedItem)){
	  inventory -> removeItem(usedItem);
	}
	else {
	  cout << "Can't use item!" << endl;
	}
      } else{
	cout << "Item doesn't exist!" << endl;
      }
    }
  }
  
  return 0;
}
