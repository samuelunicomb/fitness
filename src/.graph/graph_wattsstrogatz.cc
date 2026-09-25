#include "graph.h"

#include <iostream>
#include <random>
#include <set>

using namespace std;

void graph::build_wattsstrogatz ()
{
  int s_ring = int (top.z + 0.5);

  double misc_beta = 1.0;
  //double s_beta = top.misc_beta;
  double s_beta = misc_beta;
  cout << "ERROORRRRRRRRRRRRRRRRRRRRR need to update\n";

  mt19937 gen (random_device {} ());

  uniform_real_distribution<double> dedge (0, 1);
  uniform_int_distribution<int> dnode (0, top.netsize - 1);

  set<set<int>> edgeset;

  for (int i = 0; i < top.netsize; ++i) // create ring
  {
    for (int k = 1; k < s_ring / 2 + 1; ++k)
    {
      //s.insert (i);
      //s.insert ((top.netsize + ((i + k) % top.netsize)) % top.netsize);

      //edgeset.insert (s);

      edgeset.insert (set<int> {i, (top.netsize + ((i + k) % top.netsize)) % top.netsize});
    }
  }

  for (int i = 0; i < top.netsize; ++i) // rewire ring
  {
    for (int k = 1; k < s_ring / 2 + 1; ++k)
    {
      int joriginal = (top.netsize + ((i + k) % top.netsize)) % top.netsize;

      set<int> soriginal {i, joriginal};
      //soriginal.insert (i);
      //soriginal.insert (joriginal);

      if (dedge (gen) < s_beta)
      {
        int j = dnode (gen);

        set<int> s {i, j};
        //s.insert (i);
        //s.insert (j);

        if (s.size () > 1 && edgeset.find (s) == edgeset.end ())
        {
          edgeset.insert (s);
          edgeset.erase (soriginal);
        }
      }
    }
  }
  network = vector<vector<stub>> (top.netsize);

  for (auto it = edgeset.begin (); it != edgeset.end (); ++it)
  {
    // can be done in two lines
    set<int> e = *it;
    int u = *e.begin ();
    int v = *e.rbegin ();

    network[u].push_back (stub {v, 0});
    network[v].push_back (stub {u, 0});
  }
}
