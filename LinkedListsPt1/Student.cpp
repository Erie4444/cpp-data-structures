#include "Student.h"

using namespace std;

Student::Student(char* name, int id){
  this -> name = name;
  this -> id = id;
}

Student::~Student(){}

char* Student::getName(){
  return this -> name;
}

int Student::getID(){
  return this -> id;
}
