#include "grapha.h"

#include <iostream>
#include <string>
#include <cassert>

/*

there's nothing here to ensure that objects are constructed with netsize?

*/
grapha::grapha(topology t, int c)
{
  top = t;
  top.netsize = c;

  build_monoplex();
}

// total hack, fix
grapha::grapha(topology t)
{
  assert(t.degreedist == "trilattice");

  top = t;
  top.netsize = t.trilattice.lwidth * t.trilattice.lheight;

  build_trilattice();
}

// total hack, fix
grapha::grapha(topology t, int c, int d)
{
  assert(t.degreedist == "sbm");

  top = t;
  top.netsize = c;

  build_sbm();
}

grapha::grapha(string s)
{
  networkname = s;

  build_readfile();
}
