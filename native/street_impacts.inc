// Receives only contact snapshots. One strong hull strike can contain many
// individually breakable wall cells. Follow that local event while allowing
// a second impact elsewhere, a glass puncture, or continuous side scraping.
namespace StreetImpact {
struct Hit {
 V p;
 float peak;
 int wait,slide,pane;
};
static Hit previous;
static int acceptedSlides,acceptedGlass,suppressed;
// Friction is continuous while two surfaces remain in contact. A short
// loss of contact between adjacent rails must not restart an attack.
struct Friction {
 struct Mode {
  float band,low;
  float tick(float x,float k,float width){
   band+=k*(x-low-width*band);low+=k*band;return band;
  }
 };
 Mode panel,edge,ring,wire;
 V p;
 U seed;
 int hold,blocks;
 float amount,metal,rate,left,right,low,top,grain,vary,jitter,load;
 float random(){
  seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;
  return float(seed>>8)*(1.f/8388608.f)-1;
 }
 void touch(V point,float speed,bool steel,bool soft){
  p=point;hold=8;
  amount=speed*(soft?.079f:.19f);
  metal=steel?1.f:.48f;rate=.73f+.48f*speed;
 }
 void fill(float* l,float* r){
  if(!hold&&left<.00001f&&right<.00001f)return;
  if(!seed)seed=0x4e471c3bu;
  ++blocks;
  V v=p-view.eye;float d=mx(.1f,len(v)),pan=clamp(dot(v,view.right)/d,-1.f,1.f);
  float amp=hold?amount/(1+.037f*d):0;
  if(hold)--hold;
  float a=amp*__builtin_sqrtf(.5f-.38f*pan),b=amp*__builtin_sqrtf(.5f+.38f*pan);
  for(int i=0;i<N;i++){
   float x=random(),y=random();
   float flex=clamp(approach(vary,y,.00046f)*6,-.13f,.13f);
   float grit=clamp(approach(jitter,x,.0032f)*2.41f,-.19f,.19f);
   float dragging=approach(top,x,.42f),dust=dragging-approach(low,dragging,.064f);
   float texture=y-approach(grain,y,.61f);
   float k=rate*(1+flex+.29f*grit);
   float force=1+clamp(approach(load,y,.0027f)*9,-.42f,.31f);
   float sheet=panel.tick(x,.048f*k,.144f);
   float burr=edge.tick(y,.118f*k,.053f);
   float scrape=ring.tick(x,.182f*k,.035f);
   float whine=wire.tick(y,.274f*k,.067f);
   float body=(.52f*sheet+.54f*burr+metal*(.51f*scrape+.25f*whine))*force;
   float signal=body+1.04f*dust+.41f*texture;
   l[i]+=signal*approach(left,a,a>left?.0013f:.00024f);
   r[i]+=signal*approach(right,b,b>right?.0013f:.00024f);
  }
 }
};
static Friction friction;
static void step(){
 if(previous.wait)--previous.wait;
 if(previous.slide)--previous.slide;
 if(previous.pane)--previous.pane;
}
static bool near(V p,float radius=4.4f){
 V d=p-previous.p;return dot(d,d)<radius*radius;
}
static bool covered(V p){return (previous.wait||previous.slide)&&near(p);}
static void glass(V p,float strength){
 previous.pane=28;++acceptedGlass;
 V across=view.right*(dot(p-view.eye,view.right)>0?1.f:-1.f);
 Rubble::play(Rubble::Glazing,p,.38f+.64f*strength,.001f,1,true);
 Rubble::play(Rubble::Glazing,p-across*2,.23f+.16f*strength,.073f,.87f);
}
static void contact(Signal s){
 using namespace Rubble;
 if(len(s.p-view.eye)>185.f)return;
 const auto flags=U(s.material);
 int m=int(flags&255u);
 bool vehicle=flags&65536u,pane=m==5,post=m==4&&!vehicle;
 bool yielding=m==6||m==7||m==8,rigid=flags&(256u|4096u);
 float speed=s.v.x,drag=s.v.y,mass=s.v.z;
 float weight=__builtin_sqrtf(mass);
 float normal=speed*(.34f+.66f*weight),slide=drag/(drag+8.f);
 float strength=normal/(normal+10.f);
 float body=strength*(pane?.36f:yielding?.52f:post?.76f:rigid?1.12f:1.f);
 float tune=clamp(1.23f-.26f*strength-.122f*(weight-1),.72f,1.26f);
 bool same=near(s.p,6.f);
 bool brushing=speed<4.4f&&drag>speed*2.55f;
 bool hit=!brushing&&speed>.61f&&(!same||!previous.wait||normal>previous.peak*1.76f+2.7f);
 bool scrape=drag>2.6f&&drag>speed*.34f;
 bool shatter=pane&&speed>2.4f&&(!previous.pane||!same);
 if(!hit&&!scrape&&!shatter){++suppressed;return;}
 if(!same)previous={};
 previous.p=s.p;
 float side=dot(s.p-view.eye,view.right)>0?1.f:-1.f;
 V across=view.right*side;
 if(hit){
  previous.wait=13+int(9*body);previous.peak=normal;
  ++accepted[StreetContact];
  float punch=clamp(body+.055f,0,1);
  play(Fender,s.p,(.24f+1.13f*strength)*(1-.84f*strength)*(pane?.35f:1.f),0,tune,true);
  if(normal>2.24f)play(Chassis,s.p,(post||yielding?.91f:1.32f)*punch,.003f,tune,true);
  float fold=clamp((normal-4.45f)/14.f,0,1);
  if(fold>.01f)play(Pleat,s.p+across*.41f,fold*(vehicle?1.15f:yielding?.27f:post?.57f:rigid?.61f:.99f)*punch,.009f+.008f*roll(),tune,true);
  if(vehicle&&normal>6){
   play(Chassis,s.p-across*1.2f,.69f*strength,.079f+.039f*roll(),tune*.79f);
   play(Bonnet,s.p-across*.7f,1.35f*strength,.024f,tune*.94f);
  }else if(post)play(Rail,s.p,1.36f*strength,0,flags&1024u?1.06f:.9f);
  else if(yielding)play(m==8?Earth:Splinter,s.p,1.36f*strength,.003f,1.05f);
  else if(!pane){
   play(Kerb,s.p,(m==3?.94f:.77f)*strength,0,tune);
   if(normal>6.6f)play(m==3?Mortar:Gravel,s.p+across*.81f,.84f*strength,.036f+.02f*roll(),1.16f);
  }
  if(normal>11.5f&&!pane&&!yielding){
   play(m==3?Brick:Metal,s.p-across*1.47f,(m==3?.43f:.217f)*strength,.126f+.08f*roll(),m==3?1.07f:1.73f);
   play(m==3?Gravel:Shards,s.p+across*2.08f,(m==3?.59f:.255f)*strength,.194f+.12f*roll(),1.16f);
  }
 }
 if(shatter)glass(s.p,strength);
 if(scrape){
  if(!previous.slide)++acceptedSlides;else if(!hit)++suppressed;
  previous.slide=11;
  friction.touch(s.p,slide,vehicle||post,pane||yielding);
 }
}
}
