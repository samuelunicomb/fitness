#include "grapha.h"

#include <iostream>
#include <stdexcept>

using namespace std;

// edge state distribution
void grapha::measure_edgestates()
{
  edgestates = map<int, int>{};

  for(int i = 0; i < network.size(); ++i){
    for(int j = 0; j < network[i].size(); ++j){
      if(i < network[i][j].nodeindex) 
        edgestates[network[i][j].edgetype] += 1;
    }
  }
}

void grapha::measure_stubstates()
{
  stubstates = map<int, int>{};

  for(int i = 0; i < network.size(); ++i)
    for(int j = 0; j < network[i].size(); ++j)
      stubstates[network[i][j].edgetype] += 1;
}

void grapha::measure_averagedegree()
{
  top.vz = vector<double>(3, 0);

  for(int i = 0; i < vkmap.size(); ++i){
    int k = 0;
    k += vkmap[i][0];
    k += vkmap[i][1];
    k += vkmap[i][2];

    top.vz[0] += vkmap[i][0];
    top.vz[1] += vkmap[i][1];
    top.vz[2] += vkmap[i][2];
  }

  top.vz[0] /= double(top.netsize);
  top.vz[1] /= double(top.netsize);
  top.vz[2] /= double(top.netsize);
}

void grapha::measure_vkordercount()
{
  vkordercount = vkorderdic;
  for(auto &it : vkordercount) it.second = 0;

  int dummycount = 0;
  vkorder vkodummy{map<int, int>{{0, 0}, {1, 0}, {2, 0}}};

  for(int i = 0; i < vkmap.size(); ++i){
    vkodummy.vk = vkmap[i];
    vkodummy.k = network[i].size();

    if(vkordercount.find(vkodummy) != vkordercount.end()){
      vkordercount[vkodummy] += 1;
      dummycount += 1;
    }
  }

  if(dummycount / double(top.netsize) < 0.99)
    throw runtime_error("grapha::measure_vkordercount");
}
