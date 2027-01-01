// Roundabouts. Whoever is already going round has the right of way. Nobody joins
// until there is a gap and room to keep the circle moving, and whoever finds
// their exit full goes round again. Part of namespace WorldTraffic.
static short* ringOf_;static int* ringInto;static int ringN; // for every lane its circle, for every junction the link that comes into it
static B* standing_; // for every lane how many stand in it
struct Circle {float length;int load;};static Circle* circles;
static void findRings(){
 if(ringOf_||!World::head.lanes)return;
 const int n=int(World::head.lanes),m=int(World::head.junctions);ringOf_=make<short>(n);ringInto=make<int>(m+1);circles=make<Circle>(n/2+1);standing_=make<B>(n);ringN=0;
 for(int i=0;i<n;i++)ringOf_[i]=-1;for(int i=0;i<=m;i++)ringInto[i]=-1;
 for(int i=0;i<n;i++)if(onRing(i)&&ringOf_[i]<0){
  const int id=ringN++;circles[id]={};
  for(int at=i,k=0;at>=0&&k<24&&ringOf_[at]<0;k++){ringOf_[at]=short(id);circles[id].length+=World::lanes[at].length;int on=-1;
   for(int v:World::lanes[at].next)if(v>=0){const int j=World::lanes[v].junction;if(j>=0&&j<m)ringInto[j]=at;const int w=follow(v,0);if(w>=0&&onRing(w)){on=w;circles[id].length+=World::lanes[v].length;}}at=on;}
 }
 // The ways onto it and round it belong to it as well; the ways off do not.
 for(int i=0;i<n;i++)if(World::lanes[i].junction>=0&&ringOf_[i]<0){const int w=follow(i,0);if(w>=0&&onRing(w))ringOf_[i]=ringOf_[w];}
}
static int circle(int lane){return lane>=0&&ringOf_?ringOf_[lane]:-1;}
// Who is going round now, and who has been let on.
static void countRings(){
 findRings();if(!ringOf_)return;for(int i=0;i<ringN;i++)circles[i].load=0;
 if(vast()&&!paused&&simTick%20==0){memset(standing_,0,World::head.lanes);for(int f=0;f<flows;f++){auto& g=flow[f];if(g.lane>=0&&g.speed<.5f&&standing_[g.lane]<250)++standing_[g.lane];}}
 auto one=[&](int lane,bool given,U way){int r=circle(lane);if(r<0&&given)r=circle(follow(lane,way));if(r>=0)++circles[r].load;};
 for(int s=0;s<merseySlots;s++){auto& a=Actors::states[Actors::nRoad+s];if(!a.hidden&&a.committed&&a.light<World::head.lanes&&!Rail::mine(role[s]))one(int(a.light),(a.bay&4)!=0,a.bay&3u);}
 if(vast()&&!paused)for(int f=0;f<flows;f++){auto& g=flow[f];if(g.slot<0&&g.lane>=0)one(g.lane,g.given!=0,g.way);}
}
// Two thirds of a full circle is as many as still flow.
static bool circleOpen(int into){const int r=circle(into);return r<0||circles[r].load<mx(2,int(circles[r].length/14));}
static void joined(int into){const int r=circle(into);if(r>=0)++circles[r].load;}
// At a roundabout drivers leave by the next arm a little more often than not.
static U ringWay(int lane,U pick,U h){if(!onRing(lane))return pick;int n=0;for(int v:World::lanes[lane].next)if(v>=0){if((circle(v)<0)==(h%5<3))return U(n);++n;}return pick;}
static U roundAgain(int lane,U way){if(onRing(lane)&&circle(follow(lane,way))<0)for(U k=0;k<3;k++){const int v=follow(lane,k);if(v>=0&&circle(v)>=0)return k;}return way;}
// A road that is already full of people waiting is passed by, if there is another.
static U quieter(int lane,U pick){
 if(!standing_||World::lanes[lane].junction>=0)return pick;auto wait=[&](U k){const int v=follow(lane,k);if(v<0)return 0;const int w=World::lanes[v].junction>=0?follow(v,0):v;return w<0?0:int(standing_[w]);};
 int best=wait(pick);if(best<5)return pick;const U from=pick;for(U k=1;k<3;k++){const int q=wait((from+k)%3);if(q*2<best){best=q;pick=(from+k)%3;}}return pick;
}
// Room beyond the junction for the points on lanes.
static bool flowRoom(int f,int way){
 const float own=MapVehicles::length(flow[f].design);const int out=follow(way,0);
 auto clear=[&](int lane,float past){if(lane<0)return true;const int o=tail[lane];if(o<0||o==f||flow[o].lane!=lane)return true;auto& q=flow[o];return past+q.t-MapVehicles::length(q.design)+q.speed*q.speed*.1f>=2*own+1.5f;};
 const int in=tail[way];if(in>=0&&in!=f&&flow[in].lane==way&&flow[in].speed<1)return false;
 return clear(out,0);
}
// Somebody is coming round who would be cut up.
static bool comingRound(const World::Lane& into){
 const int link=into.junction<int(World::head.junctions)?ringInto[into.junction]:-1;if(link<0)return false;
 int o=tail[link];for(int k=0;k<12&&o>=0&&flow[o].lane==link;k++,o=flow[o].front){auto& q=flow[o];
  const U way=q.slot>=0?Actors::states[Actors::nRoad+q.slot].bay&3u:q.way;const int on=follow(link,way);
  if(on>=0&&(into.conflicts>>(World::lanes[on].index&31u)&1u)&&q.speed>.6f&&World::lanes[link].length-q.t<4+q.speed*2.2f)return true;}
 return false;
}
