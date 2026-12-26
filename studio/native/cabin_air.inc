// The air in a cabin. It is kept thicker than the air outside, the more so the
// higher up they are. A hole lets it out, as fast as the hole is big; while it
// lasts it blows towards the hole, all along the cabin, and hardest close by.
// Afterwards the wind going past outside still draws at the edge of the hole.
// Everything loose is pushed by it: people, seats, and whoever is playing.
// Where the wall is, that way from the middle. Not every deck is as wide as the next.
static float wallAt(const State& a,V p){const float s=CabinRush::skin(a.model,p.z,atan2f(p.y,p.x));return s<.4f?cabin[a.model].half:mx(cabin[a.model].half,s-.13f);}
struct CabinAir {const State* of;int model,age,stamp;float left,area,cross_;int n;V gate[9];float size[9];};
static CabinAir airs[12];
static CabinAir* airOf(const State& a){for(auto& k:airs)if(k.of==&a)return &k;return nullptr;}
static void breathe(State& a,float dt){
 CabinAir* k=airOf(a);if(!k){k=airs;for(auto& q:airs){if(!q.of){k=&q;break;}if(q.stamp<k->stamp)k=&q;}*k={};k->of=&a;k->age=-9;}
 const bool fresh=k->model!=a.model||a.age<k->age||a.age>k->age+90;k->model=a.model;k->age=a.age;k->stamp=simTick;
 const auto& c=cabin[a.model];const float full=a.grounded||a.crashed?0.f:clamp(.18f+a.p.y/800.f,0,1);if(fresh)k->left=full;
 k->n=0;k->area=0;k->cross_=mn(10.f,2.6f*c.half*c.half); // of one deck
 auto open=[&](V p,float s){if(s<.02f)return;k->area+=s;int at=k->n;if(at<9)++k->n;else{at=0;for(int i=1;i<9;i++)if(k->size[i]<k->size[at])at=i;if(k->size[at]>=s)return;}k->gate[at]=p;k->size[at]=s;};
 const float R=fleet[a.model].spec.radius;
 for(int i=0;i<a.tears;i++){const auto& h=a.hole[i];if(ab(h.p.z)>.46f*length(a.model))continue;const float t=atan2f(h.p.y,h.p.x),r=mx(.5f,CabinRush::skin(a.model,h.p.z,t));open({cosf(t)*r,sinf(t)*r,h.p.z},mn(9.f,openArea06(a,i)));}
 {const auto& d=doorway[a.model];if(d.kind&&a.swing>.2f&&!a.crashed&&(!a.snapped||d.z<a.seam))open({-d.edge,d.sill+d.height*.5f,d.z},2*d.half*d.height*a.swing);}
 if(a.snapped)open({0,c.floor+.9f,a.seam},2.2f*R*R);
 const float room=2.6f*c.half*c.half*(cabinEnd[a.model]-c.z0);
 if(k->area>.02f)k->left*=expf(-dt*(.12f+15.f*k->area/room));
 else k->left+=clamp(full-k->left,-dt*.25f,dt*.06f);
}
// How hard the air pushes somebody standing at p, in metres a second a second.
static V airPull(const State& a,V p){
 const CabinAir* k=airOf(a);if(!k||!k->n||a.crashed||a.grounded)return {};
 const float inside=150*__builtin_sqrtf(k->left),past=.31f*len(a.v);V wind={};
 for(int i=0;i<k->n;i++){
  const V d=k->gate[i]-p;const float r=len(d),A=k->size[i];if(r<.05f)continue;
  const float near_=A/(A+6.2832f*r*r),along=mn(.34f,.7f*A/k->cross_)/(1+r*.16f);wind+=d*((inside*(near_+along)+past*near_*1.4f)/r);
 }
 const float v=len(wind);return limit(wind*(.0112f*v),130);
}
