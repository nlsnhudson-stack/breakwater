// The fighter's own weapons: a cannon in the port shoulder and a guided missile
// under each wing. A missile leaves its rail, turns after what the nose was
// pointing at, and is back on the rail a few seconds later.
namespace Arsenal {
struct Rails {int gone[2],shot,side;};
static Rails rails[2];
constexpr int reload=200;
static int railJoint(const Flight::State& a,int side){
 auto& m=Flight::fleet[a.model];int part=side?3:2;
 for(U j=0;j<m.spec.joints;j++)if(m.joint[j].role==4&&m.joint[j].parent==part)return int(j);
 return -1;
}
static bool fighter(const Flight::State& a){return a.exists&&!a.crashed&&Flight::single[a.model]&&railJoint(a,0)>=0;}
static bool loaded(const Flight::State& a,int side){int j=railJoint(a,side);return j>=0&&!a.piece[side?3:2].away&&!Flight::Systems::lost(a,U(j));}
// The nearest other aircraft in front of the nose.
static int lock(const Flight::State& a){
 V f=-a.orient().z;int best=-1;float score=0;
 for(int i=0;i<Flight::totalPlanes();i++){
  auto& b=Flight::at(i);if(&b==&a||!b.exists||b.crashed)continue;
  V d=b.p-a.p;float l=len(d),c=dot(d,f)/mx(1,l);if(l<30||l>2200||c<(len(b.v)<40||b.p.y<Flight::fleet[b.model].spec.height+6?.994f:.955f))continue;
  float s=c-l*.00002f;if(best<0||s>score){best=i;score=s;}
 }
 // Nothing may stand in the way.
 if(best>=0){auto& b=Flight::at(best);V d=b.p-a.p;float l=len(d);if(trace(a.p+f*(Flight::length(a.model)*.55f),norm(d),l,&a).dist<l-Flight::length(b.model)*.6f-20)return -1;}
 return best;
}
static void railStep(Flight::State& a,int who){
 auto& r=rails[who];
 for(int k=0;k<2;k++){
  int j=railJoint(a,k);if(j<0||!Flight::Systems::lost(a,U(j)))continue;
  if(!r.gone[k]||simTick<r.gone[k])r.gone[k]=simTick;
  if(simTick-r.gone[k]<reload||a.piece[k?3:2].away)continue;
  a.spar[1].station=float(U(a.spar[1].station)&~(1u<<j));r.gone[k]=0;Audio::cue(Audio::ChargeSet,a.p,.5f);
 }
}
static void missile(Flight::State& a,int who){
 int side=rails[who].side;if(!loaded(a,side))side^=1;
 if(!loaded(a,side)){notice("Loading missiles");return;}
 if(a.grounded){notice("Take off to fire missiles");return;}
 int slot=0;for(int i=0;i<12;i++)if(!rockets[i].live){slot=i;break;}else if(rockets[i].born<rockets[slot].born)slot=i;
 int j=railJoint(a,side);auto q=a.orient();V f=-q.z,at=a.p+q.rotate(Flight::fleet[a.model].joint[j].pivot);
 Meet m=trace(a.p+f*(Flight::length(a.model)*.55f),f,1800,&a);int target=lock(a);
 auto& r=rockets[slot];r={at+f*1.5f,f,len(a.v)+30,simTick,who,&a,true};
 r.guided=true;r.target=target;r.aim=m.row!=-1?m.p:a.p+f*1800;
 a.spar[1].station=float(U(a.spar[1].station)|(1u<<j));rails[who].gone[side]=simTick;rails[who].side=side^1;
 for(int i=0;i<3;i++)puff({at-f*(1.6f+i),.5f,0xc9c5bd,PuffVisualOnly|257u,a.v*.6f-f*(8.f+3*i)});
 puff({at-f*1.4f,.5f,0xffa04a,PuffVisualOnly|PuffSpark|4u,a.v-f*20.f});
 Audio::cue(Audio::RocketFire,at,1);jolt(a.p,6,.3f);
 char line[80];if(target>=0){sprintf(line,"Missile away    /    Locked on %s",Flight::name(Flight::at(target).model));notice(line);}else notice("Missile away");
}
static void cannon(Flight::State& a,int who){
 auto& r=rails[who];if(simTick-r.shot<4)return;r.shot=simTick;
 auto q=a.orient();V f=-q.z,from=a.p+q.rotate(V{-1.03f,.86f,-1.6f});
 float x=6.2831853f*dice(U(simTick),91),b=.0022f*dice(U(simTick),17);
 V dir=norm(a.p+f*700-from);dir=norm(dir+q.x*(cosf(x)*b)+q.y*(sinf(x)*b));
 Meet m=trace(from,dir,1100,&a);
 tracers[tracerAt]={from,m.p,simTick};tracerAt=(tracerAt+1)%24;
 Audio::cue(Audio::GunShot,from,1);Render::GPU::glare(from+dir*.5f,.5f,(simTick-1+Phys::blend)/60.f,1);
 if(m.row==-1)return;
 strike(m,.62f,.5f,1,.4f);puff({m.p+m.n*.1f,.4f,m.row==-13?0x8b8177u:paint(m),PuffVisualOnly|stuff(m),m.n*6.f+dir*-2.f});
 puff({m.p+m.n*.1f,.4f,0xffc861u,PuffVisualOnly|PuffSpark|4u,m.n*7.f});
}
static void steer(Rocket& r){
 V to=r.aim;
 if(r.target>=0){auto& b=Flight::at(r.target);if(r.target<Flight::totalPlanes()&&b.exists){float t=len(b.p-r.p)/mx(60,r.speed);to=b.p+b.v*mn(t,2.5f);}else r.target=-1;}
 V want=to-r.p;float l=len(want);if(l<8||(r.target<0&&dot(want,r.dir)<0))return;
 want=want*(1/l);float c=clamp(dot(want,r.dir),-1,1),turn=.034f;
 V side=want-r.dir*c;float s=len(side);if(s<.0001f)return;
 r.dir=s<turn&&c>0?want:norm(r.dir+side*(turn/s));
}
}
namespace Flight {
void weapons(State& a,int who,bool gun,bool shot){
 if(!Arsenal::fighter(a))return;
 if(gun&&!a.grounded)Arsenal::cannon(a,who);
 if(shot)Arsenal::missile(a,who);
}
void reloadRails(){for(int i=0;i<2;i++){auto* a=aboard(i);if(a&&a->exists&&single[a->model])Arsenal::railStep(*a,i);}
 // One left standing with an empty rail is ready again when it is next flown.
}
}
