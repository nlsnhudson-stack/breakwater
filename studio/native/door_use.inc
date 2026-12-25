// Opening and shutting doors. Each one is journalled like every other change,
// so saved games and replays put the doors back as they were.
int execute(Command,bool);
namespace Doors {
using namespace ::Doors;
static bool valid(const Command& c){
 return c.id==-14&&streetMode&&c.mode>=0&&c.mode<n&&(c.energy==0||c.energy==1)&&c.strength==0&&
  dot(c.d,c.d)==0&&len(c.p-all[c.mode].hinge)<4;
}
static int apply(const Command& c,bool remember){
 if(!valid(c)||(remember&&(replay||numEdits>=maxEdits())))return 0;
 Door& d=all[c.mode];bool shut=c.energy>.5f;
 if(d.now==shut||broken(d))return 0;
 for(int i=0;i<nBusy;i++)if(busy[i]==c.mode){settle(i);break;}
 if(nBusy==BUSY)settle(0);
 for(int k=0;k<d.count;k++){
  int from=row(d,k,!shut),to=row(d,k,shut);
  Phys::dropSupport06(-2-from);edited(from);edited(to);removed[from]=1;Phys::anchored[from]=0;
  removed[to]=0;veil[to-veilFirst]|=1;
 }
 d.now=shut;d.began=simTick;busy[nBusy++]=c.mode;
 Phys::dirty=true;stir(d.hinge);
 if(mapMode)SoundScene::tap(6,d.hinge,.35f,shut?.95f:1.1f);else Audio::cue(Audio::Settle,d.hinge,.16f);
 if(remember)edits[numEdits++]=c;
 return 1;
}
static void step(){
 for(int i=nBusy;i--;){
  const Door& d=all[busy[i]];
  if(simTick-d.began<duration(d))continue;
  if(mapMode){if(d.now)SoundScene::tap(5,d.mid,.55f,.8f);}else if(d.now)Audio::cue(Audio::StreetContact,d.mid,.13f);
  V at=d.hinge;settle(i);stir(at);
 }
}
// Nobody is shut in a door, and rubble keeps it from closing.
static bool blocked(const Door& d,bool shut){
 for(int k=0;k<d.count;k++){
  const Box& b=boxes[row(d,k,shut)];V h=b.s*.5f;
  for(int who=0;who<=int(split);who++){
   const User& u=who?guest:user;if(u.mode!=1)continue;
   V q=u.eye-V{0,.8f,0};
   if(ab(q.x-b.p.x)<h.x+.262f&&ab(q.y-b.p.y)<h.y+.85f&&ab(q.z-b.p.z)<h.z+.262f)return true;
  }
  if(mx(h.x,mx(h.y,h.z))>.1f&&Phys::overlap(b.p,h*.94f))return true;
 }
 return false;
}
static V leaf(const Door& d){return d.now?d.mid:turned(d,d.mid,d.swing*1.5707963f);}
// The door someone is facing, close enough to reach.
static int facing(const User& u){
 if(!streetMode||!n||u.mode!=1)return -1;
 V f=forward(u.yaw);int best=-1;float score=1e9f;
 near(u.eye,6,[&](int i){
  const Door& d=all[i];V v=d.hinge-u.eye;
  if(ab(v.x)>3.2f||ab(v.z)>3.2f||ab(d.mid.y-u.eye.y+.6f)>1.4f)return;
  v=leaf(d)-u.eye;v.y=0;float r=len(v);if(r>2.15f)return;
  float c=r<.3f?1:dot(v,f)/r;if(c<.5f)return;
  float s=r+1.8f*(1-c);if(s<score){score=s;best=i;}
 });
 if(best<0||broken(all[best]))return -1;
 // Not through a wall.
 V to=leaf(all[best]);to.y=mn(to.y+.35f,u.eye.y);V v=to-u.eye;float r=len(v),reach=r;V normal;
 if(r>.2f){
  int hit=ray(u.eye,v*(1/r),reach,normal);bool own=hit<0&&hit!=-2;
  for(int k=0;!own&&k<all[best].count;k++)own=row(all[best],k,all[best].now)==hit;
  if(!own&&reach<r-.12f)return -1;
 }
 return best;
}
static bool use(const User& u){
 int i=facing(u);if(i<0)return false;
 bool shut=!all[i].now;
 if(blocked(all[i],shut)){notice("Something is in the way of the door");return true;}
 Command c={};c.tick=simTick;c.id=-14;c.p=all[i].mid;c.energy=shut;c.mode=i;
 if(!execute(c,true))notice("This door is stuck");
 return true;
}
}
