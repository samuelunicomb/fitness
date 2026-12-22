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

  // add to abundance statistics
  for(auto it : memes){
    // assumes largest wr value is 1
    sdist[int(scount * it.second.wr)] += it.second.abundance / double(N);

    int i = 0;
    while(it.second.wr > wrdist.classes[i]){
      //cout << i << " " << sdistlog.size() << endl;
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
  for(int i = 0; i < popularities.size(); ++i){
    map<int, int> kdist = popularities[i];

    kdist.erase(0);  // due to initial configuration

    long long int norm = 0;
    double mean = 0;
    for(auto it : kdist){
      norm += it.second;
      mean += it.first * it.second;
    }
    mean /= norm;

    map<int, double> kcdf;
    double dummy = 0;
    for(auto it : kdist){
      kcdf[it.first] = dummy / norm;
      dummy += it.second;
    }

    cout << mean << " popmean_" << i << "_" << endl;

    for(auto it : kcdf)
      cout << it.first << " " << 1 - it.second << " pop_" << i << "_\n";
  }

  //// binned popularities
  //for(int i = 0; i < popularitiesb.size(); ++i){
  //  map<int, int> kdist = popularitiesb[i];

  //  kdist.erase(0);  // due to initial configuration

  //  long long int norm = 0;
  //  double mean = 0;
  //  for(auto it : kdist){
  //    norm += it.second;
  //    mean += it.first * it.second;
  //  }
  //  mean /= norm;

  //  map<int, double> kcdf;
  //  double dummy = 0;
  //  for(auto it : kdist){
  //    kcdf[it.first] = dummy / norm;
  //    dummy += it.second;
  //  }

  //  cout << mean << " popmeanb_" << i << "_" << endl;

  //  for(auto it : kcdf)
  //    cout << it.first << " " << 1 - it.second << " popb_" << i << "_\n";
  //}
}


//void fitness::print_popularity()
//{
//  popularitydist.erase(0);
//
//  long long int norm = 0;
//  double mean = 0;
//  for(auto it : popularitydist){
//    norm += it.second;
//    mean += it.first * it.second;
//  }
//  mean /= norm;
//
//  map<int, double> popularitycdf;
//  double dummy = 0;
//  for(auto it : popularitydist){
//    popularitycdf[it.first] = dummy / norm;
//    dummy += it.second;
//  }
//
//  cout << mean << " popmean_" << endl;
//
//  for(auto it : popularitycdf){
//    cout << it.first << " ";
//    cout << 1 - it.second << " ";
//    cout << "pop_ ";
//    for(unsigned int i = 0; i < printargs.size(); ++i)
//      cout << "arg" << i << " " << printargs[i] << "_ ";
//    cout << endl;
//  }
//}


void fitness::print_lifetimes()
{
  // cumulative lifetimes
  for(int i = 0; i < lifetimes.size(); ++i){
    map<int, int> tdist = lifetimes[i];

    tdist.erase(0);

    long long int norm = 0;
    double mean = 0;
    for(auto it : tdist){
      norm += it.second;
      mean += it.first * it.second;
    }
    mean /= norm;

    map<int, double> tcdf;
    double dummy = 0;
    for(auto it : tdist){
      tcdf[it.first] = dummy / norm;
      dummy += it.second;
    }

    cout << mean << " lifemean_" << i << "_" << endl;

    for(auto it : tcdf)
      cout << it.first / ltscale << " " << 1 - it.second << " life_" << i << "_\n";
  }

  //// binned lifetimes
  //for(int i = 0; i < lifetimesb.size(); ++i){
  //  map<int, int> tdist = lifetimesb[i];

  //  tdist.erase(0);

  //  long long int norm = 0;
  //  double mean = 0;
  //  for(auto it : tdist){
  //    norm += it.second;
  //    mean += it.first * it.second;
  //  }
  //  mean /= norm;

  //  map<int, double> tcdf;
  //  double dummy = 0;
  //  for(auto it : tdist){
  //    tcdf[it.first] = dummy / norm;
  //    dummy += it.second;
  //  }

  //  cout << mean << " lifemeanb_" << i << "_" << endl;

  //  for(auto it : tcdf)
  //    cout << it.first / ltscale << " " << 1 - it.second << " lifeb_" << i << "_\n";
  //}
}


//void fitness::print_lifetime()
//{
//  lifetimedist.erase(0);
//
//  long long int norm = 0;
//  double mean = 0;
//  for(auto it : lifetimedist){
//    norm += it.second;
//    mean += it.first * it.second;
//  }
//  mean /= norm; // TODO check if norm > 0
//
//  map<int, double> lifetimecdf;
//  double dummy = 0;
//  for(auto it : lifetimedist){
//    lifetimecdf[it.first] = dummy / norm;
//    dummy += it.second;
//  }
//
//  cout << mean << " lifemean_" << endl;
//
//  for(auto it : lifetimecdf){
//    cout << it.first / ltscale << " ";
//    cout << 1 - it.second << " ";
//    cout << "life_ ";
//    for(unsigned int i = 0; i < printargs.size(); ++i)
//      cout << "arg" << i << " " << printargs[i] << "_ ";
//    cout << endl;
//  }
//}


//void fitness::print_lifetimeO()
//{
//  lifetimedistO.erase(0);
//
//  long long int norm = 0;
//  double mean = 0;
//  for(auto it : lifetimedistO){
//    norm += it.second;
//    mean += it.first * it.second;
//  }
//  mean /= norm;
//
//  map<int, double> lifetimecdf;
//  double dummy = 0;
//  for(auto it : lifetimedistO){
//    lifetimecdf[it.first] = dummy / norm;
//    dummy += it.second;
//  }
//
//  cout << mean << " lifeOmean_" << endl;
//
//  for(auto it : lifetimecdf){
//    cout << it.first / ltscale << " ";
//    cout << 1 - it.second << " ";
//    cout << "lifeO_ ";
//    for(unsigned int i = 0; i < printargs.size(); ++i)
//      cout << "arg" << i << " " << printargs[i] << "_ ";
//    cout << endl;
//  }
//}
//
//
//void fitness::print_lifetimeM()
//{
//  lifetimedistM.erase(0);
//
//  long long int norm = 0;
//  double mean = 0;
//  for(auto it : lifetimedistM){
//    norm += it.second;
//    mean += it.first * it.second;
//  }
//  mean /= norm;
//
//  map<int, double> lifetimecdf;
//  double dummy = 0;
//  for(auto it : lifetimedistM){
//    lifetimecdf[it.first] = dummy / norm;
//    dummy += it.second;
//  }
//
//  cout << mean << " lifeMmean_" << endl;
//
//  for(auto it : lifetimecdf){
//    cout << it.first / ltscale << " ";
//    cout << 1 - it.second << " ";
//    cout << "lifeM_ ";
//    for(unsigned int i = 0; i < printargs.size(); ++i)
//      cout << "arg" << i << " " << printargs[i] << "_ ";
//    cout << endl;
//  }
//}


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
