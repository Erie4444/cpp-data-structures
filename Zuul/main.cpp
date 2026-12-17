/*
  Eric Zhao
  Last Modified 12/17/2026
  A text-based RPG that is based on the map Skield from Among us
  Premise: You are a crew member that is cleaning up after an among us game 
 */
#include <iostream>
#include <cstring>
#include <algorithm>
#include <limits>
#include "Item.h"
#include "Inventory.h"
#include "Room.h"
#include "../utils/utils.h"

using namespace std;

//outputs all valid room options from a specific room (doesn't include any rooms that aren't unlocked via items)
void printHallwayOptions(Room* room){
  for (const auto& [direction, room] : room -> getValidHallways()){
    cout << direction << ": " << room -> getName() << endl;
  }
}

int main(){
  bool running = true;
  Room* currentRoom;
  //creating the items
  Item* workLetter = new Item("Letter","Hello Recruit,\n    Clean up 7 bodies around the ship\n    Throw the 7 bodies down the trash chute\n    Just use the trash chute once you have bodies to deposit them\n    Thank you\n    Management");

  Item* blueBody = new Item("BlueBody", "snapped");

  Item* greenBody = new Item("GreenBody", "shot");

  Item* whiteBody = new Item("WhiteBody", "vaporized");
  
  Item* brownBody = new Item("BrownBody", "stabbed");

  Item* yellowBody = new Item("YellowBody", "decayed");

  Item* cyanBody = new Item("CyanBody", "electrocuted");

  Item* pinkBody = new Item("PinkBody", "frozen");
  //used to verify if an item is a body
  vector<Item*> bodies = {blueBody, greenBody, whiteBody, brownBody, yellowBody, cyanBody, pinkBody};
  
  Item* spaceSuit = new Item("Spacesuit", "An ordinary spacesuit that perfectly fits you");
  //instantiates an inventory that has workLetter
  Inventory* inventory = new Inventory(vector<Item*>{workLetter});

  //cafeteria (split into 3 rooms)
  Room* cafeW = new Room("West Cafeteria", "You see an electrical panel mounted on the wall, half-eaten food still on the floor");
  Room* cafeS = new Room("South Cafeteria", "You see the stains of pizza grease and sauces dotting the tables");
  Room* cafeE = new Room("East Cafeteria", "The cafeteria seems so isolated and quiet without the other crewmates");
  cafeW -> addItem(yellowBody); //adds the yellowbody to the west cafeteria room

  //admin
  Room* admin = new Room("Admin","You hear the beeping of diagnostics and statistics displayed on the computer screen");

  //storage (split into 3 rooms)
  Room* storageN = new Room("North Storage", "You see the piles of metal and wooden boxes stacked high in the middle of the room");
  Room* storageW = new Room("West Storage", "There is an empty gasoline tank on the floor, you see a puddle of gasoline seeping out from under the tank");
  Room* storageE = new Room("East Storage", "You see cobwebs connecting the various cargo. The trash chute door and lever is on the wall\nThere is a door you can use to go outside the ship used for maintenance.\nYou see a warning on the wall: BE SURE TO USE YOUR SPACESUIT IN ORDER TO GO OUTSIDE");
  storageE -> addCommand("trashChute"); //adds a custom command to storageE, trashChute, which allows the usage of removing the bodies for the win condition

  //electrical
  Room* electrical = new Room("Electrical", "You hear the crackling of partially fixed wiring and smell the stench of burning");
  electrical -> addItem(cyanBody); //adds the cyanbody to electrical room

  //communications
  Room* comms = new Room("Communications", "All you hear is radio static, the interfaces all dark");

  //shields
  Room* shields = new Room("Shields", "The panel showing the diagnostics of the ship shields are at an all-time low");

  //navigation
  Room* nav = new Room("Navigation", "You see the emtpy seat where the captain of the ship would sit");
  nav -> addItem (brownBody); //adds the brown body to navigation

  //O2
  Room* o2 = new Room("O2", "You hear the distinct sound of the air filter circulating air through the ship");
  o2 -> addItem(greenBody); //adds the greenbody to o2

  //weapons
  Room* weapons = new Room("Weapons", "You see the many asteriods flying across space through the window");

  //medbay
  Room* medbay = new Room("Medbay", "The smell of medicine fills the air, you see messy beds and broken vials on the floor");
  medbay -> addItem(spaceSuit); //adds the spacesuit item used to gain access to outerspace

  //upper engine
  Room* upperEngine = new Room("Upper Engine", "You hear the low rumbling of the engine running");

  //lower engine
  Room* lowerEngine = new Room("Lower Engine", "You hear the low rumbling of the engine running");
  lowerEngine -> addItem(blueBody); //adds the blue body to lower engine

  //security
  Room* security = new Room("Security", "You see the unmaintained control panel, the camera feed showing static with some slight images of previous pictures it captured");

  //reactor (split into 3 rooms)
  Room* upperReactor = new Room("Upper Reactor", "You hear the rhythmic beeping of the hand identification panels");
  Room* midReactor = new Room("Middle Reactor", "You hear the faint buzzing of the running reactor. It seems to be working normally");
  Room* lowerReactor = new Room("Lower Reactor", "You hear the rhythmic beeping of the hand identification panels");
  lowerReactor -> addItem(whiteBody); //adds the white body to lower reactor

  //outerspace (only accessible if you use spacesuit in east storage)
  Room* space = new Room("Outerspace","Outer space feels so cold, even with your space suit on. You see stars and asteriods in the distance");
  space -> addItem(pinkBody); //adds the pink body in outer space

  //sets the starting room
  currentRoom = admin;

  //adding connections/hallways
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
  storageE -> addLock(spaceSuit,'s'); //adds a lock on a specific direction which can only be unlocked with that specific item
 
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

  //command chars
  char quitCommand[5] = "quit";
  char goCommand[3] = "go";
  char takeCommand[5] = "take";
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
  //second word if applicable
  char secondaryCommand[81] = "";
  //tracks the used item to check if its a valid item
  Item* usedItem;
  //tracks the desired room to check if its a valid room
  Room* desiredRoom;
  //tracks the amount of ejected bodies for the win condition
  int ejectedBodyCount = 0;

  //intro message
  cout << "Welcome to Zuul!\ntype 'help' for commands\nuse Letter in your inventory for more info" << endl;
  while (running){
    //getting user input
    cout << promptMsg;
    cin >> primaryCommand;
    
    //quit command
    if (!strcmp(primaryCommand, quitCommand)){
      running = false;
    }
    //help command
    else if (!strcmp(primaryCommand, helpCommand)){
      cout << "Commands: \nquit - quits out of Zuul\ninventory - displays the inventory\nuse <item> - uses an item in your inventory\ngo <direction> - travels to a room connected to your current room\ntake <item> - takes an item from the current room\ndrop <item> - drops an item from your inventory into the current room\nview - displays information about current room and statuses\nuse <action> - executes a room-specific action" << endl;
    }
    //view command
    else if (!strcmp(primaryCommand, viewCommand)){
      cout << "================" << endl;
      cout << "Ejected Bodies: " << ejectedBodyCount << endl;
      currentRoom -> printRoom();
    }
    //inventory command
    else if (!strcmp(primaryCommand, inventoryCommand)){
      inventory -> displayInventory();
    }
    //drop item command
    else if (!strcmp(primaryCommand, dropCommand)){
      cin >> secondaryCommand; //gets the name of the item the user wants to drop
      usedItem = inventory -> getItem(secondaryCommand); //gets the pointer to the item
      if (usedItem){ //checks if the item exists
	inventory -> removeItem(usedItem); //removes item from inventory
	currentRoom -> addItem(usedItem); //adds item to room
	cout << "dropped " << usedItem -> getName() << endl;
      } else{
	cout << "Item doesn't exist!" << endl;
      }
    }
    //take item command
    else if (!strcmp(primaryCommand, takeCommand)){
      cin >> secondaryCommand; //gets the item name that the user wants to take
      usedItem = currentRoom -> getItem(secondaryCommand); //gets the pointer to the item
      if (usedItem){ //checks if the item actually exits (getItem would return nullptr if it doesnt)
	inventory -> addItem(usedItem);
	currentRoom -> removeItem(usedItem);
	cout << "taken " << usedItem -> getName() << endl;
      } else{
	cout << "Item doesn't exist!" << endl;
      }
    }
    //use item command
    else if (!strcmp(primaryCommand,useCommand)){
      cin >> secondaryCommand; //getting the action/item they want to use
      usedItem = inventory -> getItem(secondaryCommand); //first checks if its a name of an item
      if (usedItem){
	//if it is an item, try to use it to remove a lock on the current room
	if (currentRoom -> removeLock(usedItem)){
	  inventory -> removeItem(usedItem);
	  cout << "used " << usedItem -> getName() << endl;
	} else if (usedItem == workLetter){ //if its the work letter, because that doesn't have a corresponding lock, just output the description
	  cout << workLetter -> getDescription() << endl;
	}
	else { //if it wasnt able to remove a lock, then it can't be used
	  cout << "Can't use item!" << endl;
	}
	//it could also be a custom command, so it checks if it is
      }else if (find(currentRoom->getCustomCommands().begin(), currentRoom -> getCustomCommands().end(), static_cast<const char*>(secondaryCommand)) != currentRoom -> getCustomCommands().end()){
	if (!strcmp(secondaryCommand,"trashChute")){ //if the command is trashChute (in east storage)
	  for (Item* body : bodies){ //checks the inventory for bodies
	    if (inventory -> getItem(body -> getName())){
	      inventory -> removeItem(body); //removes the body from inventory
	      ejectedBodyCount++; //adds 1 to the win condition
	    }
	  }
	  cout << "Ejected Bodies: " << ejectedBodyCount << endl;
	}
      }else{ //if its not an item nor action, then it doesn't exist
	cout << "Item/Action doesn't exist!" << endl;
      }
    }
    //go to room command
    else if(!strcmp(primaryCommand,goCommand)){
      cin >> secondaryCommand; //gets the desired room direction that they want to go
      if (currentRoom -> getOtherRoom(secondaryCommand[0])){ //checks if that room is even valid
	currentRoom = currentRoom -> getOtherRoom(secondaryCommand[0]); //if it is, set the current room to the next room
	currentRoom -> printRoom(); //print the room
      } else{
	cout << "Direction Invalid" << endl;
      }
    }
    cin.ignore(numeric_limits<std::streamsize>::max(),'\n'); //ensures no extra inputs get carried over to the next loop
    if (ejectedBodyCount == 7){ //win condition
      running = false;
      cout << "congratulations! You win!" << endl;
    }

  }
  
  return 0;
}
