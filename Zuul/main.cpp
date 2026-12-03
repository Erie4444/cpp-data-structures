#include <iostream>
#include "Item.h"
#include "Inventory.h"
#include "Room.h"

using namespace std;

int main(){
  //Inventory inventory;
  Room* currentRoom;
  char testName[81] = "test";
  char testDesc[81] = "This is a test room";
  char test2Name[81] = "test2";
  char test2Desc[81] = "This is test2";
  Room* test = new Room(testName,testDesc);
  Room* test2 = new Room(test2Name, test2Desc);
  test -> addHallway('w',test2);
  test2 -> addHallway('e',test);
  test -> printRoom();

  delete test;
  
  return 0;
}
