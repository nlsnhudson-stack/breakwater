// A ship from the side, a hole in it, and time passing.
namespace FleetQA {
namespace M=Live::Marine;
namespace Hull=Actors::Hull;
using BellQA::check;
static void waitFrames(int n){
 for(int i=0;i<n;i++){tick();eventCount=0;}
}
static Camera broadside(int j,float sign=1){
 auto& b=M::fleet.boats[j];float l=M::Kit::length[M::type(j)],h=M::Kit::height[M::type(j)];
 V p=b.m.p;
 Camera c=look(p+M::xyz(b,{l*.68f,h+2+l*.23f,sign*(l*1.46f+2)}),p+V{0,h*.37f,0});
 c.tanHalfY=.48f;return c;
}
static void hole(int j,float r){
 auto& b=M::fleet.boats[j];int k=M::type(j);
 V e=b.m.p+M::xyz(b,{1,.132f,M::Kit::beam[k]+3.6f});
 Camera sight=look(e,e-Actors::Helm::right(b.m.dir));
 pointCamera(sight,false,true);
 logline("BOAT RAY %d slot=%d result=%d distance=%.3f",k,j,aimRow,aimDist);
 check(aimRow==M::tag(j),"marine aim selects live hull");
 Toy::selected=1;check(Toy::use(r),"play pulse");waitFrames(3);
 check(b.damage.count&&b.freeHull,"vessel now damaged");
}
}
