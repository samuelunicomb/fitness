#include <iostream>
#include <cmath>

#include "variables.h"

#include "fitness.h"

using namespace std;

int main(int argc, char* argv[]) 
{
  srand(time(NULL));

  g_argc = argc;
  g_argv = argv;

  fitness F;
  F.N = 1e4;
  F.Tage = 1000;
  F.T = 1 * F.Tage;
  F.G = graphdir(topologydir{pkregular{10}, pkpoisson{10}}, F.N);
  //F.wrdist = distribution(distbeta(1.0, 1.5));
  //F.wrdist = distribution(distlognormal(1.0, 0.07));
  F.wrdist = distribution(distexponential(0.027));
  F.wbdist = distribution(distdelta(1.0));
  F.wpdist = distribution(distdelta(0.3));
  F.wrp = 0.0;
  F.wrc = 0.1;
  F.gillespie(); 
  F.print_popularities();
  F.print_lifetimes();
  F.print_sdists();

  //int res = 1000;
  //map<int, int> h;
  //int n = 1e6;
  //for(int i = 0; i < n; ++i){
  //  h[int(res * F.wrdist.sample())] += 1;
  //}

  //for(auto it : h){
  //  cout << it.first / double(res) << " ";
  //  cout << res * it.second / double(n) << " ";
  //  cout << "exp ";
  //  cout << endl;
  //}

  //double lnmean = 1;
  //double lnsdv = 0.07;
  //double nmean = log(lnmean * lnmean / sqrt(lnmean * lnmean + lnsdv * lnsdv));
  //double nsdv = sqrt(log(1 + lnsdv * lnsdv / (lnmean * lnmean)));
  //for(double w = 0.5; w < 1.5; w += 0.01){
  //  cout << w << " ";
  //  cout << (1 / (sqrt(2 * 3.14159) * w * nsdv)) * exp(-pow(log(w) - nmean, 2) / (2 * nsdv * nsdv)) << " ";
  //  cout << "theory ";
  //  cout << endl;
  //}

  //for(double w = 0; w < 0.5; w += 0.01){
  //  cout << w << " ";
  //  cout << (1 / ctmp) * exp(-w / ctmp) << " ";
  //  cout << "theory ";
  //  cout << endl;
  //}

  //fitness F;
  //F.N = 1e5;
  //F.Tage = 100;
  //F.T = 2.05 * F.Tage;
  //F.G = graphdir(topologydir{pkpowerlaw{2.5, 4, int(F.N)}, pkpoisson{0}}, F.N);
  //F.wrdist = distribution(distbeta(1.0, 2.5));
  //F.wbdist = distribution(distbeta(1.0, 2.5));
  //F.wpdist = distribution(distdelta(1.8));
  //F.gillespie(); 
  //F.print_popularity();

  // TODO most recent
  //fitness F;
  //F.N = 2e4;
  //F.Tage = 200;
  //F.T = 2 * F.Tage;
  //F.G = graphdir(topologydir{pkpowerlaw{2.5, 4, int(F.N)}, pkpoisson{0}}, F.N);
  //F.wrdist = distribution(distbeta(1.0, 6.0));
  //F.wbdist = distribution(distdelta(1.0));
  //F.wpdist = distribution(distdelta(1.59));
  //F.gillespie(); 
  //F.print_popularity();
  //F.print_abundance();

  //for(double w = 0.0001; w < 50; w *= 1.5){
  //  fitness F;
  //  F.N = 1e5;
  //  F.Tage = 50;
  //  F.T = 2 * F.Tage;
  //  F.G = graphdir(topologydir{pkregular{10}, pkpoisson{10}}, F.N);
  //  F.wrdist = distribution(distbeta(1.0, 0.01));
  //  F.wbdist = distribution(distdelta(1.0));
  //  F.wpdist = distribution(distdelta(w));
  //  F.gillespie(); 
  //  printf("%f \n", w);
  //  F.print_abundance();
  //}
}
