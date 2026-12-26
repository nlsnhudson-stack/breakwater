// Somebody who is in the tail when it comes off goes with it. The tail, and the
// length of cabin that sometimes breaks off ahead of it, are bodies of their own,
// and whoever stands in one is moved, looks out and uses their hands in its frame,
// with everything that is still bolted in there. The torn end is open.
static int pieceNow; // which piece whoever is being dealt with stands in; 0 is the front
static bool elsewhere(const State& a,float z){return a.snapped&&shellOwner(a,z)!=pieceNow;}
// How far the cabin goes in that piece, fore and aft.
static void reachOf(const State& a,int part,float& lo,float& hi){
 lo=cabin[a.model].z0;hi=cabinEnd[a.model];if(!a.snapped)return;const auto& bay=a.piece[aftBay];
 if(!part)hi=mn(hi,a.seam);else if(part==aftBay){lo=mx(lo,a.seam);hi=mn(hi,bay.hi);}else lo=mx(lo,bay.away?bay.hi:a.seam);
}
// How far off the nearest part of it is, in however many parts it lies.
static float awayFrom(const State& a,V eye){
 float d=len(a.p-eye);if(a.snapped){if(a.piece[1].away)d=mn(d,len(a.piece[1].p-eye));if(a.piece[aftBay].away)d=mn(d,len(a.piece[aftBay].p-eye));}return d;
}
struct Berth {const State* of;int part,known,age;};static Berth berth[2];
static int pieceOf(const State& a,int who){const auto& b=berth[who==1?1:0];return b.of==&a&&a.snapped&&a.piece[b.part].away?b.part:0;}
// While one of these lasts, the aircraft is where that piece of it is.
struct InPiece {
 State& a;V p,v,omega;float yaw,pitch,bank;int was;
 InPiece(const State& s,int part):a(const_cast<State&>(s)),p(s.p),v(s.v),omega(s.omega),yaw(s.yaw),pitch(s.pitch),bank(s.bank),was(pieceNow){
  if(!part||part==was||!s.piece[part].away)return;const auto& b=s.piece[part];const V arm=b.orient().rotate(-b.pivot);
  a.p=b.p+arm;a.v=b.v+cross(b.omega,arm);a.omega=b.omega;a.yaw=b.yaw;a.pitch=b.pitch;a.bank=b.bank;pieceNow=part;
 }
 ~InPiece(){a.p=p;a.v=v;a.omega=omega;a.yaw=yaw;a.pitch=pitch;a.bank=bank;pieceNow=was;}
 InPiece(const InPiece&)=delete;
};
// How fast the middle of it goes. Its spin is no push on anybody.
static V carried(const State& a){return pieceNow?a.piece[pieceNow].v:a.v;}
// Something has come off since last time: which side of the break are they on?
static void takeSides(State& a,int who){
 auto& s=a.walkers[who];auto& b=berth[who];const int now=!a.snapped?0:a.piece[aftBay].away?2:1;
 // An earlier moment brought back is looked at afresh.
 const bool same_=b.of==&a&&a.age>=b.age&&a.age<b.age+4;b.age=a.age;if(same_&&b.known==now)return;
 const int was=same_?pieceOf(a,who):0;b={&a,0,now,a.age};if(!now||s.outside)return;
 const float z=(s.local+stanceUp(a,who)*.8f).z;int k=shellOwner(a,z);if(k&&!a.piece[k].away)k=0;
 if(k){float lo,hi;reachOf(a,k,lo,hi);if(hi-lo<.6f)k=0;}
 b.part=k;if(k&&k!=was){s.lastVelocity=a.piece[k].v;if(!who)notice("The tail has come off    /    Space lets go");}
}
