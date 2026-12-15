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

  Item* workLetter = new Item("Letter","Hello,\n    Clean up 7 bodies around the ship\n    Throw the 7 bodies down the trash chute    \nFind and take the 2 weapons around the ship");

  Item* blueBody = new Item("Blue Body", "snapped");

  Item* greenBody = new Item("Green Body", "shot");

  Item* whiteBody = new Item("White Body", "vaporized");
  
  Item* brownBody = new Item("Brown Body", "stabbed");

  Item* yellowBody = new Item("Yellow Body", "decayed");

  Item* cyanBody = new Item("Cyan Body", "electrocuted");

  Item* pinkBody = new Item("Pink Body", "frozen");

  Item* knife = new Item("Knife", "Bloody");

  Item* gun = new Item("Gun", "Smokey");

  Item* spaceSuit = new Item("Spacesuit", "very cool");

  Inventory* inventory = new Inventory(vector<Item*>{workLetter});

  //cafeteria
  Room* cafeW = new Room("West Cafeteria", "West Cafeteria desc");
  Room* cafeS = new Room("South Cafeteria", "South Cafeteria desc");
  Room* cafeE = new Room("East Cafeteria", "East Cafeteria desc");
  
  Room* admin = new Room("Admin","Admin desc");

  Room* storageN = new Room("North Storage", "North Storage desc");
  Room* storageW = new Room("West Storage", "West Storage desc");
  Room* storageE = new Room("East Storage", "East Storage desc");
  storageE -> addCommand("trashChute");

  Room* electrical = new Room("Electrical", "Electrical desc");
  
  Room* comms = new Room("Communications", "Communications desc");

  Room* shields = new Room("Shields", "Shields desc");

  Room* nav = new Room("Navigation", "Navigation desc");

  Room* o2 = new Room("O2", "O2 desc");

  Room* weapons = new Room("Weapons", "Weapons desc");

  Room* medbay = new Room("Medbay", "Medbay desc");

  Room* upperEngine = new Room("Upper Engine", "Upper Engine desc");

  Room* lowerEngine = new Room("Lower Engine", "Lower Engine desc");

  Room* security = new Room("Security", "Security desc");

  Room* upperReactor = new Room("Upper Reactor", "Upper Reactor desc");
  Room* midReactor = new Room("Middle Reactor" ,"Middle Reactor desc");
  Room* lowerReactor = new Room("Lower Reactor", "Lower Reactor desc");

  Room* space = new Room("Outerspace","Very cold");
  
  currentRoom = admin;

  admin -> addHallway('n',cafeS);
  cafeS -> addHallway('s',admin);

  cafeS -> addHallway('w',cafeW);
  cafeW -> addHallway('s',cafeS);

  cafeW -> addHallway('e',cafeE);
  cafeE -> addHallway('w',cafeW);

  cafeE -> addHallway('s',cafeS);
  cafeS -> addHallway('e',cafeE);

  cafeW -> addHallway('w',medbay);
  medbay -> addHallway('e',cafeW);

  medbay -> addHallway('n',upperEngine);
  upperEngine -> addHallway('e', medbay);

  upperEngine -> addHallway('s', security);
  security -> addHallway('n', upperEngine);

  security -> addHallway('w', midReactor);
  midReactor -> addHallway('e', security);

  midReactor -> addHallway('n', upperReactor);
  upperReactor -> addHallway('s', midReactor);

  midReactor -> addHallway('s', lowerReactor);
  lowerReactor -> addHallway('n', midReactor);

  security -> addHallway('s', lowerEngine);
  lowerEngine -> addHallway('n', security);

  lowerEngine -> addHallway('e', electrical);
  electrical -> addHallway('w', lowerEngine);

  electrical -> addHallway('s', storageW);
  storageW -> addHallway('w', electrical);

  storageW -> addHallway('n', storageN);
  storageN -> addHallway('w', storageW);

  storageN -> addHallway('e', storageE);
  storageE -> addHallway('n', storageN);

  storageE -> addHallway('w', storageW);
  storageW -> addHallway('e', storageE);

  storageN -> addHallway('n', admin);
  admin -> addHallway('s', storageN);

  storageE -> addHallway('e', comms);
  comms -> addHallway('w', storageE);

  storageE -> addHallway('s',space);
  space -> addHallway('n',storageE);

  comms -> addHallway('n', shields);
  shields -> addHallway('w', comms);

  shields -> addHallway('n', nav);
  nav -> addHallway('s', shields);

  nav -> addHallway('n', o2);
  o2 -> addHallway('e', nav);

  o2 -> addHallway('n', weapons);
  weapons -> addHallway('s', o2);

  weapons -> addHallway('w', cafeE);
  cafeE -> addHallway('e', weapons);
  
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
  Room* desiredRoom;
  
  cout << "Welcome to Zuul!\ntype 'help' for commands" << endl;
  while (running){
    cout << endl;
    //getting user input
    currentRoom -> printRoom();
    
    cout << promptMsg;
    cin >> primaryCommand;
    //quit command
    if (!strcmp(primaryCommand, quitCommand)){
      running = false;
    }
    //help command
    if (!strcmp(primaryCommand, helpCommand)){
      cout << "Commands: \nquit - quits out of Zuul\ninventory - displays the inventory\nuse <item> - uses an item in your inventory\ngo <direction> - travels to a room connected to your current room" << endl;
    }
    //inventory command
    else if (!strcmp(primaryCommand, inventoryCommand)){
      inventory -> displayInventory();
    }
    //use item command
    else if (!strcmp(primaryCommand,useCommand)){
      cin >> secondaryCommand;
      usedItem = inventory -> getItem(secondaryCommand);
      if (usedItem){
	if (currentRoom -> removeLock(usedItem)){
	  inventory -> removeItem(usedItem);
	} else if (usedItem == workLetter){
	  cout << workLetter -> getDescription();
	}
	else {
	  cout << "Can't use item!" << endl;
	}
      }else if (find(currentRoom->getCustomCommands().begin(), currentRoom -> getCustomCommands.end(), secondaryCommand) != currentRoom.getCustomCommands().end()){
	
      }
    }else{
	cout << "Item doesn't exist!" << endl;
      }
    }
    //go to room command
    else if(!strcmp(primaryCommand,goCommand)){
      cin >> secondaryCommand;
      if (currentRoom -> getOtherRoom(secondaryCommand[0])){
	currentRoom = currentRoom -> getOtherRoom(secondaryCommand[0]);
      } else{
	cout << "Direction Invalid" << endl;
      }
    }
  }
  
  return 0;
}
