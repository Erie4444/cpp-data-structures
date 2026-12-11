#ifndef STUDENT_H
#define STUDENT_H

class Student{
 private:
  char* name;
  int id;
 public:
  Student(char* name,int id);
  ~Student();
  char* getName();
  int getID();
};

#endif
