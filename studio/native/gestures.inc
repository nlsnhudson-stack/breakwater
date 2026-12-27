// What people do with their faces and their hands, whoever and wherever they
// are: in the street, on a train, on a ship or strapped into an airliner.
// Everything here is worked out from the time and the person alone.
namespace Figures {
enum Mood:U {Calm,Happy,Talking,Laughing,Scared,Shocked,Cross,Sad,Hurt,Straining,Chewing,Curious,Asleep};
static float wave(float t,float rate,float at=0){return sinf(t*rate+at);}
// 0 to 1 and back: up over `rise` of the turn, held for `hold`, then down again.
static float beat(float u,float from,float rise,float hold,float fall){u-=fl(u);u-=from;if(u<0)return 0;if(u<rise)return ramp(0,rise,u);u-=rise;if(u<hold)return 1;return 1-ramp(0,fall,u-hold);}
static float each(U seed,int k){return Phys::noise(seed*31u+U(k)*7919u);}
static void feel(Stance& s,Mood m,float t,U seed,float k=1){
 const float a=t+seed%61,own=each(seed,3);
 // Lips keep time with words, and stop between them.
 const float say=mx(0,wave(a,11.f+3*own)*.6f+wave(a,17.3f,own*6)*.5f)*ramp(-.35f,.15f,wave(a,1.7f)+.4f*wave(a,.63f,2));
 auto to=[&](float mouth,float smile,float brow,float slant,float lids){s.mouth+=(mouth-s.mouth)*k;s.smile+=(smile-s.smile)*k;s.brow+=(brow-s.brow)*k;s.slant+=(slant-s.slant)*k;s.lids+=(lids-s.lids)*k;};
 s.twistFace*=1-k;s.clench*=1-k;
 auto act=[&](FacePose id,float breath=0.f){
  const auto& p=portraits[actingStyle(seed)].poses[id];
  to(clamp(p.mouth+breath,0,1),p.smile,p.brow,p.slant,p.lids);
  s.twistFace+=p.twistFace*k;s.clench+=p.clench*k;
  // Preserve tracking and glances. Let eyes drift in the absence of a target.
  s.gaze=clamp(s.gaze+p.gaze*k*(1-ab(s.gaze)),-1,1);
  s.above=clamp(s.above+p.above*k*(1-ab(s.above)),-1,1);
 };
 switch(m){
 case Happy:act(PoseRelief,.05f*wave(a,.5f));break;
 case Talking:to(.10f+.62f*say,.25f+.35f*wave(a,.7f,own*5),.20f+.35f*mx(0,wave(a,1.9f)),.15f*wave(a,.9f),0);break;
 case Laughing:act(PoseLaugh,.30f*(ab(wave(a,9))-.5f));s.nod-=.14f*k;s.lean+=.05f*k*wave(a,9);for(auto& x:s.shrug)x+=.10f*k*ab(wave(a,9));break;
 case Scared:act(PoseFear,.10f*wave(a,2.3f+own)+.035f*wave(a,13));break;
 case Shocked:act(PoseShock);break;
 case Cross:act(PoseAnger,.45f*say);break;
 case Sad:act(PoseGrief);break;
 case Hurt:act(PoseHurt,.07f*wave(a,2.1f));break;
 case Straining:to(.14f,-.45f,-.45f,-.35f,.35f);break;
 case Chewing:to(.05f+.13f*ab(wave(a,6.5f)),.15f,.10f,0,.05f);break;
 case Curious:to(.10f,.05f,.75f,.10f,-.12f);break;
 case Asleep:to(.16f+.10f*ramp(0,1,wave(a,1.2f)),0,-.10f,.20f,1);break;
 default:act(PoseNormal);break;}
}
// The eyes get there before the head does.
static void glance(Stance& s,float yaw,float nod,float eyes=1){s.yaw=yaw;s.nod=nod;s.gaze=clamp(yaw*1.3f,-1,1)*eyes;s.above=clamp(-nod*1.2f,-1,1)*eyes;}
// Look at something `side` radians round to the right and `up` radians over the eyes.
static void lookTo(Stance& s,float side,float up,float k){side=clamp(side,-1.25f,1.25f);up=clamp(up,-.6f,.7f);s.yaw+=(side*.80f-s.yaw)*k;s.nod+=(-up*.75f-s.nod)*k;s.gaze+=(clamp(side*.5f,-.7f,.7f)-s.gaze)*k;s.above+=(clamp(up,-.7f,.7f)-s.above)*k;}
// ---- Out of their wits ---------------------------------------------------------
// Running for it: five ways, all with the face to match.
static void bolt(Stance& k,float t,U seed,float phase){
 const int way=seed%6;const float a=t+seed%53;
 if(way==0||way==5)for(int j=0;j<2;j++){const float u=a*(10.5f+j)+j*2.4f;reach(k,j,{.14f+.10f*sinf(u*.7f),1.72f+.09f*sinf(u),.24f+.13f*cosf(u*1.3f)},.9f,.5f*sinf(u),.05f);} // arms in the air, waving
 else if(way==1){for(int j=0;j<2;j++)reach(k,j,{.060f,1.690f,.170f},.9f,.3f,.45f);} // hands clamped to the head
 else if(way==2){for(int j=0;j<2;j++){const float u=phase+j*3.14159f;reach(k,j,{.44f+.05f*sinf(u),1.40f+.10f*cosf(u*2),.13f},.35f,1.2f,.05f);}k.lean+=.08f;} // hands out in front
 else if(way==3){k.arm[0]*=1.35f;k.arm[1]*=1.35f;k.lean+=.10f;} // head down, elbows pumping
 // Everybody looks round now and then, some hardly at anything else.
 const float turn=beat(a*(way==4?.42f:.20f),0,.08f,way==4?.22f:.10f,.10f);if(turn>0){const float o=seed&8?1.f:-1.f;k.yaw+=(1.15f*o-k.yaw)*turn;k.twist+=.30f*o*turn;k.gaze+=(o-k.gaze)*turn;}
 feel(k,Scared,t,seed);
}
// Standing and staring: `d` is how far off it is.
static void stare(Stance& k,float t,U seed,float d,bool hands){
 const float a=t+seed%53,sway=.012f*sinf(a*2.3f);
 if(hands)switch(seed%7){
 case 0:for(int j=0;j<2;j++)reach(k,j,{.075f,1.665f+sway,.150f},.95f,.3f,.40f);break;          // hands to the head
 case 1:for(int j=0;j<2;j++)reach(k,j,{.170f,1.560f+sway,.045f},.55f,.5f,.35f);break;          // hands over the mouth
 case 2:reach(k,1,{.140f,1.735f,.085f},.95f,1.3f,.05f);break;                                  // shading the eyes
 case 3:reach(k,1,{.205f,1.370f+sway,.020f},.7f,.4f,.25f);break;                               // hand on the heart
 case 4:{const float u=beat(a*.23f,.1f,.08f,.35f,.12f);Stance g=k;reach(g,1,{.45f,1.50f+.02f*sinf(a*7),.16f},.3f,.6f,.1f);k=mix(k,g,u);break;}
 case 5:for(int j=0;j<2;j++)reach(k,j,{.33f,1.28f+sway,.30f},.55f,-1.1f,.05f);break;           // what on earth
 default:break;}
 k.lean+=.03f*sinf(a*.7f);glance(k,.10f*sinf(a*.9f),-.06f-.10f*ramp(60,15,d));
 feel(k,d<45?Shocked:seed&2?Shocked:Curious,t,seed);if(seed%5==0)feel(k,Talking,t,seed,ramp(.2f,.6f,sinf(a*.8f)));
}
// In a seat with a belt on: `fear` from a first glance to blind panic. `bump` shakes them.
static void seatPanic(Stance& k,float t,U seed,float fear,float bump){
 const int way=seed%8;const float a=t*(1+.25f*each(seed,9))+seed%53,f=ramp(.12f,.55f,fear),wild=ramp(.45f,.95f,fear);
 // First they look about; then they hold on; then there is no holding them.
 const float look=sinf(a*.9f)+.5f*sinf(a*2.3f+1);k.yaw+=(.95f*ramp(.2f,.9f,ab(look))*(look<0?-1:1)-k.yaw)*f*(1-.5f*wild);k.gaze+=(look*.7f-k.gaze)*f;
 Stance g=k;
 for(int j=0;j<2;j++){reach(g,j,{.20f,1.045f,.235f},.55f,1.3f,1.0f);g.shrug[j]=.18f;}g.lean=-.06f; // both arm rests
 k=mix(k,g,f);if(wild<=0){feel(k,fear>.3f?Scared:Curious,t,seed,ramp(.05f,.3f,fear));return;}
 g=k;const float q=a*9.5f;
 if(way==0||way==1||way==6)for(int j=0;j<2;j++){const float u=q*(1+.12f*j)+j*2.1f;reach(g,j,{.13f+.09f*sinf(u*.8f),1.70f+.12f*sinf(u),.25f+.15f*cosf(u*1.15f)},.95f,.7f*sinf(u*.9f),.05f);g.shrug[j]=.25f;g.lean=-.05f+.08f*sinf(q*.4f);}  // flailing
 else if(way==2||way==7){for(int j=0;j<2;j++)reach(g,j,{.130f,1.700f,.095f},.5f,.4f,.7f);g.lean=.95f;g.nod=.55f;}                                 // braced, head down
 else if(way==3){for(int j=0;j<2;j++)reach(g,j,{.070f,1.690f,.165f},.95f,.3f,.45f);g.nod=-.10f;g.lean=.10f*sinf(q*.35f);}                       // hands on the head
 else if(way==4){for(int j=0;j<2;j++){reach(g,j,{.235f,1.395f,.012f},.5f,.1f,.15f);}g.nod=.22f;g.above=.8f;g.lean=.05f*sinf(a*3);}               // praying
 else{reach(g,1,{.10f,1.50f,.34f},.9f,.3f,.2f);reach(g,0,{.29f,1.52f+.08f*sinf(q),.24f},.7f,.6f*sinf(q),.05f);g.yaw=.8f*(seed&16?1:-1);}        // clinging to whoever is next door
 k=mix(k,g,wild);feel(k,way==4&&fear<.9f?Sad:Scared,t,seed);if(way==2||way==7)k.lids=wild;
 k.sway+=bump*.10f*sinf(a*21);k.lean+=bump*.10f*sinf(a*17+1);k.nod+=bump*.12f*sinf(a*19+2);
}
// ---- In company, at table, in the shops -------------------------------------------
// A cup in the right hand: up, a sip with the head back, down to the table, and a moment's peace.
static float sip(Stance& k,float t,U seed,V rest){
 const float u=t*(.085f+.03f*each(seed,1))+each(seed,2),up=beat(u,.10f,.09f,.11f,.09f),tip=beat(u,.17f,.03f,.06f,.03f);
 reach(k,1,rest*(1-up)+V{.225f,1.545f,.055f}*up,.38f+.25f*up,.15f-.10f*up,.9f);k.wrist[1]=.30f*tip;k.nod+=(-.16f*tip-k.nod)*up;k.yaw*=1-up;feel(k,Calm,t,seed,up);k.lids+=.6f*tip;k.mouth=.12f*tip;
 const float ah=beat(u,.36f,.03f,.09f,.06f);feel(k,Happy,t,seed,ah);k.shrug[0]-=.03f*ah;k.shrug[1]-=.03f*ah;return up;
}
// Something to eat, a bite at a time.
static void bite(Stance& k,float t,U seed,V rest){
 const float u=t*.13f+each(seed,2),up=beat(u,.08f,.10f,.06f,.12f);reach(k,1,rest*(1-up)+V{.215f,1.530f,.050f}*up,.4f+.2f*up,.2f,.8f);feel(k,Chewing,t,seed,beat(u,.20f,.03f,.55f,.06f));k.mouth+=.55f*beat(u,.14f,.05f,.02f,.03f);
}
// Behind a newspaper: a page turned, a head shaken.
static void read(Stance& k,float t,U seed){
 const float u=t*.055f+each(seed,2),turn=beat(u,.4f,.05f,.02f,.06f),b=.005f*sinf(t*1.5f+seed%9);
 reach(k,0,{.30f,1.310f+b,.190f},.45f,-.15f,.9f);reach(k,1,V{.30f,1.310f+b,.190f}*(1-turn)+V{.36f,1.36f,-.06f}*turn,.45f,-.15f,.9f);k.nod=.20f;k.yaw=.16f*sinf(t*.9f+seed%7);k.gaze=.6f*sinf(t*.9f+seed%7);k.above=-.35f;
 const float tut=beat(u,.72f,.03f,.10f,.05f);k.yaw+=.18f*tut*sinf(t*9);feel(k,Cross,t,seed,tut*.7f);
}
// Holding forth, or listening to it. Two who face each other take it in turns.
static void converse(Stance& k,float t,U seed,bool first,bool hands){
 const float turn=sinf(t*.42f)+.35f*sinf(t*1.1f+1),mine=ramp(-.15f,.25f,first?turn:-turn),joke=beat(t*.045f,.60f,.03f,.08f,.05f),a=t+seed%23;
 if(hands&&mine>0){Stance g=k;const int style=seed%4;
  reach(g,1,V{.29f+.05f*sinf(a*3.7f),1.22f+.08f*sinf(a*3.1f)+.05f*sinf(a*7.3f),.12f+.08f*sinf(a*1.9f)},.5f,-.55f+.7f*sinf(a*2.1f),.15f);
  if(style!=1)reach(g,0,V{.28f-.04f*sinf(a*3.3f+1),1.20f+.07f*sinf(a*2.7f+2),.13f+.07f*sinf(a*1.7f)},.5f,-.5f+.6f*sinf(a*1.9f+1),.15f);
  if(style==2){const float p=beat(a*.21f,.2f,.05f,.12f,.08f);Stance h=g;reach(h,1,{.42f,1.44f+.03f*sinf(a*8),.10f},.4f,.6f,.35f);g=mix(g,h,p);}
  g.lean+=.05f*sinf(a*1.3f);g.twist+=.10f*sinf(a*1.1f);k=mix(k,g,mine*ramp(-.5f,.2f,sinf(a*.9f)));}
 k.yaw*=.25f;k.gaze*=.3f;k.nod=.02f+.06f*mine*sinf(a*3.1f)+(1-mine)*.10f*mx(0,sinf(a*4.6f))*ramp(.1f,.6f,sinf(a*.7f));k.cock+=.09f*sinf(a*.8f)*(1-mine)+.04f*mine*sinf(a*2.3f);
 feel(k,Talking,t,seed,mine);feel(k,seed%3?Happy:Curious,t,seed,(1-mine)*(.45f+.35f*sinf(a*.5f)));if(joke>0)feel(k,Laughing,t,seed,joke);
}
// Along the shelves with a basket: look, reach, read the label, and in it goes, or back it goes.
// Says whether there is something in the hand.
static bool shop(Stance& k,float t,U seed,bool basket){
 const float u=t*(.060f+.02f*each(seed,4))+each(seed,5);const U n=U(fl(u));const float high=1.10f+.46f*each(seed+n,6),side=.02f+.20f*each(seed+n,7);const bool keep=basket&&each(seed+n,8)<.62f;
 const float go=beat(u,.24f,.10f,.05f,.10f),see=beat(u,.42f,.08f,.18f,.08f),drop=beat(u,.68f,.07f,.05f,.09f);
 if(basket)reach(k,0,{.115f,1.085f,.215f},.55f,.45f,1.2f);k.yaw=.55f*sinf(t*.55f+seed%9)*(1-go)*(1-see);k.nod=.04f+.12f*sinf(t*.41f+seed%5);k.gaze=k.yaw;
 Stance g=k;reach(g,1,{.47f,high,side},.35f,.45f,.25f);g.lean=.10f+.10f*ramp(1.35f,1.15f,high);g.nod=(1.45f-high)*.6f;g.yaw=.25f*side;k=mix(k,g,go);
 g=k;reach(g,1,{.290f,1.345f,.045f},.4f,-1.05f,.7f);g.nod=.24f;g.yaw=.06f*sinf(t*2);g.above=-.3f;k=mix(k,g,see);
 if(drop>0){g=k;if(keep){reach(g,1,{.24f,1.06f,-.13f},.6f,.7f,.4f);g.twist=-.22f;g.nod=.30f;}else reach(g,1,{.47f,high,side},.35f,.45f,.25f);k=mix(k,g,drop);}
 feel(k,Curious,t,seed,see*.8f);if(keep)feel(k,Happy,t,seed,drop);else feel(k,Sad,t,seed,drop*.6f);const float w=u-fl(u);return w>.36f&&w<(keep?.78f:.80f);
}
// Nothing to do but wait: a look at the time, a tapped foot, a stretch, a yawn.
static void kill(Stance& k,float t,U seed){
 const float u=t*.048f+each(seed,2);const float watch=beat(u,.15f,.035f,.10f,.04f),yawn=beat(u,.52f,.05f,.11f,.06f),tap=beat(u,.76f,.02f,.16f,.02f);
 if(watch>0){Stance g=k;reach(g,0,{.265f,1.270f,.010f},.65f,.95f,.6f);g.nod=.30f;g.yaw=-.20f;g.gaze=-.3f;g.above=-.4f;k=mix(k,g,watch);feel(k,Cross,t,seed,watch*.45f);}
 if(yawn>0){Stance g=k;if(seed&4){for(int j=0;j<2;j++)reach(g,j,{-.02f,1.78f,.24f},1.1f,.4f,.9f);g.lean=-.12f;}else reach(g,1,{.185f,1.555f,.040f},.6f,.6f,.35f);g.nod=-.16f;k=mix(k,g,yawn);k.mouth+=(.85f-k.mouth)*yawn;k.lids+=(.95f-k.lids)*yawn;k.brow+=.7f*yawn;}
 if(tap>0){k.toe[1]+=.30f*tap*mx(0,sinf(t*13));k.foot[1]+=.10f*tap*mx(0,sinf(t*13));feel(k,Cross,t,seed,tap*.4f);}
}
static void dance(Stance& k,float t,U seed){
 const float b=t*7.6f,bar=fl(t*.302f+each(seed,3)*4);const int way=int(U(int(bar)+int(seed%7))%4u);const float s=sinf(b*.5f),up=ab(sinf(b*.5f)),dip=.860f-.050f*up;
 for(int j=0;j<2;j++){const float o=j?1.f:-1.f,lift=mx(0,s*o);leg(k,j,.02f+.10f*lift,ankleHigh+.10f*lift,dip,-.25f*lift);k.splay[j]=.06f;k.out[j]=.25f;}
 k.sink=hipHigh-dip;k.shift=-.045f*s;k.sway=.10f*s;k.hips=.20f*s;k.twist=-.25f*s;k.lean=.03f;k.nod=.10f*sinf(b);
 for(int j=0;j<2;j++){const float o=j?1.f:-1.f,u=s*o;
  if(way==0)reach(k,j,{.22f+.08f*u,1.28f+.10f*u,.20f},.8f,.5f,.9f);else if(way==1)reach(k,j,{.08f+.06f*u,1.76f+.05f*sinf(b),.22f},1.0f,.2f,.2f);
  else if(way==2){if(j)reach(k,1,s>0?V{.20f,1.80f,.34f}:V{.20f,1.06f,-.06f},.6f,.4f,.25f);else reach(k,0,{.02f,1.04f,.21f},1.1f,1.2f,.6f);}else reach(k,j,{.34f+.10f*u,1.24f-.08f*u,.10f},.6f,.3f,1.0f);}
 feel(k,Happy,t,seed);
}
}
