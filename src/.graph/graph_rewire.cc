#include "graph.h"

#include <set>
#include <iostream>
#include <algorithm>
#include <random>

using namespace std;

// rewire monoplex, assume edgetype 0
void graph::rewire ()
{
  vector<stub> s;

  for (int i = 0; i != network.size (); ++i) 
  {
    for (int j = 0; j != network[i].size (); ++j) 
    {
      s.push_back (stub {i, 0});
    }
  }
  shuffle (s.begin (), s.end (), mt19937 (random_device {} ()));

  vector<vector<stub>> g (network.size ());

  set<set<int>> edges;

  for (int i = 0; i != s.size (); i += 2)
  {
    stub sdummyu = s[i];
    stub sdummyv = s[i + 1];

    int u = sdummyu.nodeindex;
    int v = sdummyv.nodeindex;

    set<int> dummy;
    dummy.insert (u);
    dummy.insert (v);

    if (edges.find (dummy) == edges.end ())
    {
      sdummyu.nodeindex = v;
      sdummyv.nodeindex = u;

      g[u].push_back (sdummyu);
      g[v].push_back (sdummyv);

      edges.insert (dummy);
    }
  }
  network = g;

  //initialise_vk_vm_directed ();
}
