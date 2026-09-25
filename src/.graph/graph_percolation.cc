#include "graph.h"

using namespace std;

double graph::percolation_condition () // percolation transition
{  
  double s = 0;

  for (int i = 0 ; i != network.size (); ++i) 
  {
    int k  = 0;

    for (auto it = vkmap[i].begin (); it != vkmap[i].end (); ++it)
    {
      if (it->first > 0)
      {
        k += it->second;
      }
    }
    s += k * (k - 2);
  }
  return s / double (network.size ());
}
