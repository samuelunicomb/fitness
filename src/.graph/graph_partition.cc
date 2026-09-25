#include "graph.h"

#include <iostream>
#include <queue>
#include <cassert>

//#include "activation.h"

using namespace std;

int graph::partition_gccsize() // partitions a subset of nodes in a graph
{
  set<vector<int>> p;
  set<int> sorted;

  for(int i = 0; i < network.size(); ++i) sorted.insert(i);  

  int gccsize = 0;
  while(sorted.size() > 0) {
    int u = *sorted.begin();
    vector<int> cc = partition(u);
    for(int i = 0; i != cc.size(); ++i) {
      int v = cc[i];
      int e = sorted.erase(v);
      //if(sorted.erase(v) == 0) cout << "bug" << endl;
      assert(e > 0);
    }
    p.insert(cc);
    if(cc.size() > gccsize) gccsize = cc.size();
  }
  return gccsize;
}

set<vector<int>> graph::partition() // partitions network by connected components
{
  set<vector<int>> p;
  set<int> sorted;

  for(int i = 0; i < network.size(); ++i) sorted.insert(i);  

  while(sorted.size() > 0) {
    int u = *sorted.begin();
    vector<int> cc = partition(u);
    for(int i = 0; i != cc.size(); ++i) {
      int v = cc[i];
      if(sorted.erase(v) == 0) cout << "BUG" << endl;
    }
    p.insert(cc);
  }
  return p;
}

vector<int> graph::partition(int u) // get all nodes in connected component of u
{
  set<int> visited;
  vector<int> occupied;
  queue<int> adjacent;

  occupied.push_back(u);
  visited.insert(u);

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
    occupied.push_back(v);
  }
  return occupied;
}
