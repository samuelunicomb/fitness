#include <iostream>

#include "fitness.h"

using namespace std;

// When a meme is born, or first posted, give it a new id, and schedule its
// popularity measurement at t + Tage.
void fitness::memebirth(int u)
{
  // TODO maintain a set of long ints called availableids, add to it when meme
  // dies in order to recycle its id. If set is empty, do what you do below.
  // Should be at most N right, the number of nodes in the network? Shouldn't
  // need more than N meme ids simultaneously. Although you might innovate
  // before you cause extinction to a meme, so allow for N + \epsilon.
  unsigned int memeid;
  if(availablememeids.size() > 0){
    memeid = *availablememeids.begin();
    availablememeids.erase(memeid);
  }else{
    memeid = memes.rbegin()->first + 1;
  }

  screen[u] = memeid;
  assert(memes.find(memeid) == memes.end());
  memes[memeid] = samplememepars(t, u);
  ageeventsdic[memeid] = event{memeid, t + Tage};
  ageevents.insert(ageeventsdic[memeid]);
}


// A meme dies when its abundance goes to zero, ie it is no longer on any screen.
void fitness::memedeath(int u)
{
  int memeid = screen[u];
  assert(memes.find(memeid) != memes.end());
  assert(memes[memeid].abundance == 0);
  availablememeids.insert(memeid);

  int i = 0;
  while(memes[memeid].wr > wrdist.classes[i]){
    ++lifetimes[i][int(ltscale * (t - memes[memeid].birthtime))];
    ++i;
  }

  // If there's still an age event scheduled, in which case its age of death is less than Tage,
  // you can go ahead and record its popularity at Tage. This is because
  // a meme's popularity will be constant following its death. As such, if there's
  // still a popularity recording event set, you will no longer need it. There may
  // not be one set though, if its age is already older than Tage. 
  if(ageeventsdic.find(memeid) != ageeventsdic.end()){
    int i = 0;
    while(memes[memeid].wr > wrdist.classes[i]){
      ++popularities[i][memes[memeid].popularity];
      ++i;
    }
    ageevents.erase(ageeventsdic[memeid]);
    ageeventsdic.erase(memeid);
    uage = (*ageevents.begin()).u;
    tage = (*ageevents.begin()).t;
  }
  assert(memes.erase(memeid) == 1);
}


void fitness::schedule_nodeevent(int u)
{
  nodeevents.erase(nodeeventsdic[u]);
  nodeeventsdic[u] = sampletimes(u, t);
  nodeevents.insert(nodeeventsdic[u]);
}


void fitness::gillespie()
{
  initialiserun();

  u = (*nodeevents.begin()).u;
  t = (*nodeevents.begin()).t;
  type = (*nodeevents.begin()).type;

  uage = (*ageevents.begin()).u;
  tage = (*ageevents.begin()).t;

  count = 0;

  while(t < T){
    u = (*nodeevents.begin()).u;
    t = (*nodeevents.begin()).t;
    type = (*nodeevents.begin()).type;

    while(tage < t && ageevents.size() > 0){
      assert(memes.find(uage) != memes.end());
      // if the meme is still alive at tage
      int i = 0;
      while(memes[uage].wr > wrdist.classes[i]){
        ++popularities[i][memes[uage].popularity];
        ++i;
      }

      ageevents.erase(ageeventsdic[uage]);
      ageeventsdic.erase(uage);
      uage = (*ageevents.begin()).u;
      tage = (*ageevents.begin()).t;
    }

    if(count % int(10 * N) == 0){
      fprintf(stderr, "    %8.3f / %6.0f      \r", t, T);
      sanitycheck();
      //strajcheck();
    }

    if(type == 0){
      assert(memes.find(screen[u]) != memes.end());
      --memes[screen[u]].abundance;
      if(memes[screen[u]].abundance == 0) memedeath(u);
      memebirth(u);
    }

    assert(memes.find(screen[u]) != memes.end());
    memes[screen[u]].popularity += 1;
    schedule_nodeevent(u);

    for(unsigned int i = 0; i < G.network[u].size(); ++i){
      if(udist(gen) < memes[screen[u]].wb){
        int v = G.network[u][i].nodeindex;
        if(screen[v] != screen[u]){
          assert(memes.find(screen[v]) != memes.end());
          --memes[screen[v]].abundance;
          if(memes[screen[v]].abundance == 0) memedeath(v);
          screen[v] = screen[u];
          ++memes[screen[u]].abundance;
          schedule_nodeevent(v);
        }
      }
    }
    ++count;
  }
  fprintf(stderr, "                                                        \r");
}
