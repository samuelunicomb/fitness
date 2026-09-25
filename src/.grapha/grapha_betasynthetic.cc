/*

I'm sorry, I have no idea what this file is supposed to do. I suspect it's a
nasty debugging study.

*/
#include "grapha.h"

#include <iostream>

using namespace std;

//static vector<double> edist(const double &l01, const double &l10)
//{
//  double sym = (l01 + l10) * (l01 + l10);
//  vector<double> dummy(3);
//  dummy[0] = (sym - l01 * l01 - 2 * l01 * l10) / (sym - l01 * l01);
//  dummy[1] = (                      l01 * l10) / (sym - l01 * l01);
//  dummy[2] = (                      l01 * l10) / (sym - l01 * l01);
//  return dummy;
//}
//
//// sample activity based on current state to estimate rates
//void grapha::eventchecknode(const double &t)
//{
//  int beta01 = 0;
//  int beta10 = 0;
//  double deltat = 0.01;
//  int hcount = 10;
//
//  //for(int h = 0; h < hcount; ++h) {
//  //  for(int i = 0; i < network.size(); ++i) {
//  //    int sampletype = 0;
//  //    if(sampletype == 0) {
//  //      multiset<response> r;
//  //      //inter.primaryindep(vkmap[i], r); // FIXME removed this function
//  //      if(r.size() > 0) {
//  //        if(r.size() == 1) {
//  //          response rdummy = *r.begin();
//  //          double dt = exponential(gen) / rdummy.rate;
//  //          if(dt < deltat && rdummy.type == 1) beta01 += 1;
//  //          if(dt < deltat && rdummy.type == 0) beta10 += 1;
//  //        }
//  //        if(r.size() == 2) {
//  //          response rdummy1 = *r.begin();
//  //          response rdummy2 = *r.rbegin();
//  //          double dt1 = exponential(gen) / rdummy1.rate;
//  //          double dt2 = exponential(gen) / rdummy2.rate;
//  //          if(dt1 < dt2) {
//  //            if(dt1 < deltat && rdummy1.type == 1) beta01 += 1;
//  //            if(dt1 < deltat && rdummy1.type == 0) beta10 += 1;
//  //          }
//  //          if(dt2 < dt1) {
//  //            if(dt2 < deltat && rdummy2.type == 1) beta01 += 1;
//  //            if(dt2 < deltat && rdummy2.type == 0) beta10 += 1;
//  //          }
//  //        }
//  //      }
//  //    } else {
//  //      set<response> r;
//  //      inter.sample(vkmap[i], r);
//  //      if(r.size() > 0) {
//  //        if(r.size() == 1) {
//  //          response rdummy = *r.begin();
//  //          // *************************************************
//  //          //rdummy.dt = exponential(gen) / rdummy.rate; /* resampling changes physics */
//  //          // *************************************************
//  //          if(rdummy.dt < deltat && rdummy.type == 1) beta01 += 1;
//  //          if(rdummy.dt < deltat && rdummy.type == 0) beta10 += 1;
//  //        }
//  //      }
//  //    }
//  //  }
//  //}
//  //measure_stubstates();
//
//  cout << t << " ";
//  if(stubstates[0] > 0) cout << beta01 / (deltat * hcount * stubstates[0]) << " ";
//  else cout << "0 ";
//
//  if(stubstates[1] > 0) cout << beta10 / (deltat * hcount * stubstates[1]) << " ";
//  else cout << "0 ";
//
//  cout << stubstates[0] / double(stubstates[0] + stubstates[1] + stubstates[2]) << " ";
//  cout << stubstates[1] / double(stubstates[0] + stubstates[1] + stubstates[2]) << " ";
//  cout << stubstates[2] / double(stubstates[0] + stubstates[1] + stubstates[2]) << " ";
//  cout << eventstream.size() << " ";
//  cout << "eventchecknode " << endl;
//}
//
//// sample activity based on current state to estimate rates, edge by edge
//void grapha::eventcheckedge(const double &t)
//{
//  int beta01 = 0;
//  int beta10 = 0;
//  double alpha01 = inter.spont;
//  double alpha10 = 0.5 * inter.spont;
//  double dtmin, dt;
//  double deltat = 0.01;
//  int nextedgetype;
//  int hcount = 100;
//
//  for(int h = 0; h < hcount; ++h) {
//    for(int i = 0; i < network.size(); ++i) {
//      dtmin = 1e8;
//      nextedgetype = -1;
//      if(vkmap[i][0] > 0) {
//        dt = exponential(gen) / (alpha01 * vkmap[i][0]);
//        if(dt < dtmin) {
//          dtmin = dt;
//          nextedgetype = 0;
//        }
//      }
//      if(vkmap[i][1] > 0) {
//        dt = exponential(gen) / (alpha10 * vkmap[i][1]);
//        if(dt < dtmin) {
//          dtmin = dt;
//          nextedgetype = 1;
//        }
//      }
//      for(int j = 0; j < network[i].size(); ++j) {
//        if(network[i][j].edgetype == 0) {
//          dt = exponential(gen) / alpha01;
//          if(dt < dtmin) {
//            dtmin = dt;
//            nextedgetype = 0;
//          }
//        }
//        if(network[i][j].edgetype == 1) {
//          dt = exponential(gen) / alpha10;
//          if(dt < dtmin) {
//            dtmin = dt;
//            nextedgetype = 1;
//          }
//        }
//      }
//      if(dtmin < deltat) {
//        if(nextedgetype == 0) beta01 += 1;
//        if(nextedgetype == 1) beta10 += 1;
//      }
//    }
//  }
//  measure_stubstates();
//
//  cout << t << " ";
//  if(stubstates[0] > 0) cout << beta01 / (deltat * hcount * stubstates[0]) << " ";
//  else cout << "0 ";
//  if(stubstates[1] > 0) cout << beta10 / (deltat * hcount * stubstates[1]) << " ";
//  else cout << "0 ";
//
//  cout << stubstates[0] / double(stubstates[0] + stubstates[1] + stubstates[2]) << " ";
//  cout << stubstates[1] / double(stubstates[0] + stubstates[1] + stubstates[2]) << " ";
//  cout << stubstates[2] / double(stubstates[0] + stubstates[1] + stubstates[2]) << " ";
//  cout << eventstream.size() << " ";
//  cout << "eventcheckedge " << endl;
//}
