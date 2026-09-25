#include "graph.h"

#include <iostream>
#include <random>

using namespace std;

//void graph::initialise_vk_vm () // assumes multiplex network of M layers
//{
//  vk = vector<vector<int>> (network.size ());
//  vm = vector<vector<int>> (network.size ());
//
//  for (int j = 0; j < network.size (); ++j)
//  {
//    vk[j] = vector<int> (topm.M, 0);  
//    vm[j] = vector<int> (topm.M, 0);  
//
//    for (int k = 0; k < network[j].size (); ++k)
//    {
//      ++vk[j][network[j][k].edgetype];
//    }
//  }
//}
//
//void graph::initialise_vk_vm_directed () // direction decomposition of M = 2 multiplex
//{
//  vk = vector<vector<int>> (network.size ());
//  vm = vector<vector<int>> (network.size ());
//
//  for (int j = 0; j < network.size (); ++j)
//  {
//    vk[j] = vector<int> (3, 0);  
//    vm[j] = vector<int> (3, 0);  
//
//    for (int k = 0; k < network[j].size (); ++k)
//    {
//      ++vk[j][network[j][k].edgetype];
//    }
//  }
//}
//
//void graph::initialise_qk_qm () // initialise qk, qk0, qk1, qm, qm0, qm1
//{
//  qk  = vector<double> (0, network.size ()); 
//  qm  = vector<double> (0, network.size ()); 
//  qk0 = vector<double> (0, network.size ()); 
//  qm0 = vector<double> (0, network.size ()); 
//  qk1 = vector<double> (0, network.size ());
//  qm1 = vector<double> (0, network.size ());
//
//  for (unsigned int v = 0; v != network.size (); ++v) 
//  {
//    for (int i = 0; i != network[v].size (); ++i) 
//    {
//      if (network[v][i].edgetype == 0) 
//      {
//        qk[v] += network[v][i].w; qk0[v] += network[v][i].w0;
//      }
//      else if (network[v][i].edgetype == 1) 
//      {
//        qk[v] += network[v][i].w; qk1[v] += network[v][i].w1;
//      }
//      else if (network[v][i].edgetype == 2) 
//      {
//        qk[v] += network[v][i].w; qk0[v] += network[v][i].w0; qk1[v] += network[v][i].w1;
//      }
//    }
//    if (qk[v] < qk0[v] + qk1[v] - 1e-8) 
//    {
//      cout << v << " : " << "you got bugs" << endl;
//    }
//  }
//}
//
//void graph::initialise_types () // initialising edge types
//{
//  mt19937 gen (random_device {} ());
//  
//  uniform_real_distribution<double> d (0, 1);
//
//  for (int i = 0; i < network.size (); ++i)
//  {
//    for (int l = 0; l < network[i].size (); ++l)
//    {
//      double f = top.pw[0];
//
//      int j = 0;
//
//      while (f < d (gen))
//      {
//        j += 1;
//        f += top.pw[j];
//      }
//
//      int u = i;
//      int v = network[u][l].nodeindex;
//
//      network[u][l].edgetype = j;
//
//      for (int m = 0; m < network[v].size (); ++m)
//      {
//        if (network[v][m].nodeindex == u)
//        {
//          network[v][m].edgetype = j;
//        }
//      }
//    }    
//  }
//}
//
//void graph::initialise_weights () // explicitly assigning weight values to edges
//{
//  double m0 = top.wdist[0].w;     
//  double m1 = top.wdist[1].w;
//
//  double s0 = topm.sigma_w_scale * m0;
//  double s1 = topm.sigma_w_scale * m1;
//
//  double mnorm0 = log  (pow (m0, 2) / sqrt (pow (m0, 2) + pow (s0, 2)));
//  double mnorm1 = log  (pow (m1, 2) / sqrt (pow (m1, 2) + pow (s1, 2)));
//
//  double snorm0 = sqrt (log (pow (s0, 2) / pow (m0, 2) + 1));
//  double snorm1 = sqrt (log (pow (s1, 2) / pow (m1, 2) + 1));
//  
//  mt19937 gen (random_device {} ());
//
//  lognormal_distribution<double> d0 (mnorm0, snorm0);
//  lognormal_distribution<double> d1 (mnorm1, snorm1);
//
//  for (unsigned int v = 0; v != network.size (); ++v) // assume no overlap
//  {
//    for (int i = 0; i != network[v].size (); ++i) 
//    {
//      int e = network[v][i].edgetype;
//      
//      if (e == 0) 
//      {
//        network[v][i].w0 = d0 (gen);
//        network[v][i].w1 = 0;
//        network[v][i].w  = network[v][i].w0;
//      }
//      if (e == 1) 
//      {
//        network[v][i].w0 = 0;
//        network[v][i].w1 = d1 (gen);
//        network[v][i].w  = network[v][i].w1;
//      }
//      if (e == 2) 
//      {
//        network[v][i].w0 = d0 (gen);
//        network[v][i].w1 = d1 (gen);
//        network[v][i].w  = network[v][i].w0 + network[v][i].w1;
//      }
//
//      int u = network[v][i].nodeindex; // assign weight to matching stub
//
//      for (int j = 0; j < network[u].size (); ++j)
//      {
//        if (network[u][j].nodeindex == v)
//        {
//          network[u][j].w0 = network[v][i].w0;
//          network[u][j].w1 = network[v][i].w1;
//          network[u][j].w  = network[v][i].w;
//        }
//      }
//    }
//  }
//  initialise_qk_qm ();
//}
