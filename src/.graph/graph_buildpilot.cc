#include "graph.h"

#include <iostream>

#include "utilitystructures.h"
#include "samplediscrete.h"
#include "samplepowerlaw.h"

using namespace std;

/*

Degree distribution flags are

  0. random regular
  1. poisson 
  2. scale free
  3. lognormal
  4. exponential

*/

///////// TODO THE PROBLEM OF DOUBLE EDGES OF ANY TYPE WILL BE SOLVED BY USING network = vector<map<int, stub>>, JUST NEED TO CHECK FOR LOOPS
//static set<set<int>> alledges; ///////// THIS IS NOW IN A DIFFERENT FILE, NEED TO FIX THIS!!!!!!!!

void graph::build_monoplex()
{
  network = vector<vector<stub>>(top.netsize);
  vector<stub> stubset = build_stubset(0, top.z);
  wire_pairs(stubset);
}

void graph::build_monoplex_triangles()
{
  network = vector<vector<stub>> (top.netsize);
  vector<stub> stubset = build_stubset(0, top.z);
  pair<vector<stub>, vector<stub>> p_t_stubset = triangulate_stubset(stubset);
  wire_pairs(get<0>(p_t_stubset));
  wire_triples(get<1>(p_t_stubset));
}

void graph::build_trilattice()
{
  network = vector<vector<stub>> (top.netsize);

  int w = top.trilattice.lwidth;
  int h = top.trilattice.lheight;

  // assumes rows j = 1, 3, 5, ... shift to the right
  for(int i = 0; i < h; ++i){
    for(int j = 0; j < w; ++j){
      int u = i * w + j;

      if(j < w - 1){
        network[u].push_back(stub{u + 1, 0});
        network[u + 1].push_back(stub{u, 0});
      }

      if(j < w + ((i + 1) % 2) - 1 && i < h - 1){
        network[u].push_back(stub{u + w + (i % 2), 0});
        network[u + w + (i % 2)].push_back(stub{u, 0});
      }

      if(j < w && j >= ((i + 1) % 2) && i < h - 1){
        network[u].push_back(stub{u + w - 1 + (i % 2), 0});
        network[u + w - 1 + (i % 2)].push_back(stub{u, 0});
      }
    }
  }
}

void graph::build_sbm()
{
  network = vector<vector<stub>> (top.netsize);

  // assumes two communities
  int c1 = top.sbm.c1 * top.netsize;
  int c2 = top.netsize - c1;

  double p1 = top.sbm.z1 / c1;
  double p2 = top.sbm.z2 / c2;
  double p12 = top.sbm.z12 / c2;

  //cout << c1 << " ";
  //cout << c2 << " ";
  //cout << endl;
  //cout << p1 << " ";
  //cout << p2 << " ";
  //cout << p12 << " ";
  //cout << endl;
  //cout << endl;

  mt19937 gen(random_device{}());
  uniform_real_distribution<double> uniform(0, 1);

  for(int i = 0; i < c1; ++i){
    for(int j = i + 1; j < c1; ++j){
      if(uniform(gen) < p1){
        network[i].push_back(stub{j, 0});
        network[j].push_back(stub{i, 0});
      }
      //cout << i << " " << j << endl;
    }
  }

  for(int i = c1; i < top.netsize; ++i){
    for(int j = i + 1; j < top.netsize; ++j){
      if(uniform(gen) < p2){
        network[i].push_back(stub{j, 0});
        network[j].push_back(stub{i, 0});
      }
      //cout << i << " " << j << endl;
    }
  }

  for(int i = 0; i < c1; ++i){
    for(int j = c1; j < top.netsize; ++j){
      if(uniform(gen) < p12){
        network[i].push_back(stub{j, 0});
        network[j].push_back(stub{i, 0});
      }
      //cout << i << " " << j << endl;
    }
  }

  // assumes rows j = 1, 3, 5, ... shift to the right
  //for(int i = 0; i < h; ++i){
  //  for(int j = 0; j < w; ++j){
  //    int u = i * w + j;

  //    if(j < w - 1){
  //      network[u].push_back(stub{u + 1, 0});
  //      network[u + 1].push_back(stub{u, 0});
  //    }

  //    if(j < w + ((i + 1) % 2) - 1 && i < h - 1){
  //      network[u].push_back(stub{u + w + (i % 2), 0});
  //      network[u + w + (i % 2)].push_back(stub{u, 0});
  //    }

  //    if(j < w && j >= ((i + 1) % 2) && i < h - 1){
  //      network[u].push_back(stub{u + w - 1 + (i % 2), 0});
  //      network[u + w - 1 + (i % 2)].push_back(stub{u, 0});
  //    }
  //  }
  //}
}
