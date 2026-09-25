//#include "grapha.h"
//
//#include <iostream>
//
//using namespace std;
//
//void grapha::gillespie()
//{
//  initialise_pilot();
//
//  event e = *eventstream.begin();
//
//  map<edge, double> emap;
//  for(int i = 0; i < network.size(); ++i) {
//    for(int j = 0; j < network[i].size(); ++j) {
//      edge dummy{i, network[i][j].nodeindex};
//      emap[dummy] = -1;
//    }
//  }
//  map<int, int> ptau;
//  int u, v;
//  double etold;
//  double resolution = 1;
//  int interval = 0;
//  int taubin = 1;
//  edge d;
//
//  while(eventstream.size() > 0 && e.t < 100) {
//    e = *eventstream.begin();
//
//    if(int(e.t * resolution) != interval) {
//      interval = int(e.t * resolution);
//      //print_averagedegree(e.t);
//    }
//
//    if(e.type == 1 || e.type == 2 || e.type == 0) {
//      u = e.u;
//      v = *(e.v.begin());
//      assert(emap.find(edge{u, v}) != emap.end());
//      etold = emap[edge{u, v}];
//      if(etold < 0) {
//        emap[edge{u, v}] = e.t;
//      } else {
//        ptau[int(taubin * (e.t - etold))] += 1;
//        emap[edge{u, v}] = e.t;
//      }
//    }
//
//    eventstream.erase(e);               // erase event from stream
//    eventwrite(set<event> {e});         // write event to graph
//    eventschedule(e);                   // schedule new events for all affected nodes
//  }
//  cout << inter.lambda << " ";
//  cout << inter.rho << " ";
//  cout << e.t << " ";
//  print_averagedegree();
//
//  //long int norm = 0;
//  //for(auto it : ptau) norm += it.second;
//
//  //for(auto it : ptau) {
//  //  cout << it.first / double(taubin) << " ";
//  //  cout << it.second / double(norm) << " ";
//  //  cout << "ptau ";
//  //  cout << endl;
//  //}
//}
