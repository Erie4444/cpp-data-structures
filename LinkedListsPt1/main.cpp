#include "Node.h"
#include "Student.h"
#include <iostream>

using namespace std;


//iterates and outputs the contents in the linked list from a starting node
void iterate(Node* startingNode){
  Node* currentNode = startingNode;
  while(currentNode != nullptr){
    cout << currentNode -> getStudent() -> getName() << ": " << currentNode -> getStudent() -> getID() << endl;
    currentNode = currentNode -> getNext();
  }
}

int main(){
  //making the students and nodes
  char student1[5] = "Eric";
  char student2[7] = "Thilan";
  char student3[8] = "Matthew";
  char student4[6] = "Kenji";
  char insertStudent[4] = "Bob";
  char deleteStudent[4] = "Joe";
  char iterationMsg[10] = "Iteration";
  char insertionMsg[10] = "Insertion";
  char deletionMsg[9] = "Deletion";
  
  Node* node1 = new Node(new Student(student1,466504));
  Node* node2 = new Node(new Student(student2,466481));
  Node* node3 = new Node(new Student(student3,0));
  Node* node4 = new Node(new Student(student4,1));
  Node* insertNode = new Node(new Student(insertStudent,2));
  Student* deletedStudent = new Student(deleteStudent,3);
  Node* deleteNode = new Node(deletedStudent);

  //making the starting linked list
  node1 -> setNext(node2);
  node2 -> setNext(node3);
  node3 -> setNext(node4);

  //iteratoin test
  cout << iterationMsg << endl;
  iterate(node1);
  cout << endl;

  //insert between 2nd and 3rd node
  cout << insertionMsg << endl;
  node2 -> setNext(insertNode);
  insertNode -> setNext(node3);
  iterate(node1);
  cout << endl;

  //insert the deleteNode, iterate, delete the deleteNode, and iterate again to test if deletion works
  cout << deletionMsg << endl;
  insertNode -> setNext(deleteNode);
  deleteNode -> setNext(node3);
  iterate(node1);
  cout << endl;
  delete deleteNode;
  insertNode -> setNext(node3);
  iterate(node1);
  return 0;
}
