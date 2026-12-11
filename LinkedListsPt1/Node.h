#ifndef NODE_H
#define NODE_H

#include "Student.h"

class Node{
 private:
  Student* student = nullptr;
  Node* nextNode = nullptr;
 public:
  Node(Student* student);
  ~Node();
  Node* getNext();
  Student* getStudent();
  void setNext(Node* node);
};

#endif
