#include <iostream>

#include "fitness.h"

using namespace std;

void fitness::initialiserun()
{
  gen = mt19937(random_device{}());
  edist = exponential_distribution<double>(1.0);

  memes = map<unsigned long long int, memedata>{};
  screen = vector<unsigned long long int>(N);
  nodeevents = set<event>{};
  nodeeventsdic = vector<event>(N);
  ageevents = set<event>{};
  ageeventsdic = map<unsigned long long int, event>{};

  weps = 1e-4;
  wcount = 10;
  wclasses = vector<double>(wcount + 1);
  double scale = pow(10, log(weps) / log(10) / wcount);
  double wcomp = 1;
  int count = 0;
  for(int i = 0; i <= wcount; ++i){
    wclasses[i] = 1 - wcomp;
    wcomp *= scale;
    cout << i << " " << wclasses[i] << " bins_" << endl;
  }
  wclasses.push_back(1.0);  // maximum wr value
  cout << wcount + 1 << " " << wclasses[wcount + 1] << " bins_" << endl;

  //for(int i = 0; i < wclasses.size(); ++i)
  //  cout << i << " " << wclasses[i] << endl;

  //cout << "========" << endl;
  //for(double wcomp = 1; wcomp > weps / 16; wcomp *= 0.99){
  //  double w = 1 - wcomp;
  //  cout << wcomp << " ";
  //  cout << w << " ";
  //  int i = 0;
  //  while(w > wclasses[i]){
  //    cout << i << " ";
  //    ++i;
  //  }
  //  cout << " : " << i - 1 << " ";
  //  cout << endl;
  //}

  popularities = vector<map<int, int>>(wcount + 1);
  popularitiesb = vector<map<int, int>>(wcount + 1);
  lifetimes = vector<map<int, int>>(wcount + 1);
  lifetimesb = vector<map<int, int>>(wcount + 1);

  popularitydist = map<int, int>{};
  //popularitydistM = map<int, int>{};
  //popularitydistO = map<int, int>{};

  ltscale = 1.0;
  lifetimedist = map<int, int>{};
  //lifetimedistM = map<int, int>{};
  //lifetimedistO = map<int, int>{};
  lifetimepdist = map<int, map<int, int>>{};

  for(int i = 0; i < N; ++i){
    memes[(unsigned long long int)i] = samplememepars(0);
    screen[i] = (unsigned long long int)i;
    nodeeventsdic[i] = sampletimes((unsigned int)i, 0);
    nodeevents.insert(nodeeventsdic[i]);
    ageeventsdic[(unsigned long long int)i] = event{(unsigned long long int)i, Tage};
    ageevents.insert(ageeventsdic[(unsigned long long int)i]);
  }
}
