#include "graph.h"

#include <iostream>
#include <algorithm>
#include <cmath>
#include <random>

#include "utilitystructures.h"

using namespace std;

/* builds a single-layer network */

static set<set<int>> alledges;

// zi reduntant here in this version
// should input a degree distribution structure
vector<stub> graph::build_stubset(int edgetype, double zi)
{
  vector<int> kset;

  // need multiplex, and directed versions of these, currently they use total z, not by layer
  if(top.degreedist == "regular") top.sampleregular(top.netsize, kset);
  if(top.degreedist == "poisson") top.samplepoisson(top.netsize, kset);
  if(top.degreedist == "powerlaw") top.samplepowerlaw(top.netsize, kset);
  if(top.degreedist == "lognormal") top.samplelognormal(top.netsize, kset);
  if(top.degreedist == "exponential") top.sampleexponential(top.netsize, kset);
  if(top.degreedist == "poissoncut") top.samplepoissoncut(top.netsize, kset);

  vector<stub> stubset;
  for(int i = 0; i != kset.size(); ++i)
    for(int j = 0; j != kset[i]; ++j)
      stubset.push_back(stub{i, edgetype});

  shuffle(begin(stubset), end(stubset), mt19937(random_device{} ()));

  if(stubset.size() % 2 == 1) stubset.pop_back();

  return stubset;
}

/* allows for different in and out degree distribution */
vector<stub> graph::build_stubset(string degreedist, int edgetype, double zi)
{
  vector<int> kset;

  if(degreedist == "regular") top.sampleregular(top.netsize, kset);
  if(degreedist == "poisson") top.samplepoisson(top.netsize, kset);
  if(degreedist == "powerlaw") top.samplepowerlaw(top.netsize, kset);
  if(degreedist == "lognormal") top.samplelognormal(top.netsize, kset);
  if(degreedist == "exponential") top.sampleexponential(top.netsize, kset);

  vector<stub> stubset;

  for(int i = 0; i != kset.size(); ++i){
    for(int j = 0; j != kset[i]; ++j){
      stubset.push_back(stub{i, edgetype});
    }
  }
  shuffle(begin(stubset), end(stubset), mt19937(random_device{} ()));

  if(stubset.size() % 2 == 1) stubset.pop_back();

  return stubset;
}

// wires stub pairs
void graph::wire_pairs(vector<stub> &stubset)
{
  top.m = 0;
  for(unsigned int i = 0; i != stubset.size(); i += 2){
    int u = stubset[i].nodeindex;
    int v = stubset[i + 1].nodeindex;

    bool doubleedge = false;
    for(int j = 0; j < network[u].size(); ++j){
      if(network[u][j].nodeindex == v)
        doubleedge = true;
    }

    if(u != v && !doubleedge){
      network[stubset[i].nodeindex].push_back(stubset[i + 1]);
      network[stubset[i + 1].nodeindex].push_back(stubset[i]);
      top.m += 1;
    }
  }
}

// TODO should be safe to delete, the above is much faster
//void graph::wire_pairs(vector<stub> &stubset)
//{
//  alledges = set<set<int>>{};
//  for(unsigned int i = 0; i != stubset.size(); i += 2){
//    int u = stubset[i].nodeindex;
//    int v = stubset[i + 1].nodeindex;
//
//    if(u != v && alledges.find(set<int>{u, v}) == alledges.end()){
//      network[stubset[i].nodeindex].push_back(stubset[i + 1]);
//      network[stubset[i + 1].nodeindex].push_back(stubset[i]);
//
//      alledges.insert(set<int>{u, v});
//    }
//  }
//}

void graph::wire_directed(vector<stub> &stubseto, vector<stub> &stubseti)
{
  for(unsigned int i = 0; i != stubseto.size(); ++i){
    if(stubseti.size() > i){
      int u = stubseto[i].nodeindex;
      int v = stubseti[i].nodeindex;

      if(u != v && alledges.find(set<int>{u, v}) == alledges.end()){
        network[stubseto[i].nodeindex].push_back(stub{stubseti[i].nodeindex, 0});
        network[stubseti[i].nodeindex].push_back(stub{stubseto[i].nodeindex, 1});

        alledges.insert(set<int>{u, v});
      }
    }
  }
}

void graph::wire_triples(vector<stub> &stubset)
{
  for(unsigned int i = 0; i != stubset.size(); i += 3){
    int u = stubset[i].nodeindex;
    int v = stubset[i + 1].nodeindex;
    int w = stubset[i + 2].nodeindex;

    set<int> s1, s2, s3;
    s1.insert(u); s2.insert(u); s3.insert(v);
    s1.insert(v); s2.insert(w); s3.insert(w);

    if(u != v && alledges.find(s1) == alledges.end()){
      network[stubset[i].nodeindex].push_back(stubset[i + 1]);
      network[stubset[i + 1].nodeindex].push_back(stubset[i]);
      alledges.insert(s1);
    }

    if(u != w && alledges.find(s2) == alledges.end()){
      network[stubset[i].nodeindex].push_back(stubset[i + 2]);
      network[stubset[i + 2].nodeindex].push_back(stubset[i]);
      alledges.insert(s2);
    }

    if(v != w && alledges.find(s3) == alledges.end()){
      network[stubset[i + 1].nodeindex].push_back(stubset[i + 2]);
      network[stubset[i + 2].nodeindex].push_back(stubset[i + 1]);
      alledges.insert(s3);
    }
  }
}

pair<vector<stub>, vector<stub>> graph::triangulate_stubset(vector<stub> &stubset)
{
  vector<stub> p_stubset, t_stubset, dummy;
  dummy = stubset;
  sort(dummy.begin(), dummy.end());

  int current = 0;
  int count = 0;
  int i = 0;

  while(i < dummy.size()){
    if(dummy[i].nodeindex != current){
      int p = count / 2;
      if(count % 2 == 1) p =(count - 1) / 2; 

      for(int j = 0; j < p; ++j){
        double misc_beta = 0.5;
        cout << "ERORRRRRRRRRRRRRRR this needs massive updating\n";
        if(rand() / double(RAND_MAX) < (1 - misc_beta)){
          t_stubset.push_back(stub{current, 0});
        }else{
          p_stubset.push_back(stub{current, 0});
          p_stubset.push_back(stub{current, 0});
        }
      }

      if(count % 2 == 1) p_stubset.push_back(stub{current, 0});

      current = dummy[i].nodeindex;
      count = 0;
    }else{
      i += 1;
      count += 1;
    }
  }

  shuffle(begin(p_stubset), end(p_stubset), mt19937(random_device{}()));
  while(p_stubset.size() % 2 != 0) p_stubset.pop_back();
  shuffle(begin(t_stubset), end(t_stubset), mt19937(random_device{}()));
  while(t_stubset.size() % 3 != 0) t_stubset.pop_back();

  return make_pair(p_stubset, t_stubset);
}
