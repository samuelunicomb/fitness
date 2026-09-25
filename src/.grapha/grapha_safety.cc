#include "grapha.h"

#include <stdexcept>

using namespace std;

/*

verifies directed edge balance of u with its neighbours {v}

also verifies that vkmap[u] is correct

*/
void grapha::check_edgebalance(const int &u)
{
  map<int, int> vkcheck{{0, 0}, {1, 0}, {2, 0}};
  bool b = true;

  for(const auto &it : network[u]) {
    int v = it.nodeindex;
    vkcheck[it.edgetype] += 1;

    bool c = false;
    for(const auto jt : network[v]) {
      if(jt.nodeindex == u) {
        if(it.edgetype == 0)
          if(jt.edgetype == 0)
            c = true;

        if(it.edgetype == 1)
          if(jt.edgetype == 2)
            c = true;

        if(it.edgetype == 2)
          if(jt.edgetype == 1)
            c = true;
      }
    }
    if(!c) b = false;
  }

  if(vkmap[u] != vkcheck) b = false;

  if(!b) throw out_of_range("grapha edgestates unbalanced\n");
}
