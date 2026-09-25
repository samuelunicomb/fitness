#include "graph.h"

#include <iostream>
#include <random>

using namespace std;

void graph::build_erdosrenyi ()
{
  double p = top.z / (top.netsize - 1);

  mt19937 gen (random_device {} ());

  uniform_real_distribution<double> d (0, 1);

  network = vector<vector<stub>> (200);

  for (int i = 0; i < top.netsize; ++i)
  {
    for (int j = i + 1; j < top.netsize; ++j)
    {
      if (d (gen) < p)
      {
        network[i].push_back (stub {j, 0});
        network[j].push_back (stub {i, 0});
      }
    }
  }
}
