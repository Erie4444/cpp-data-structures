#include "Node.h"
#include "Student.h"
#include <iostream>

using namespace std;

void iterate(Node* startingNode){
  Node* currentNode = startingNode;
  while(currentNode != nullptr){
    cout << currentNode -> getStudent() -> getName() << ": " << currentNode -> getStudent() -> getID() << endl;
    currentNode = currentNode -> getNext();
  }
}

int main(){
  char student1[5] = "Eric";
  char student2[7] = "Thilan";
  char student3[8] = "Matthew";
  char student4[6] = "Kenji";
  char insertStudent [4] = "Bob";
  char iterationMsg[10] = "Iteration";
  char insertionMsg[10] = "Insertion";
  char deletionMsg[9] = "Deletion";
  Node* node1 = new Node(new Student(student1,466504));
  Node* node2 = new Node(new Student(student2,466481));
  Node* node3 = new Node(new Student(student3,0));
  Node* node4 = new Node(new Student(student4,1));
  Node* insertNode = new Node(new Student(insertStudent,2));

  node1 -> setNext(node2);
  node2 -> setNext(node3);
  node3 -> setNext(node4);


  cout << iterationMsg << endl;
  iterate(node1);
  cout << endl;

  //insert between 2nd and 3rd node
  cout << insertionMsg << endl;
  node2 -> setNext(insertNode);
  insertNode -> setNext(node3);
  iterate(node1);

  //remove node 2
  delete node2;
  node1 -> setNext(insertNode);
  iterate(node1);
  return 0;
}
