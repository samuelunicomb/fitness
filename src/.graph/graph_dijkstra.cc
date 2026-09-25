#include "graph.h"

#include <iostream>
#include <cmath>
#include <set>

using namespace std;

struct tentd // tentative distance between source and node v
{
  int v, d;

  tentd () {};

  tentd (int a, int b)
  {
    v = a;
    d = b;
  }
  
  bool operator<(const tentd& rhs) const
  {
    if (d != rhs.d)
    {
      return d < rhs.d; // sort by distance from source
    }
    else            
    {
      return v < rhs.v; // if equidistant, sort by node id 
    }
  }
};

double pearson (map<pair<int, int>, int> &m)
{
  int ex  = 0;
  int ey  = 0;
  int exx = 0;
  int exy = 0;
  int eyy = 0;

  int s = 0;

  for (auto it = m.begin (); it != m.end (); ++it)
  {
    int k1 = it->first.first;
    int k2 = it->first.second;

    ex  += it->second * k1;
    ey  += it->second * k2;
    exx += it->second * k1 * k1;
    exy += it->second * k1 * k2;
    eyy += it->second * k2 * k2;

    s += it->second;
  }

  double p;
  p  = exy / double (s) - (ex / double (s)) * (ey / double (s));
  p /= sqrt (exx / double (s) - pow (ex / double (s), 2));
  p /= sqrt (eyy / double (s) - pow (ey / double (s), 2));

  //if (isnan (p))
  {
    p = 12345;
  }
  return p;
}

void graph::dijkstra () // Dijkstra's algorithm over all sources
{
  map<int, int> dfreq;

  vector<map<pair<int, int>, int>> tuples (100); 

  for (int source = 0; source < top.netsize; ++source)
  {
    if (source % (top.netsize / 100000) == 0) cout << source << endl;

    set<int> unvisited;

    vector<tentd> distanceid (top.netsize);

    multiset<tentd> distancesort;

    for (int i = 0; i < top.netsize; ++i) // initialising dynamic quantities
    {
      if (i != source)
      {
        unvisited.insert (i);

        distanceid[i] = tentd {i, top.netsize};

        distancesort.insert (tentd {i, top.netsize});
      }
      else
      {
        distanceid[i] = tentd {i, 0};

        distancesort.insert (tentd {i, 0});
      }
    }

    while (unvisited.size () > 0) // traversing graph from source
    {
      tentd utent = *distancesort.begin ();

      int u = utent.v;

      unvisited.erase (u);

      distancesort.erase (utent);

      for (int i = 0; i < network[u].size (); ++i)
      {
        int v = network[u][i].nodeindex; 

        if (unvisited.find (v) != unvisited.end ())
        {
          if (distanceid[u].d + 1 < distanceid[v].d)
          {
            distancesort.erase (distanceid[v]);

            distanceid[v].d = distanceid[u].d + 1;

            distancesort.insert (distanceid[v]);
          }
        }
      }
    }

    for (int i = 0; i < distanceid.size (); ++i) // average shortest path
    {
      if (source < i && distanceid[i].d < top.netsize) // avoid double counting, and only count connected nodes
      {
        ++dfreq[distanceid[i].d];

        ++tuples[distanceid[i].d][make_pair (network[source].size (), network[i].size ())];
      }
    }
  }
  //int total = 0;
  //int mean  = 0;

  //for (auto it = dfreq.begin (); it != dfreq.end (); ++it)
  //{
  //  //mean  += it->first * it->second;
  //  //total += it->second;

  //  cout << it->first << " ";
  //  cout << it->second << " ";
  //  cout << endl;
  //}

  //cout << "average shortest path : " << mean / double (total) << " ";
  //if (degreedist == "poisson") cout << (log (top.netsize) - 0.57722)  / log (z) + 0.5 << " ";
  //if (degreedist == "regular") cout << (log ((top.netsize - 1) * (z * (z - 1) - z) + z * z) - log (z * z)) / log (z - 1) << " ";
  //cout << endl;
  //cout << endl;

  for (int i = 0; i < tuples.size (); ++i)
  {
    if (tuples[i].size () > 0)
    {
      cout << i << " ";
      cout << pearson (tuples[i]) << " ";
      cout << endl;
    }
  }
}
