#include "Node.h"
#include "Student.h"

using namespace std;

Node::Node(Student* student){
  this -> student = student;
}
Node::~Node(){
  delete this -> student;
}

Node* Node::getNext(){
  return this -> nextNode;
}

Student* Node::getStudent(){
  return this -> student;
}

void Node::setNext(Node* node){
  this -> nextNode = node;
}
