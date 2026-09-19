#include <iostream>
#include <cassert>
#include <algorithm>

#include "fitness.h"

using namespace std;

void fitness::sanitycheck()
{
  unsigned int abundance = 0;
  for(auto it : memes){
    //assert(it.second.abundance > 0);  // TODO need to uncomment this
    abundance += it.second.abundance;
  }

  assert(G.top.netsize == int(abundance));
  assert(G.top.netsize == int(nodeevents.size()));
  assert(ageevents.size() == ageeventsdic.size());
}


void fitness::strajcheck()
{
  // Constructor of memedatasorted takes meme id, abundance, and fitness wr.
  // Recall that you're sorting by abundance.
  set<memedatasorted> smax;
  for(auto it : memes)
    smax.insert(memedatasorted(it.first, it.second.abundance, it.second.wr));

  set<memedatasorted>::reverse_iterator sit;
  int count = 50;  // TODO this should be 100 or so in big experiments
  cout << t << " ";

  // abundance
  sit = smax.rbegin();
  for(int i = 0; i < count; ++i){
    if(sit != smax.rend()){
      cout << sit->abundance << " ";
      ++sit;
    }else{
      cout << 0 << " "; 
    }
  }

  // meme id
  sit = smax.rbegin();
  for(int i = 0; i < count; ++i){
    if(sit != smax.rend()){
      cout << sit->id << " ";
      ++sit;
    }else{
      cout << 0 << " "; 
    }
  }

  // fitness, wr
  sit = smax.rbegin();
  for(int i = 0; i < count; ++i){
    if(sit != smax.rend()){
      cout << sit->wr << " ";
      ++sit;
    }else{
      cout << 0 << " "; 
    }
  }
  cout << "ab_ ";
  cout << endl;
}


void fitness::print_popularity(map<int, int> dist, int flag)
{
  dist.erase(0);

  int norm = 0;
  for(auto it : dist) norm += it.second;

  map<int, double> popularitycdf;
  double dummy = 0;
  for(auto it : dist){
    popularitycdf[it.first] = dummy / norm;
    dummy += it.second;
  }

  for(auto it : popularitycdf){
    cout << it.first << " ";
    cout << 1 - it.second << " ";
    cout << "flag" << flag << " ";
    cout << endl;
  }
}


void fitness::print_popularity()
{
  popularitydist.erase(0);

  long long int norm = 0;
  for(auto it : popularitydist) norm += it.second;

  map<int, double> popularitycdf;
  double dummy = 0;
  for(auto it : popularitydist){
    popularitycdf[it.first] = dummy / norm;
    dummy += it.second;
  }

  for(auto it : popularitycdf){
    cout << it.first << " ";
    cout << 1 - it.second << " ";
    cout << "pop_ ";
    for(unsigned int i = 0; i < printargs.size(); ++i)
      cout << "arg" << i << " " << printargs[i] << "_ ";
    cout << endl;
  }
}


void fitness::print_lifetime()
{
  lifetimedist.erase(0);

  long long int norm = 0;
  for(auto it : lifetimedist) norm += it.second;

  map<int, double> lifetimecdf;
  double dummy = 0;
  for(auto it : lifetimedist){
    lifetimecdf[it.first] = dummy / norm;
    dummy += it.second;
  }

  for(auto it : lifetimecdf){
    cout << it.first / ltscale << " ";
    cout << 1 - it.second << " ";
    cout << "life_ ";
    for(unsigned int i = 0; i < printargs.size(); ++i)
      cout << "arg" << i << " " << printargs[i] << "_ ";
    cout << endl;
  }
}


void fitness::print_lifetimep()
{
  for(auto it : lifetimepdist){
    double T = it.first / ltscale;
    map<int, int> kdist = it.second;

    double kmean = 0;
    int norm = 0;
    for(auto jt : kdist){
      kmean += jt.first * jt.second;
      norm += jt.second;
    }
    kmean /= norm;

    cout << T << " ";
    cout << kmean << " ";
    cout << "lifep_ ";
    cout << endl;
  }
}


void fitness::print_abundance()
{
  vector<unsigned int> abundance;
  for(auto it : memes)
    abundance.push_back(it.second.abundance);

  sort(abundance.begin(), abundance.end(), greater<unsigned int>());

  unsigned int i = 0;
  cout << "# ";
  cout << Tage << " ";
  while(i < 5 && i < abundance.size()){
    cout << abundance[i] / double(G.top.netsize) << " ";
    ++i;
  }
  for(unsigned int i = 0; i < printargs.size(); ++i)
    cout << "arg" << i << " " << printargs[i] << "_ ";
  cout << endl;
}


void fitness::print_si()
{
  int bins = 100;
  vector<unsigned int> si_wr(bins + 1, 0), si_wb(bins + 1, 0);
  for(int i = 0; i < screen.size(); ++i){
    double wr = memes[screen[i]].wr;
    double wb = memes[screen[i]].wb;

    ++si_wr[int(bins * wr)];
    ++si_wb[int(bins * wb)];
  }

  for(unsigned int i = 0; i < si_wr.size(); ++i){
    cout << i / double(bins) << " ";
    cout << si_wr[i] / double(G.top.netsize) << " ";
    cout << si_wb[i] / double(G.top.netsize) << " ";

    for(unsigned int j = 0; j < printargs.size(); ++j)
      cout << "arg" << j << " " << printargs[j] << "_ ";

    cout << endl;
  }
}


void fitness::print_straj()
{
  int count = 0;
  for(auto it : straj){
    vector<vector<double>> s = it.second.rho;
    int w = it.second.w;
    for(int i = 0; i < s.size(); ++i){
      cout << s[i][0] << " ";  // t
      cout << s[i][1] << " ";  // s(t)
      cout << w << " ";
      cout << count << " ";  // meme id
      for(unsigned int j = 0; j < printargs.size(); ++j)
        cout << "arg" << j << " " << printargs[j] << "_ ";
      cout << endl;
    }
    ++count;
  }
}
