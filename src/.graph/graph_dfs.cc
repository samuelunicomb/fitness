#include "graph.h"

#include <iostream>
#include <stack>

using namespace std;

void graph::dfs (int source, int label) // depth first search with labelling
{
  stack<int> S;

  S.push (source);

  set<int> discovered;

  while (S.size () > 0)
  {
    int u = S.top ();

    S.pop ();

    if (discovered.find (u) == discovered.end ())
    {
      discovered.insert (u);

      complabels[u] = label;

      for (auto it = networkset[u].begin (); it != networkset[u].end (); ++it)
      {
        S.push (*it);
      }
    }
  }
}
