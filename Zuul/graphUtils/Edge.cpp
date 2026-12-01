#include <iostream>
#include <unordered_map>
using namespace std;

Edge::Edge(unordered_map<char*, Node*> nodeMap){
  this -> nodeMap = nodeMap;
}

Edge::Edge(const Edge& source){
  this -> nodeMap = source.nodeMap;
}

Edge& operator=(const Edge& source){
  this -> nodeMap = source.nodeMap;
}

friend ostream& operator<<(ostream& os, const Edge& edge){
  char divider[3] = ": ";
  for (const auto& [k,v] : edge.nodeMap){
    os << k << divider << v.id << endl;
  }
}

Edge::~Edge(){}
