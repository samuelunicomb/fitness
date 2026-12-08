#include <iostream>

#include "fitness.h"

using namespace std;

void fitness::initialiserun()
{
  gen = mt19937(random_device{}());
  edist = exponential_distribution<double>(1.0);
  udist = uniform_real_distribution<double>(0, 1);

  memes = map<unsigned long long int, memedata>{};
  screen = vector<unsigned long long int>(N);
  nodeevents = set<event>{};
  nodeeventsdic = vector<event>(N);
  ageevents = set<event>{};
  ageeventsdic = map<unsigned long long int, event>{};

  weps = 1e-6;
  wcount = 18;
  wclasses = vector<double>(wcount + 1);
  double scale = pow(10, log(weps) / log(10) / wcount);
  double wcomp = 1;
  int count = 0;
  double beta = (wrdist.pars())[1];
  for(int i = 0; i <= wcount; ++i){
    //wclasses[i] = 1 - wcomp;
    wclasses[i] = 1 - pow(wcomp, 1 / beta);
    printf("%d %.8f %.8f bins_\n", i, 1 - wcomp, 1 - pow(wcomp, 1 / beta));
    wcomp *= scale;
  }
  wclasses.push_back(1.0);  // maximum wr value
  printf("%d %.8f %.8f bins_\n", wcount + 1, 1.0, 1.0);
  assert(wclasses[wcount + 1] == 1);
  fflush(stdout);

  popularities = vector<map<int, int>>(wcount + 1);
  lifetimes = vector<map<int, int>>(wcount + 1);

  popularitydist = map<int, int>{};

  ltscale = 1.0;
  lifetimedist = map<int, int>{};
  lifetimepdist = map<int, map<int, int>>{};

  for(int i = 0; i < N; ++i){
    memes[(unsigned long long int)i] = samplememepars(0);
    screen[i] = (unsigned long long int)i;
    nodeeventsdic[i] = sampletimes((unsigned int)i, 0);
    nodeevents.insert(nodeeventsdic[i]);
    ageeventsdic[(unsigned long long int)i] = event{(unsigned long long int)i, Tage};
    ageevents.insert(ageeventsdic[(unsigned long long int)i]);
  }

  bot = vector<int>(N, 0);
  for(int i = 0; i < N; ++i){
    if(udist(gen) < wrp)
      bot[i] = 1;
  }

  scount = 100;
  snorm = 0;
  sdist = vector<double>(scount, 0);
  sdistlog = vector<double>(wcount + 1, 0);
}
