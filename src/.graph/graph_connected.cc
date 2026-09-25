#include "graph.h"

#include <iostream>
#include <queue>

//#include "activation.h"

using namespace std;

/*

BIG CHANGES MADE WITHOUT VERIFYING

*/

map<int, int> graph::connected() // partitions a subset of nodes in a graph
{
  set<int> tosort, ccmax;
  map<int, int> d;

  for(int i = 0; i < network.size(); ++i) { // identify vulnerable nodes
    tosort.insert(i);  
  }

  while(tosort.size() > 0) { // partition vulnerable nodes
    int u = *tosort.begin();
    set<int> cc = connected(u);

    for(auto it = cc.begin(); it != cc.end(); ++it) {
      int v = *it;
      int erasedcount = tosort.erase(v);
      if(erasedcount == 0) cout << "BUG" << endl;
    }
    ++d[cc.size()];
    if(cc.size() > ccmax.size()) ccmax = cc;
  }
  return d;
}

set<int> graph::connected(int u) // get connected component of u // NOT VERIFIED
{
  set<int> occupied, visited;
  queue<int> adjacent;
  occupied.insert(u);
  for(int i = 0; i != network[u].size(); ++i) {
    adjacent.push(network[u][i].nodeindex);
    visited.insert(network[u][i].nodeindex);
  }

  while(adjacent.size() > 0) {
    int v = adjacent.front();
    for(int i = 0; i < network[v].size(); ++i) {
      if(visited.find(network[v][i].nodeindex) == visited.end()) {
        adjacent.push(network[v][i].nodeindex);  
        visited.insert(network[v][i].nodeindex);  
      }
    }
    adjacent.pop();
    occupied.insert(v);
  }
  return occupied;
}
