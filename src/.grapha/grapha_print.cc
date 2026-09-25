#include "grapha.h"

#include <iostream>

using namespace std;

void grapha::print_edgestates(double t) // distribution of edge states
{
  measure_edgestates();

  int E = 0;
  for(const auto &it : edgestates) E += it.second;

  printf("%f ", t);
  printf("%f ", edgestates[0] / double(E));
  printf("%f ", edgestates[1] / double(E));
  printf("%f ", edgestates[2] / double(E));
  printf("%f ", edgestates[3] / double(E));
  printf("\n");
  fflush(stdout);
}

void grapha::print_averagedegree()
{
  measure_averagedegree();

  //printf("%f ", top.vz[0]);
  printf("%f ", top.vz[1]);
  //printf("%f ", top.vz[2]);
  printf("\n");
  fflush(stdout);
}

void grapha::print_averagedegree(double t)
{
  measure_averagedegree();

  printf("%f ", t);
  printf("%f ", top.vz[1]);
  //printf("%f ", top.varz / top.vz[1]);
  //printf("%f ", inter.lambdae);
  //printf("%f ", inter.rhounbal);
  //printf("%f ", inter.rhobal);
  printf("\n");
  fflush(stdout);
}

void grapha::print_exposing()
{
  int s = 0;
  for(auto it : vkmap){
    if(it[1] > 0) ++s;
  }
  printf("%f ", s / float(top.netsize));
  printf("\n");
  fflush(stdout);
}

void grapha::print_vkordercount()
{
  measure_vkordercount();

  for(const auto &it : vkorderdic) {
    map<int, int> dummy = it.first.vk;
    //printf("%d | ");
    for(const auto &jt : dummy) printf("%d ", jt.second);
    printf(" | ");
    printf("%f ", vkordercount[it.first] / double(top.netsize));
    printf("\n");
    fflush(stdout);
  }
}

void grapha::print_vkordercount(double t)
{
  measure_vkordercount();

  printf("%f ", t);
  for(const auto &it : vkordercount)
    printf("%f ", it.second / double(top.netsize));
  printf("\n");
  fflush(stdout);
}

void grapha::print_event(const event &e)
{
  printf("%f ", e.t);
  printf("%d ", e.u);
  printf("%d ", *(e.v.begin()));
  printf("%d ", e.type);
  printf("\n");
}

void grapha::print_event(const event &e, const double &t)
{
  printf("%f ", t);
  printf("%d ", e.u);
  printf("%d ", *(e.v.begin()));
  printf("%d ", e.type);
  printf("\n");
}

void grapha::print_edgelist()
{
  for(int i = 0; i != network.size(); ++i) {
    for(int j = 0; j != network[i].size(); ++j) {
      printf("%d ", i);
      printf("%d ", network[i][j].nodeindex);
      printf("%d ", network[i][j].edgetype);
      printf("\n");
    }
  }
}

void grapha::print_edgelist(const double &t)
{
  for(int i = 0; i != network.size(); ++i) {
    for(int j = 0; j != network[i].size(); ++j) {
      printf("%f ", t);
      printf("%d ", i);
      printf("%d ", network[i][j].nodeindex);
      printf("%d ", network[i][j].edgetype);
      printf("\n");
    }
  }
}
