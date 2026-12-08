#ifndef FITNESS_H_
#define FITNESS_H_

#include <random>

#include "dist.h"
#include "memedata.h"
#include "graphdir.h"

//template <Dist D>
class distribution
{
  public:
    distribution(){}

    distribution(distdelta d){
      gen = mt19937(random_device{}());
      dist = Dist::delta;
      ddist = d.val;
      dpar = d.val;
    }

    distribution(distuniform d){
      gen = mt19937(random_device{}());
      dist = Dist::uniform;
      udist = uniform_real_distribution<double>(d.lo, d.hi);
      upar1 = d.lo;
      upar2 = d.hi;
    }

    distribution(distbeta d){
      gen = mt19937(random_device{}());
      dist = Dist::beta;
      gdista = gamma_distribution<double>(d.alpha, 1);
      gdistb = gamma_distribution<double>(d.beta, 1);
      bpar1 = d.alpha;
      bpar2 = d.beta;
    }

    distribution(distlognormal d){
      gen = mt19937(random_device{}());
      dist = Dist::lognormal;
      double lnmean = d.mean;
      double lnsdv = d.sdv;
      double nmean = log(lnmean * lnmean / sqrt(lnmean * lnmean + lnsdv * lnsdv));
      double nsdv = sqrt(log(1 + lnsdv * lnsdv / (lnmean * lnmean)));
      ldist = lognormal_distribution<double>(nmean, nsdv);
      lpar1 = d.mean;
      lpar2 = d.sdv;
    }

    //double sample(){
    //  if constexpr(D == Dist::delta){
    //    return ddist;
    //  }else if constexpr(D == Dist::uniform){
    //    return udist(gen);
    //  }else if constexpr(D == Dist::beta){
    //    double x = gdista(gen);
    //    double y = gdistb(gen);
    //    return x / (x + y);
    //  }else if constexpr(D == Dist::lognormal){
    //    return ldist(gen);
    //  }
    //}

    double sample(){
      switch(dist){
        case(Dist::delta):
          return ddist; 

        case(Dist::uniform):
          return udist(gen);

        case(Dist::beta):
          x = gdista(gen); 
          y = gdistb(gen); 
          return x / (x + y);

        case(Dist::lognormal):
          return ldist(gen);
      }
    }

    vector<double> pars(){
      switch(dist){
        case(Dist::delta):
          return vector<double>{dpar}; 

        case(Dist::uniform):
          return vector<double>{upar1, upar2}; 

        case(Dist::beta):
          return vector<double>{bpar1, bpar2}; 

        case(Dist::lognormal):
          return vector<double>{lpar1, lpar2}; 
      }
    }

    Dist dist;

    double dpar, upar1, upar2, bpar1, bpar2, lpar1, lpar2; // parameters

    mt19937 gen;
    double ddist, x, y;
    exponential_distribution<double> edist;
    uniform_real_distribution<double> udist;
    gamma_distribution<double> gdista, gdistb;
    lognormal_distribution<double> ldist;
};


struct trajectory
{
  int w;
  vector<vector<double>> rho;
};


class fitness
{
  public:
    fitness(){};

    graphdir G;
    unsigned int N;  // network size
		double T, Tage;  // global runtime, and meme age at measurement
    vector<int> bot; // indicates whether nodes are bots

		unsigned int u, uage, type;  // gillespie event node index and type
		double t, tage;  // gillespie event times
		unsigned long long int count;  // gillespie counter

    distribution wrdist, wpdist, wbdist;  // distributions of rates wr, wp and wb
    int Mdiscrete;  // number of discretisation classes
    double wrp, wrc; // bernouilli variables for wr distribution

    map<unsigned long long int, memedata> memes;
    set<event> nodeevents, ageevents;
    vector<event> nodeeventsdic;
		map<unsigned long long int, event> ageeventsdic;
    vector<unsigned long long int> screen;
    map<unsigned int, trajectory> straj;  // s(t) trajectories for dominant memes

    mt19937 gen;
    exponential_distribution<double> edist;
    uniform_real_distribution<double> udist;

    double dtp, dtr, dt;
    unsigned int typetmp;

    void initialiserun();
    void initialisedists();

    void memebirth(int);
    void memedeath(int);
    void schedule_nodeevent(int);
    void gillespie();

    void gillespie_urn();
    void sanitycheck();
    void strajcheck();

    memedata samplememepars(const double&);
    memedata samplememepars(const double&, const int&);
    event sampletimes(const unsigned int &, const double &);

    double weps;  // sets fittest memes that get a popularity dist, w > 1 - eps
    int wcount;  // sets number of sets of fitness that get a popularity dist
    vector<double> wclasses;
    vector<map<int, int>> popularities, lifetimes;  // vectors of size wcount
    vector<double> sdist, sdistlog;  // has dimension scount and wcount + 1
    int scount, snorm;

		map<int, int> popularitydist;  // popularity distribution at Tage

    double ltscale;  // scaling coefficient for lifetime measurement
		map<int, int> lifetimedist;  // lifetime distribution
		map<int, map<int, int>> lifetimepdist;  // popularity distribution at lifetime

		vector<int> printargs;  // integer flags for printing

    void print_popularities();
    void print_lifetimes();
    void print_lifetimep();
    void print_abundance();
    void print_si();
    void print_straj();
    void print_sdists();
};
#endif
