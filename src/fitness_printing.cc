#include <iostream>
#include <cassert>
#include <algorithm>

#include "fitness.h"

using namespace std;

void fitness::sanitycheck()
{
  unsigned int abundance = 0;
  for(auto it : memes){
    assert(it.second.abundance > 0);
    abundance += it.second.abundance;
  }

  assert(G.top.netsize == (unsigned int)(abundance));
  assert(G.top.netsize == (unsigned int)(nodeevents.size()));
  assert(ageevents.size() == ageeventsdic.size());

  // add to abundance statistics
  for(auto it : memes){
    // FIXME currently assumes largest wr value is 1
    sdist[int(scount * it.second.wr)] += it.second.abundance / double(N);

    int i = 0;
    while(it.second.wr > wrdist.classes[i]){
      sdistlog[i] += it.second.abundance / double(N);
      ++i;
    }
  }
  ++snorm;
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

  // TODO print mean abundance! why not?!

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


void fitness::print_popularities()
{
  // cumulative popularities
  for(unsigned int i = 0; i < popularities.size(); ++i){
    map<unsigned long int, unsigned long int> kdist = popularities[i];

    kdist.erase(0);  // due to initial configuration

    unsigned long int norm = 0;
    double mean = 0;
    for(auto it : kdist){
      norm += it.second;
      mean += it.first * it.second;
    }
    mean /= norm;
    cout << mean << " popmean_" << i << "_" << endl;

    map<unsigned long int, double> cdf;
    double dummy = 0;
    for(auto it : kdist){
      cdf[it.first] = dummy / norm;
      dummy += it.second;
    }

    for(auto it : cdf)
      cout << it.first << " " << 1 - it.second << " pop_" << i << "_\n";
  }
}


void fitness::print_lifetimes()
{
  // cumulative lifetimes
  for(unsigned int i = 0; i < lifetimes.size(); ++i){
    map<unsigned long int, unsigned long int> tdist = lifetimes[i];

    tdist.erase(0);

    unsigned long int norm = 0;
    double mean = 0;
    for(auto it : tdist){
      norm += it.second;
      mean += it.first * it.second;
    }
    mean /= norm;
    cout << mean << " lifemean_" << i << "_" << endl;

    map<unsigned long int, double> cdf;
    double dummy = 0;
    for(auto it : tdist){
      cdf[it.first] = dummy / norm;
      dummy += it.second;
    }

    for(auto it : cdf)
      cout << it.first / ltscale << " " << 1 - it.second << " life_" << i << "_\n";
  }
}


void fitness::print_straj()
{
  int count = 0;
  for(auto it : straj){
    vector<vector<double>> s = it.second.rho;
    int w = it.second.w;
    for(unsigned int i = 0; i < s.size(); ++i){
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


void fitness::print_sdists()
{
  for(unsigned int i = 0; i < sdist.size(); ++i){
    cout << i / double(scount) << " ";
    cout << sdist[i] / snorm << " ";
    cout << "sdist_ ";
    cout << endl;
  }

  for(unsigned int i = 0; i < wrdist.classes.size(); ++i){
    cout << wrdist.classes[i] << " ";
    cout << sdistlog[i] / snorm << " ";
    cout << "sdistlog_ ";
    cout << endl;
  }
}
