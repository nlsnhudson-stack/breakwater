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
 BedAudio::Loop steelDrag,stoneDrag;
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
  metal=steel?1.f:soft?.025f:.13f;rate=(steel?.83f:soft?.39f:.55f)+.41f*speed;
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
   if(mapMode){
    float grit=stoneDrag.next(BedAudio::StoneDrag,rate);
    float steel=steelDrag.next(BedAudio::MetalDrag,rate);
    float drag=1.52f*(grit+metal*(steel-grit));
    l[i]+=drag*approach(left,a,a>left?.0013f:.00024f);
    r[i]+=drag*approach(right,b,b>right?.0013f:.00024f);
    continue;
   }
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
   float body=(.52f*sheet+(.14f+.40f*metal)*burr+metal*(.51f*scrape+.25f*whine))*force;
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
 bool soil=m==1,leaves=m==8;
 bool yielding=m==6||m==7||soil||leaves,rigid=flags&(256u|4096u);
 float speed=s.v.x,drag=s.v.y,mass=s.v.z;
 float weight=__builtin_sqrtf(mass);
 float normal=speed*(.34f+.66f*weight),slide=drag/(drag+8.f);
 float strength=normal/(normal+10.f);
 float body=strength*(pane?.23f:leaves?.10f:soil?.32f:yielding?.46f:post?.76f:rigid?1.12f:1.f);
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
  if(mapMode&&!pane&&!yielding&&normal>5){
   float crush=clamp((normal-5)*.085f,0,1);
   Sound material=post||vehicle?CrushMetal:m==3?CrushBrick:CrushConcrete;
   // Let the material lead at speed. Leave a separate chassis hit for the suspension.
   float weight=material==CrushBrick?1.37f:material==CrushMetal?1.17f:1.09f;
   play(material,s.p,weight*strength*crush,0,1.06f-.17f*crush+.09f*(tune-1),true);
   punch*=1-.61f*crush;
   strength*=1-.61f*crush;
  }
  play(Fender,s.p,(.24f+1.13f*strength)*(1-.84f*strength)*(pane?.35f:1.f),0,tune,true);
  if(normal>2.24f)play(Chassis,s.p,(post||yielding?.91f:1.32f)*punch,.003f,tune,true);
  float fold=clamp((normal-4.45f)/14.f,0,1);
  if(fold>.01f)play(Pleat,s.p+across*.41f,fold*(vehicle?1.15f:yielding?.27f:post?.57f:rigid?.61f:.99f)*punch,.009f+.008f*roll(),tune,true);
  if(vehicle&&normal>6){
   play(Chassis,s.p-across*1.2f,.69f*strength,.079f+.039f*roll(),tune*.79f);
   play(Bonnet,s.p-across*.7f,1.35f*strength,.024f,tune*.94f);
  }else if(post){
   play(Rail,s.p,.69f*strength,0,flags&1024u?.97f:.76f);
   if(normal>6)play(Rip,s.p,.67f*strength,.016f,.91f);
  }
  else if(leaves){
   // A bumper pushes through the hedge before individual branches snap.
   play(Brush,s.p,1.1f*strength,0,1.12f);
   if(normal>9)play(Splinter,s.p+across*.6f,.29f*strength,.074f,1.39f);
  }else if(yielding){
   play(soil?Earth:Splinter,s.p,1.55f*strength,.003f,soil?.72f:1.08f);
   if(normal>7)play(soil?Gravel:Wood,s.p+across*.8f,.68f*strength,.061f,soil?.59f:.79f);
   if(!soil&&normal>11)play(Joists,s.p-across,.47f*strength,.047f,1.31f);
  }
  else if(!pane){
   play(Kerb,s.p,(m==3?.54f:m==2?.69f:.96f)*strength,0,tune);
   if(normal>4)play(m==3?Brick:Stone,s.p,1.04f*strength,.009f,m==3?1.14f:m==2?.59f:.76f);
   if(normal>6.6f)play(m==3?Mortar:Gravel,s.p+across*.81f,.84f*strength,.036f+.02f*roll(),1.16f);
  }
  if(normal>14&&!pane&&!yielding&&!vehicle&&!post){
   play(m==3?Flurry:Grind,s.p+across,.48f*strength,.083f,m==3?1.22f:.81f);
  }
  if(normal>11.5f&&!pane&&!yielding){
   play(m==3?Brick:post||vehicle?Metal:Stone,s.p-across*1.47f,.38f*strength,.126f+.08f*roll(),m==3?1.07f:.94f);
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
