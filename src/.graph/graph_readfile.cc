#include "graph.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <random>

using namespace std;

void graph::build_readfile() // read two column edgelist from file
{
  network = vector<vector<stub>>(1000000);

  string filename = networkname;
  ifstream myfile(filename);
  string line;

  while(getline(myfile, line)){
    istringstream iss(line);

    int u, v;
    if(!(iss >> u >> v)) break;

    network[u].push_back(stub{v, 0});
    network[v].push_back(stub{u, 0});
  }
  
  while(network.back().size() == 0) network.pop_back();

  top.netsize = network.size();
  top.zoriginal = averagedegree();
  top.z = averagedegree();
}
