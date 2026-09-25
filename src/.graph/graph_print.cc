#include "graph.h"

#include <iostream>
#include <cmath>

using namespace std;

int graph::degree(int u) // return degree of node
{
  return network[u].size();
}

int graph::degree(int u, int e) // return averagre degree
{
  int s = 0;
  for(int i = 0; i != network[u].size(); ++i) 
    if(vulnerable[e][network[u][i].nodeindex])
      s += 1;

  return s;
}

double graph::averagedegree() // return averagre degree
{
  int s = 0;
  for(int i = 0; i != network.size(); ++i) 
    s += network[i].size();

  return s / double(network.size());
}

double graph::averagedegree(int e) // return averagre degree with vulnerability type
{
  int s = 0;
  for(int i = 0; i != network.size(); ++i) {
    //int u = i;
    if(vulnerable[e][i]) {
      s += network[i].size();
      //for(int j = 0; j != network[i].size(); ++j) 
      //{
      //  int v = network[u][j].nodeindex;

      //  if(vulnerable[e][v])
      //  {
      //    s += 1;
      //  }
      //}
    }
  }
  return s / double(network.size());
}

int graph::seconddegree(int u) // return second degree of node
{
  int k = 0;
  for(int j = 0; j != network[u].size(); ++j)
    k += network[network[u][j].nodeindex].size() - 1;

  return k;
}

double graph::averageseconddegree() // return averagre second degree
{
  double s1 = 0.0;

  for(int i = 0; i != network.size(); ++i) {
    double s2 = 0.0;
    for(int j = 0; j != network[i].size(); ++j) {
      s2 += network[network[i][j].nodeindex].size() - 1;
    }
    s1 += s2;
  }
  return s1 / double(network.size());
}

double graph::averageseconddegree(int e) // return averagre second degree with vulnerability type
{
  int s1 = 0;

  for(int i = 0; i != network.size(); ++i) {
    int u = i;
    if(vulnerable[e][u]) {
      double s2 = 0;
      for(int j = 0; j != network[u].size(); ++j) { // loop over first neighbours
        int v = network[u][j].nodeindex;
        if(vulnerable[e][v]) {
          for(int k = 0; k != network[v].size(); ++k) { // loop over second neighbours
            int w = network[v][k].nodeindex;
            if(w != u && vulnerable[e][w]) {
              s2 += 1;
            }
          }
        }
      }
      s1 += s2;
    }
  }
  return s1 / double(network.size());
}

double graph::sdvdegree() // return degree standard deviation
{
  double s = 0;
  double dummy = averagedegree();
  for(int i = 0; i != network.size(); ++i) 
    s += pow(dummy - double(network[i].size()), 2);

  s /= network.size();
  s = sqrt(s);

  return s;
} 

void graph::print_averagedegree() // print average degree
{
  cout << averagedegree() << endl;
}

void graph::print_averageseconddegree() // print average second degree
{
  cout << averageseconddegree() << endl;
}

void graph::print_sdvdegree() // print average degree
{
  cout << sdvdegree() << endl;
}

void graph::print_degreedist() // print projected degree distribution
{
  map<int, int> pk;

  for(int i = 0; i != network.size(); ++i)
    ++pk[network[i].size()];

  for(auto it = pk.begin(); it != pk.end(); ++it)
    cout << it->first << " " << it->second / double(network.size()) << endl;
}

void graph::print_neighbourlist()
{
  for(int i = 0; i != network.size(); ++i) {
    cout << i << "; ";
    //cout << "[";
    //cout << vkmap[i][0] << " ";
    //cout << vkmap[i][1] << " ";
    //cout << vkmap[i][2] << "] ";

    if(network[i].size() > 0) {
      for(int j = 0; j != network[i].size(); ++j) {
        cout << network[i][j].nodeindex << " ";
        //cout << "(" << network[i][j].edgetype << ") ";
      }
      cout << endl;
    } else {
      cout << endl;
    }
  }
}

void graph::print_degreelist()
{
  for(int i = 0; i != network.size(); ++i)
    cout << i << "; " << network[i].size() << endl;
}

void graph::print_neighbourlist(set<int> &c, int u, int f) // print active nodes in neighbour list
{
  for(int i = 0; i != network.size(); ++i) {
    if(c.find(i) != c.end()) {
      if(f == 0) cout << "oc" << u << " " << i << "; ";
      if(f == 1) cout << "mc" << u << " " << i << "; ";

      if(network[i].size() > 0) {
        for(int j = 0; j != network[i].size(); ++j) {
          if(c.find(network[i][j].nodeindex) != c.end()) {
            cout << network[i][j].nodeindex << "; ";
            cout << "(";
            cout << network[i][j].edgetype << ",";
            cout << ") ";
          }
        }
        cout << endl;
      } else {
        cout << endl;
      }
    }
  }
}

void graph::print_edgelist()
{
  for(int i = 0; i != network.size(); ++i) {
    int u = i;
    for(int j = 0; j != network[i].size(); ++j) {
      int v = network[i][j].nodeindex;
      int e = network[i][j].edgetype;
      //if(e == 0)
      {
        cout << u << " ";
        cout << v << " ";
        //cout << e << " ";
        cout << endl;
      }
    }
  }
}

/*

theoretical mean cluster size and variance

assumes featureless graphs; homogeneous undirected

*/
void graph::print_clusterstats()
{
  double savgnet = 0;
  double svarnet = 0;

  set<vector<int>> p = partition();

  for(auto &it : p) { // network mean and variance
    savgnet += it.size() * it.size();
    svarnet += it.size() * it.size() * it.size();
  }

  savgnet /= top.netsize;
  svarnet /= top.netsize;
  svarnet -= savgnet * savgnet;

  int k1 = 0; int k2 = 0; int k3 = 0;

  for(auto &it : network) { // data driven theory mean and variance
    k1 += pow(it.size(), 1);
    k2 += pow(it.size(), 2);
    k3 += pow(it.size(), 3);
  }
  double ek1 = k1 / double(top.netsize);
  double ek2 = k2 / double(top.netsize);
  double ek3 = k3 / double(top.netsize);

  double g01 = ek1;
  double g11 =(ek2 - ek1) / ek1;
  double g02 = ek2 - ek1;
  double g12 =(ek3 - 3 * ek2 + 2 * ek1) / ek1;

  double h01 = 1.0 + ek1 * ek1 /(2 * ek1 - ek2);
  double h11 = ek1 / (2 * ek1 - ek2);
  double h12 = ((1.0 - g11) * g11 * h11 + g12 * h11 + g11) / pow(1.0 - g11, 2);
  double h02 = g01 * h12 + g02 * h11 * h11 + 2 * g01 * h11;

  double savg = h01;
  double svar = h02 + h01 - h01 * h01;

  cout << savgnet << " ";
  cout << savg << " ";
  cout << svarnet << " ";
  cout << svar << " ";
  cout << '\n';
}
