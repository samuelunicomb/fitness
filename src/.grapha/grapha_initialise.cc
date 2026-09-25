#include "grapha.h"

#include <iostream>
#include <algorithm>

//#include "configa.h"

using namespace std;

//void grapha::initialise_pilot()
//{
//  initialise_eventstructs();
//  initialise_random();
//  initialise_null();
//  initialise_vkmap();
//  initialise_seed();              // selects edges to write directly to graph
//  initialise_eventdic();          // initialise a dummy event dictionary
//  initialise_eventstream();       // given configurations, determine future activity
//  //initialise_vkorderdic();        // counts configuration with histogram, filling vkorderdic
//}
//
//void grapha::initialise_eventstructs()
//{
//  eventstream = multiset<event>{};
//  eventdic = map<int, event>{};
//}
//
//void grapha::initialise_random()
//{
//  gen = mt19937(random_device{} ());
//  uniform = uniform_real_distribution<double>(0, 1);
//  exponential = exponential_distribution<double>(1);
//
//  inter.gen = mt19937(random_device{} ());
//  inter.uniform = uniform_real_distribution<double>(0, 1);
//  inter.exponential = exponential_distribution<double>(1);
//}
//
//void grapha::initialise_null() // set all edges to type 0
//{
//  state = vector<int>(top.netsize, 0);
//
//  for(int u = 0; u < network.size(); ++u)
//    for(int j = 0; j < network[u].size(); ++j)
//      network[u][j].edgetype = 0;
//}
//
//void grapha::initialise_vkmap() // sets vkmap for each node
//{
//  map<int, int> dummy{{0, 0}, {1, 0}, {2, 0}}; 
//  vkmap = vector<map<int, int>> (top.netsize, dummy);
//
//  for(int i = 0; i < network.size(); ++i)
//    for(int j = 0; j < network[i].size(); ++j)
//      vkmap[i][network[i][j].edgetype] += 1;
//}
//
//void grapha::initialise_seed() // seeds broadcast, write directly to network
//{
//  switch(inter.model){
//    case(interaction::watts):
//      seedbroadcast();
//      break;
//    case(interaction::si):
//      //seedbroadcast();
//      seedindependent();
//      // FIXME need to make more robust
//      break;
//    default:
//      seedindependent();
//  }
//}
//
//void grapha::seedbroadcast() // broadcast type seed
//{
//  for(int u = 0; u < network.size(); ++u){
//    if(uniform(gen) < inter.seedsize){
//      map<vector<int>, set<int>> sigma{{vector<int>{0, 1}, set<int>{}}};
//      for(const auto &it : network[u]){
//        if(it.edgetype == 0) 
//          sigma[vector<int>{0, 1}].insert(it.nodeindex);
//      }
//      set<event> s{event{u, sigma, 0}};
//      eventwrite(s);
//    }
//  }
//}
//
////void grapha::seedindependent() // edge-independent seed
////{
////  vector<vector<int>> edgelist; 
////  for(int u = 0; u < network.size(); ++u){
////    for(const auto &it : network[u]){
////      edgelist.push_back(vector<int>{u, it.nodeindex});
////    }
////  }
////  shuffle(edgelist.begin(), edgelist.end(), mt19937(random_device{}()));
////
////  int seedcount = int(inter.seedsize * edgelist.size());
////  int i = 0;
////  while(i < seedcount){
////
////    int u = edgelist[i][0];
////    int v = edgelist[i][1];
////
////    map<vector<int>, set<int>> sigma{{vector<int>{0, 1}, set<int>{v}}};
////
////    set<event> s{event{u, sigma, 0}};
////
////    eventwrite(s);
////    i += 1;
////  }
////}
//
//// avoids generating entire edgelist, unlike the above routine
//void grapha::seedindependent() // edge-independent seed
//{
//  // treat inter.seedsize as taret seed out-degree
//  int seedcount = int(0.5 * inter.seedsize * top.netsize);
//
//  double p = seedcount / double(top.m);
//
//  set<vector<int>> seededges;
//  for(int u = 0; u < network.size(); ++u){
//    for(const auto &it : network[u]){
//      if(uniform(gen) < p)
//        seededges.insert(vector<int>{u, it.nodeindex});
//    }
//  }
//
//  for(const auto &it : seededges){
//    int u = it[0];
//    int v = it[1];
//    map<vector<int>, set<int>> sigma{{vector<int>{0, 1}, set<int>{v}}};
//    set<event> s{event{u, sigma, 0}};
//    eventwrite(s);
//  }
//}
//
//void grapha::initialise_eventdic() // schedule event for each node
//{
//  for(int i = 0; i < top.netsize; ++i) 
//    eventdic[i] = event{i, map<vector<int>, set<int>>{}, 1e8};
//    //eventdic[i] = event{i, set<int>{}, -2, 1e8};
//}
//
//void grapha::initialise_eventstream() // schedule event for each node
//{
//  for(int i = 0; i < top.netsize; ++i) eventschedule(i, 0.0);
//}
//
//void grapha::initialise_vkorderdic()
//{
//  vkorderdic = map<vkorder, int>{};
//
//  if(top.degreedist == "regular"){
//    configa C(topology{pkregular{top.regular.k}});
//    vkorderdic = C.vkorderdic;
//  }
//
//  if(top.degreedist == "poissoncut"){
//    configa C(topology{pkpoissoncut{top.poissoncut.z, top.poissoncut.kmax}});
//    vkorderdic = C.vkorderdic;
//  }
//}
