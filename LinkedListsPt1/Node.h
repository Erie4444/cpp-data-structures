/*
Developed by Eric Zhao
Last Edited 12/11/2026
Node object for a linked List with objects of type Student
 */

//header guards
#ifndef NODE_H
#define NODE_H

#include "Student.h"

class Node{
 private:
  //nullptr by default to not give garbage data when accessing before assigment
  Student* student = nullptr;
  Node* nextNode = nullptr;
 public:
  /*
    Constructor
    takes in a student pointer that will be assigned to this node
   */
  Node(Student* student);

  /*
    Destructor
    deletes the instance of Student to ensure no memory leaks
   */
  ~Node();
  
  //returns the next node in the linked list
  Node* getNext();

  //gets the student pointer that was assigned to this node
  Student* getStudent();

  //sets the next node in the linked list connecting to this node
  void setNext(Node* node);
};

#endif
