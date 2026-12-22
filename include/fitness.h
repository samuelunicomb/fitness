#ifndef FITNESS_H_
#define FITNESS_H_

#include <random>
#include <limits>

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

    distribution(distbetanorm d){
      gen = mt19937(random_device{}());
      dist = Dist::betanorm;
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
      lpar3 = nmean;
      lpar4 = nsdv;
    }

    distribution(distexponential d){
      gen = mt19937(random_device{}());
      dist = Dist::exponential;
      edist = exponential_distribution<double>(1 / d.mean);
      epar1 = d.mean;
    }

    double sample(){
      switch(dist){
        case(Dist::delta):
          return ddist; 

        case(Dist::uniform):
          return udist(gen);

        case(Dist::beta):
          x = gdista(gen); y = gdistb(gen); 
          return x / (x + y);

        case(Dist::betanorm):
          x = gdista(gen); y = gdistb(gen); 
          return bpar2 * x / (x + y);

        case(Dist::lognormal):
          return ldist(gen);

        case(Dist::exponential):
          return edist(gen);
      }
    }

    // Returns distribution parameters, might be redundant now that
    // you've introduced the bins() function below.
    vector<double> pars(){
      switch(dist){
        case(Dist::delta):
          return vector<double>{dpar}; 

        case(Dist::uniform):
          return vector<double>{upar1, upar2}; 

        case(Dist::beta):
          return vector<double>{bpar1, bpar2}; 

        case(Dist::betanorm):
          return vector<double>{bpar1, bpar2}; 

        case(Dist::lognormal):
          return vector<double>{lpar1, lpar2}; 

        case(Dist::exponential):
          return vector<double>{epar1}; 
      }
    }

    // Inverts the ccdf count times, counting ccdf down from 1 to eps.
    void bins(int count, double eps){
      classes = vector<double>(count + 1);

      double scale = pow(10, log(eps) / log(10) / count);
      double ccdf = 1;
      for(int i = 0; i <= count; ++i){
        double w = 1;
        switch(dist){
          case(Dist::delta):
            // TODO throw error
            break;

          case(Dist::uniform):
            // TODO return inverse
            break;

          case(Dist::beta):
            w = 1 - pow(ccdf, 1 / bpar2);
            break;

          case(Dist::betanorm):
            w = (1 + bpar2) * (1 - pow(ccdf, 1 / bpar2));
            break;

          case(Dist::exponential):
            w = (-epar1) * log(ccdf);
            break;

          case(Dist::lognormal):
            double wlo = 0;
            double whi = 1e4;
            w = (wlo + whi) / 2;
            while(whi - wlo > 1e-8){
              w = (wlo + whi) / 2;
              double ccdftmp = 0.5 - 0.5 * erf((log(w) - lpar3) / (sqrt(2) * lpar4));
              if(ccdftmp > ccdf)
                wlo = w;
              else
                whi = w;
            }
            break;
        }
        classes[i] = w;
        printf("%d %.10f %.10f bins_\n", i, ccdf, classes[i]);
        fflush(stdout);
        ccdf *= scale;
      }
      classes.push_back(numeric_limits<double>::infinity());
    }

    Dist dist;

    // distribution parameters
    double dpar, upar1, upar2, bpar1, bpar2, lpar1, lpar2, lpar3, lpar4, epar1; 
    vector<double> classes;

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
		unsigned long long int count;  // gillespie counter, will overflow but harmlessly

    distribution wrdist, wpdist, wbdist;  // distributions of rates wr, wp and wb
    int Mdiscrete;  // number of discretisation classes
    double wrp, wrc; // bernouilli variables for wr distribution

    map<unsigned int, memedata> memes;
    set<event> nodeevents, ageevents;
    vector<event> nodeeventsdic;
		map<unsigned int, event> ageeventsdic;
    vector<unsigned int> screen;
    map<unsigned int, trajectory> straj;  // s(t) trajectories for dominant memes
    set<unsigned int> availablememeids;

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

    // TODO doing all this in fitness.h bins() function
    //double weps;  // sets fittest memes that get a popularity dist, w > 1 - eps
    //int wcount;  // sets number of sets of fitness that get a popularity dist
    //vector<double> wclasses;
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
