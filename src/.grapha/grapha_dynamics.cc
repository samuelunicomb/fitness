#include "grapha.h"

#include <iostream>
#include <stdexcept>

using namespace std;

//// pilot scheduling of u and its neighbours
//void grapha::eventschedule(const event &e)
//{
//  eventschedule(e.u, e.t);
//  for(const auto &it : e.sigma)
//    for(const auto &jt : it.second)
//      eventschedule(jt, e.t);
//}
//
//void grapha::eventschedule(const int &u, const double &t)
//{
//  eventstream.erase(eventdic[u]); // erase scheduled event
//
//  set<response> r;
//  inter.sample(vkmap[u], r);      // given state of u, determine its response
//
//  set<event> e;
//  eventneighbours(u, r, e);       // given response of u, sample neighbours to target
//
//  eventinsert(e, t);
//}
//
//void grapha::eventinsert(const set<event> &e, const double &t)
//{
//  // TODO assert(e.size() == 1);
//  if(e.size() == 1){
//    event d = *e.begin();
//    d.t += t;
//    eventstream.insert(d);
//    eventdic[d.u] = d;
//  }
//}
//
//void grapha::eventneighbours(const int &u, const set<response> &r, set<event> &e)
//{
//  e = set<event>{};
//
//  if(r.size() == 1 && (*r.begin()).rate > 1e-12){
//    response rdummy = *r.begin();
//    event edummy{u, map<vector<int>, set<int>>{}, rdummy.dt};
//
//    neighboursample(u, rdummy, edummy.sigma);
//
//    e.insert(edummy);
//  }
//}
//
////update vkmap of nodes affected by an event e
//void grapha::eventwrite(const set<event> &s)
//{
//  if(s.size() == 1){
//    event e = *s.begin();
//
//    for(const auto &it : e.sigma){
//      eventwrite(e.u, it.second, it.first[1]);
//
//      if(it.first[1] == 0)
//        for(auto jt : it.second)
//          eventwrite(jt, set<int>{e.u}, 0);
//
//      if(it.first[1] == 1)
//        for(auto jt : it.second)
//          eventwrite(jt, set<int>{e.u}, 2);
//    }
//  }
//}
//
//// sets all neighbours in the set v to type `newtype`
//void grapha::eventwrite(const int &u, const set<int> &v, const int &newtype)
//{
//  for(auto &it : network[u]){
//    if(v.find(it.nodeindex) != v.end()){
//      if(newtype == 0){ // becomes null edge
//        if(it.edgetype == 1){
//          it.edgetype = 0;
//          vkmap[u][1] -= 1;
//          vkmap[u][newtype] += 1;
//        }else if(it.edgetype == 2){
//          it.edgetype = 0;
//          vkmap[u][2] -= 1;
//          vkmap[u][newtype] += 1;
//        }else{
//          throw runtime_error("grapha:eventwrite() a");
//        }
//      }
//
//      if(newtype == 1){ // becomes out-edge
//        if(it.edgetype == 0){
//          it.edgetype = newtype;
//          vkmap[u][0] -= 1;
//          vkmap[u][newtype] += 1;
//        }else if(it.edgetype == 2){
//          it.edgetype = newtype;
//          vkmap[u][2] -= 1;
//          vkmap[u][newtype] += 1;
//        }else{
//          throw runtime_error("grapha:eventwrite() b");
//        }
//      }
//
//      if(newtype == 2){ // becomes in-edge
//        if(it.edgetype == 0){
//          it.edgetype = newtype;
//          vkmap[u][0] -= 1;
//          vkmap[u][newtype] += 1;
//        }else if(it.edgetype == 1){
//          it.edgetype = newtype;
//          vkmap[u][1] -= 1;
//          vkmap[u][newtype] += 1;
//        }else{
//          throw runtime_error("grapha:eventwrite() c");
//        }
//      }
//    }
//  }
//}
//
//// given a node u and response r, choose neighbours to act upon
//void grapha::neighboursample(const int &u, const response &r, map<vector<int>, set<int>> &v)
//{
//  v = map<vector<int>, set<int>>{};
//
//  for(auto it : r.sigma){
//    int i = it.first[0];
//    int j = it.first[1];
//
//    v[it.first] = set<int>{};
//
//    assert(it.second <= vkmap[u][i]);
//
//    if(it.second == vkmap[u][i]){  // choose all type i edges
//      for(int l = 0; l < network[u].size(); ++l){
//        if(network[u][l].edgetype == i){
//          v[it.first].insert(network[u][l].nodeindex);
//        }
//      }
//    }else if(it.second == 1){     // choose a single type i edge
//      int n = int(uniform(gen) * vkmap[u][i]);
//      int count = 0;       // counts neighbours
//      int counti = 0;      // counts neighbour of type i
//
//      while(counti <= n){  // when you find th nth neighbour of type i, select it
//        if(network[u][count].edgetype == i){
//          if(counti == n) v[it.first].insert(network[u][count].nodeindex);
//          counti += 1;
//        }
//        count += 1;
//      }
//    }
//  }
//
//  int s1 = 0;
//  for(const auto &it : r.sigma) s1 += it.second;
//
//  int s2 = 0;
//  for(const auto &it : v) s2 += it.second.size();
//
//  assert(s1 == s2);
//}
