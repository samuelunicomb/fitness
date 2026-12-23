#include <iostream>

#include "fitness.h"

using namespace std;

void fitness::initialiserun()
{
  gen = mt19937(random_device{}());
  edist = exponential_distribution<double>(1.0);
  udist = uniform_real_distribution<double>(0, 1);

  memes = map<unsigned int, memedata>{};
  screen = vector<unsigned int>(N);
  nodeevents = set<event>{};
  nodeeventsdic = vector<event>(N);
  ageevents = set<event>{};
  ageeventsdic = map<unsigned int, event>{};

  int wcount = 18;
  double weps = 1e-6;
  wrdist.bins(wcount, weps);
  popularities = vector<map<unsigned long int, unsigned long int>>(wcount + 1);
  lifetimes = vector<map<unsigned long int, unsigned long int>>(wcount + 1);
  ltscale = 1.0;

  for(unsigned int i = 0; i < N; ++i){
    memes[i] = samplememepars(0);
    screen[i] = i;
    nodeeventsdic[i] = sampletimes(i, 0);
    nodeevents.insert(nodeeventsdic[i]);
    ageeventsdic[i] = event{i, Tage};
    ageevents.insert(ageeventsdic[i]);
  }
  availablememeids = set<unsigned int>{};

  bot = vector<int>(N, 0);
  for(unsigned int i = 0; i < N; ++i){
    if(udist(gen) < wrp)
      bot[i] = 1;
  }

  scount = 100;
  snorm = 0;
  sdist = vector<double>(scount, 0);
  sdistlog = vector<double>(wcount + 1, 0);
}
