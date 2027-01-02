// How people carry themselves between one thing and the next. They ease off before
// they stop, turn no faster than a person can, step round on the spot, and lean into
// a start or a slope. Part of namespace Crowd (crowd.inc).
static float turnBy(V f,V to){return atan2f(f.x*to.z-f.z*to.x,f.x*to.x+f.z*to.z);} // plus is to their right
// Towards `want`, at most `rate` radians a tick. Gives how nearly they face it, 1 to -1.
static float turnTo(Soul& s,V want,float rate){
 want=level(want);if(flat2(want)<.5f)return 1;const float a=turnBy(s.f,want),by=clamp(a*.16f,-rate,rate),c=cosf(by),n=sinf(by);
 s.f=level(V{s.f.x*c-s.f.z*n,0,s.f.z*c+s.f.x*n});return cosf(a-by);
}
static bool way(V p,V dir,float reach,float& floor);
// Off the pace over a few steps. Nobody coasts through a wall or over an edge.
static void coast(Soul& s,float ease=.05f){
 if(s.pace<.03f||s.stuck||s.state==AtPost){s.pace=0;return;}
 s.pace=mx(0,s.pace-(s.pace>2?mx(ease,.10f):ease));const V q=s.p+s.f*(s.pace/60);float y;
 if(((s.pace>1.6f||(simTick+s.seed)%4==0)&&!way(s.p,s.f,.34f,y))||!body(q)){s.pace=0;return;}
 s.p=q;s.stride+=F::stride(s.pace/60,s.pace,s.look.tall);
}
// What the drawing goes by, felt once a tick whatever they are doing.
static void feelMotion(Soul& s){
 if(flat2(s.faced)<.5f){s.faced=s.f;s.paced=s.pace;return;}
 const float a=clamp(turnBy(s.faced,s.f),-.4f,.4f);s.turnRate+=(a*60-s.turnRate)*.22f;s.faced=s.f;if(s.pace<.3f)s.swivel+=ab(a);
 s.surge+=(clamp((s.pace-s.paced)*60,-9,9)-s.surge)*.13f;s.paced=s.pace;
 const float rise=s.pace>.3f?clamp((s.p.y-s.was.y)*60/s.pace,-.6f,.6f):0;s.hill+=(rise-s.hill)*.08f;
}
static void carriage(const Soul& s,F::Stance& k){
 using namespace F;if(s.state==AtPost&&seatPose(s.pose))return;
 k.lean+=clamp(s.surge*.030f,-.13f,.12f)+clamp(s.hill*.42f,-.10f,.20f);k.nod-=clamp(s.hill*.20f,-.08f,.10f);
 // Round on the spot: eyes, head, shoulders, and then the feet, one after the other.
 const float w=ramp(.35f,1.5f,ab(s.turnRate))*ramp(.34f,.12f,s.pace);if(w<=0)return;
 const float side=s.turnRate<0?-1.f:1.f,hip=hipHigh-k.sink-.012f*w,u=s.swivel*5.2f;
 for(int i=0;i<2;i++){const float up=mx(0,sinf(u+i*3.14159265f)),x=.015f+.07f*up*(i?1.f:.8f);Stance g=k;leg(g,i,x,ankleHigh+.065f*up,hip,-.30f*up,.20f*up);
  k.thigh[i]+=(g.thigh[i]-k.thigh[i])*w;k.knee[i]+=(g.knee[i]-k.knee[i])*w;k.foot[i]+=(g.foot[i]-k.foot[i])*w;k.toe[i]+=(g.toe[i]-k.toe[i])*w;k.out[i]+=.20f*w*up*(i==(side>0)?1.f:-.3f);}
 k.sink+=.012f*w;k.shift+=.022f*w*sinf(u);k.twist+=.14f*w*side;k.yaw+=(.42f*side-k.yaw)*w*.8f;k.gaze+=(.6f*side-k.gaze)*w*.8f;
}
