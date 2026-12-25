// A building brought down or blown open on a map, photographed as it goes and
// timed. blast.views holds: name, eye, target, lens, place struck, manner.
// Manner 0 takes the ground floor away, 1 is one charge, 3 is three of them.
namespace BlastQA {
static int nearest(V p){
 int best=0;float least=60*60;
 query(p,{14,9,14},[&](int row){const Box& b=boxes[row];const int id=b.group/100;if(!Phys::StreetBreak::building(id)||!(b.flags&256))return;const float q=Phys::dist2(p,b.p,b.s*.5f);if(q<least){least=q;best=id;}});
 return best;
}
// Walk over what is left from two sides, as a player would: straight at the
// middle and out again. Counts the ticks stood still and how rough the way was.
// Whatever lies as it could not lie, and what of the ruin hangs out over nothing.
static void audit(const char* name,int owner){
 V lo{1e9f,1e9f,1e9f},hi=-lo;for(int k=ownerStart[owner];k<ownerStart[owner+1];k++){const Box& b=boxes[ownerRows[k]];lo=Phys::least(lo,b.p-b.s*.5f);hi=Phys::most(hi,b.p+b.s*.5f);}
 const V mid=(lo+hi)*.5f;using namespace Phys;int n[5]={},seen=0,shown=0;V worst{};float most=0,big=0;
 for(int i=0;i<bodies.n;i++){if(!Mound::loose(bodies[i])||!bodies[i].asleep)continue;V way;const int f=Mound::flaw(i,way);++n[f];++seen;const float s=longest(bodies[i].half);big=mx(big,s);if(f&&s>most){most=s;worst=bodies[i].p;}
  if(f&&shown++<6)logline("AUDIT %s piece %d flaw=%d size=%.2f at %.1f %.1f %.1f lane=%d falls=%d",name,i,f,2*s,bodies[i].p.x,bodies[i].p.y,bodies[i].p.z,bodies[i].lane,bodies[i].falls);}
 logline("AUDIT %s of %d pieces: massive=%d on edge=%d tipping=%d jutting=%d, largest %.2f m",name,seen,n[1],n[2],n[3],n[4],2*big);
 int fixed=0,held=0,told=0;auto hangs=[&](V p,V h,int self){if(p.y-h.y<lo.y+.8f||2*mx(h.x,h.z)<1.8f||mn(h.x,h.z)<.22f)return false;for(int k=0;k<9;k++){const V q{p.x+h.x*.85f*(k%3-1),p.y-h.y-.05f,p.z+h.z*.85f*(k/3-1)};if(q.y-mx(floorY(q,30),Phys::floorOf(q,30,Phys::Any))<.8f)return false;}return true;};
 for(int k=ownerStart[owner];k<ownerStart[owner+1];k++){const int r=ownerRows[k];if(removed[r])continue;++fixed;const Box& b=boxes[r];if(hangs(b.p,b.s*.5f,-1)){++held;if(told++<5)logline("AUDIT %s ruin row %d hangs at %.1f %.1f %.1f size %.1f %.1f %.1f",name,r,b.p.x,b.p.y,b.p.z,b.s.x,b.s.y,b.s.z);}}
 for(int i=0;i<bodies.n;i++){auto& b=bodies[i];if(b.first<0||b.owner!=owner||!(b.pinned||b.core))continue;++fixed;if(hangs(b.p,b.ext,i)){++held;if(told++<9)logline("AUDIT %s ruin piece %d hangs at %.1f %.1f %.1f size %.1f %.1f %.1f pinned=%d",name,i,b.p.x,b.p.y,b.p.z,2*b.ext.x,2*b.ext.y,2*b.ext.z,b.pinned);}}
 logline("AUDIT %s ruin parts=%d hanging out=%d",name,fixed,held);
 const float w=.5f*mx(hi.x-lo.x,hi.z-lo.z);
 for(int k=0;k<3;k++){const float a=.8f+k*2.1f;Camera c=k<2||!most?look(V{mid.x+sinf(a)*(w+13),lo.y+9.5f,mid.z+cosf(a)*(w+13)},V{mid.x,lo.y+2,mid.z}):look(worst+V{5,3,5},worst);c.tanHalfY=.62f;for(int j=0;j<24;j++)render(c,false,0,0);char label[60];sprintf(label,"%s-heap%d",name,k);BellQA::frame(c,label);eventCount=0;}
}
static void climb(const char* name,int owner){
 V lo{1e9f,1e9f,1e9f},hi=-lo;for(int k=ownerStart[owner];k<ownerStart[owner+1];k++){const Box& b=boxes[ownerRows[k]];lo=Phys::least(lo,b.p-b.s*.5f);hi=Phys::most(hi,b.p+b.s*.5f);}
 const V mid=(lo+hi)*.5f;double worst=0;{Camera c=look(mid+V{30,22,30},mid);for(int k=0;k<30;k++)render(c,false,0,0);}
 for(int side=0;side<4;side++){
  const V f=side==0?V{1,0,0}:side==1?V{0,0,1}:side==2?V{-1,0,0}:V{0,0,-1};const float out=.5f*ab(dot(hi-lo,f))+15;
  if(!groundUser(V{mid.x,lo.y+.3f,mid.z}-f*out,1)){logline("CLIMB %s side=%d no ground",name,side);continue;}
  user.yaw=atan2f(f.x,-f.z);user.pitch=-.12f;V from=user.eye;int stuck=0,held=0,dodge=0;float up=0,rough=0,last=0,most=user.eye.y,jump=0;int k=0;
  for(;k<60*24&&dot(user.eye-from,f)<2*out;k++){
   const V was=user.eye;const float seen=user.eye.y+walkEase06[0];double t=now();user.mode=1;user.yaw=atan2f(f.x,-f.z);travel(1.f/60,dodge>0?.35f:1.f,dodge>0?(k/170%2?-1.f:1.f):0,false,false);t=1000*(now()-t);if(t>worst)worst=t;++simTick;
   const float dy=user.eye.y+walkEase06[0]-seen;stuck+=V{user.eye.x-was.x,0,user.eye.z-was.z}.x*f.x+(user.eye.z-was.z)*f.z<.004f;{const bool still=dot(user.eye-was,f)<.004f&&dodge<=0;held=still?held+1:0;if(held>12)dodge=26,held=0;else --dodge;}if(k){rough+=ab(dy-last);jump=mx(jump,ab(dy-last));}last=dy;up=mx(up,user.eye.y-from.y);
   if(k==60*7||(k==60*24-1&&side>1)){Camera c=look(user.eye,user.eye+forward(user.yaw,-.2f)*9);c.tanHalfY=.7f;char label[60];sprintf(label,"%s-climb%d",name,side);BellQA::frame(c,label);eventCount=0;}
  }
  if(stuck>900){const V p=user.eye-V{0,.8f,0}+f*.35f,h{.25f,.7f,.25f};int row=-1;query(p,h,[&](int i){const auto& b=boxes[i];if(!Terrain::ignore(i)&&ab(b.p.y-p.y)<b.s.y*.5f+h.y&&ab(b.p.x-p.x)<b.s.x*.5f+h.x&&ab(b.p.z-p.z)<b.s.z*.5f+h.z)row=i;});logline("CLIMB %s side=%d held by wall row=%d of building %d (this is %d), standing piece %d, loose piece %d",name,side,row,row<0?-1:boxes[row].group/100,owner,Phys::overlap(p,h,Phys::Standing),Phys::overlap(p,h,Phys::Loose));
   int told=0;for(int i=0;i<Phys::bodies.n&&told<4;i++){auto& b=Phys::bodies[i];if(b.first<0||!Phys::together(b.p-p,b.ext+h)||b.half.x<.03f)continue;++told;logline("CLIMB   near it: piece %d owner=%d material=%d size %.2f %.2f %.2f pinned=%d asleep=%d vehicle=%d at %.1f %.1f %.1f, eye %.1f %.1f %.1f",i,b.owner,b.material,2*b.ext.x,2*b.ext.y,2*b.ext.z,b.pinned,b.asleep,b.vehicle,b.p.x,b.p.y,b.p.z,user.eye.x,user.eye.y,user.eye.z);}}
  logline("CLIMB %s side=%d went=%.1f of %.1f in %d ticks, stood still %d, highest %.1f, rough %.4f jolt %.3f worst %.2f ms",name,side,dot(user.eye-from,f),2*out,k,stuck,up,rough/mx(1.f,float(k)),jump,worst);
 }
 user.mode=0;
}
static void all(){
 BellQA::mapStart();H f=openf("blast.views");if(!valid(f))fail("blast.views missing");
 static char text[4000];U n=mn(3999u,U(GetFileSize(f,nullptr)));get(f,text,n);closef(f);text[n]=0;
 const bool pictures=!opt("--quick");
 for(char* q=text;*q;){
  char name[40];int manner;float v[10];
  if(sscanf(q,"%39s %f %f %f %f %f %f %f %f %f %f %d",name,v,v+1,v+2,v+3,v+4,v+5,v+6,v+7,v+8,v+9,&manner)==12){
   Camera c=look(BellQA::local({v[0],v[1],v[2]}),BellQA::local({v[3],v[4],v[5]}));c.tanHalfY=v[6];const V at=BellQA::local({v[7],v[8],v[9]});
   user.mode=0;user.eye=c.eye;for(int k=0;k<20;k++){tick();eventCount=0;}
   // Manner 8: a second and a half of machine gun, and what hangs about after.
   if(manner==8){c=look(c.eye,at);c.tanHalfY=v[6];Arsenal::seats[0]={};for(int k=1;k<=240;k++){tick();user.mode=0;user.eye=c.eye;if(k<90&&k%6==0)Arsenal::shoot(0,c,nullptr);const int puffs=eventCount;render(c,false,0,0);SwapBuffers(dc);eventCount=0;if(k%30==0)logline("BLAST %s gun k=%d puffs=%d shown=%d",name,k,puffs,Render::GPU::visibleBursts);if(k==20||k==50||k==86||k==110||k==150||k==230){char label[60];sprintf(label,"%s-%03d",name,k);BellQA::frame(c,label);eventCount=0;}}while(*q&&*q!='\n')++q;if(*q)++q;continue;}
   // Manner 9: one charge by itself, in close steps.
   if(manner==9){Arsenal::explode(at,{0,-1,0},5.2f,0);for(int k=1;k<=400;k++){tick();user.mode=0;user.eye=c.eye;render(c,false,0,0);SwapBuffers(dc);eventCount=0;if(k==3||k==8||k==16||k==32||k==70||k==160||k==330||k==400){char label[60];sprintf(label,"%s-%03d",name,k);BellQA::frame(c,label);eventCount=0;}}while(*q&&*q!='\n')++q;if(*q)++q;continue;}
   const int owner=nearest(at);logline("BLAST %s owner=%d rows=%d",name,owner,owner?ownerStart[owner+1]-ownerStart[owner]:0);BellQA::check(owner,"Nothing stands there");
   double plain=0;for(int k=0;k<14;k++){double r=now();render(c,false,0,0);SwapBuffers(dc);if(k>3)plain+=100*(now()-r);}BellQA::frame(c,name);logline("BLAST %s before draw=%.2f shown=%d",name,plain,submitted);
   if(!manner)execute({simTick,owner,at,{0,0,1},1},true);
   double most=0,sum=0,pics=0;int over=0,bursts=0;
   for(int k=0;k<=900;k++){
    if(manner&&k<manner*14&&k%14==0){const float a=k*2.4f/14;Arsenal::explode(at+V{sinf(a)*(k?2.6f:0),k*.03f,0},{0,0,1},3.5f,0);}
    double t=now();tick();t=1000*(now()-t);sum+=t;if(t>most)most=t;over+=t>8;user.mode=0;user.eye=c.eye;bursts=bursts>eventCount?bursts:eventCount;
    const bool shot=pictures&&(k==6||k==30||k==60||k==100||k==170||k==900);
    if(shot){char label[60];sprintf(label,"%s-%03d",name,k);BellQA::frame(c,label);eventCount=0;}
    else if(pictures&&(k%4==0||(k>20&&k<30)||(k>50&&k<60)||(k>90&&k<100))){double r=now();render(c,false,0,0);SwapBuffers(dc);r=1000*(now()-r);if(r>pics)pics=r;eventCount=0;if(k%60==0){auto& o=Visibility06::other;double was[5];for(int z=0;z<5;z++)was[z]=o[z];const auto sent=Render::StreetStream::uploaded;double g=now();render(c,false,0,0);double h=now();{U px=0;glReadPixels(0,0,1,1,0x1908,0x1401,&px);}double e=now();logline("BLAST parts cpu=%.1f gpu=%.1f | effects light=%.1f constants=%.1f send=%.1f shadow=%.1f | MB=%.1f",1000*(h-g),1000*(e-h),1000*(o[1]-was[1]),1000*(o[2]-was[2]),1000*(o[3]-was[3]),1000*(o[4]-was[4]),(Render::StreetStream::uploaded-sent)/1048576.);double a=now();collect(c);double b=now();logline("BLAST draw at %d whole=%.1f collect=%.1f shown=%d static=%d dressed=%d bursts=%d",k,r,1000*(b-a),submitted,staticCount,Phys::StreetBreak::detailed,Render::GPU::visibleBursts);}}
    else{Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}
    if(k==20||k==200||k==900){int n[8]={},q[8]={};for(int i=0;i<Phys::bodies.n;i++){auto& b=Phys::bodies[i];const int c=b.pinned?0:b.lane>=192?1:b.lane>=128?2:b.lane>=64?3:b.chip?4:b.half.x<.03f?5:6;++n[c];for(int z=b.first;z>=0;z=Phys::parts[z].next)++q[c];}logline("BLAST %s kinds at %d: pinned %d/%d scrap %d/%d lump %d/%d section %d/%d chip %d/%d other %d/%d",name,k,n[0],q[0],n[1],q[1],n[2],q[2],n[3],q[3],n[4],q[4],n[6],q[6]);}
    if(k%90==89){logline("BLAST %s t=%d mean=%.2f worst=%.2f over8=%d draw=%.1f bodies=%d parts=%d moving=%d bursts=%d",name,k+1,sum/90,most,over,pics,Phys::bodies.n,Phys::parts.n,Phys::moving,bursts);{double* s=Phys::spent;logline("BLAST %s steps: break=%.2f move=%.2f grid=%.2f touch=%.2f settle=%.2f heap=%.2f",name,s[0]/90,s[1]/90,s[2]/90,s[3]/90,s[4]/90,s[5]/90);double* g=stepSpent;logline("BLAST %s game: movement=%.2f physics=%.2f traffic=%.2f fires=%.2f services=%.2f people=%.2f",name,g[0]/90,g[1]/90,g[2]/90,g[3]/90,g[4]/90,g[5]/90);{int st[16]={};for(int z=0;z<Crowd::count;z++)++st[Crowd::souls[z].state&15];char t[160];int q=0;for(int z=0;z<16;z++)q+=sprintf(t+q," %d",st[z]);logline("BLAST %s crowd: manage=%.2f hazards=%.2f live=%.2f count=%d dents=%d states%s",name,Crowd::share[0]/90,Crowd::share[1]/90,Crowd::share[2]/90,Crowd::count,Terrain::layers.n,t);Crowd::share[0]=Crowd::share[1]=Crowd::share[2]=0;}for(int z=0;z<6;z++)s[z]=g[z]=0;}most=sum=pics=0;over=bursts=0;}
   }
   if(opt("--long"))for(int k=901;k<=3000;k++){tick();user.mode=0;user.eye=c.eye;if(k%10==0||k%600>590){render(c,false,0,0);SwapBuffers(dc);}else Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;
    if(k==1200||k==1800||k==2400||k==3000){char label[60];sprintf(label,"%s-%04d",name,k);BellQA::frame(c,label);eventCount=0;int up=0,on=0,free=0,none=0;for(int i=0;i<Phys::bodies.n;i++){auto& b=Phys::bodies[i];if(b.first<0||b.pinned||b.half.x<.021f)continue;++on;V n{};float d=60;const int r=ray(b.p-V{0,b.ext.y+.01f,0},{0,-1,0},d,n,nullptr);if(d>.6f){++free;none+=b.anchor==-1;if(free<14)logline("BLAST %s floats %.1f %.1f %.1f gap=%.2f to %d asleep=%d anchor=%d chip=%d size=%.2f",name,b.p.x,b.p.y,b.p.z,d,r,int(b.asleep),b.anchor,int(b.chip),Phys::longest(b.half));}up+=b.p.y>at.y+9;}logline("BLAST %s late %d: bursts=%d bodies=%d high=%d floating=%d unanchored=%d",name,k,Render::GPU::visibleBursts,on,up,free,none);}}
   if(!opt("--long")){audit(name,owner);climb(name,owner);}
   int loose=Phys::StreetBreak::Hanging::count(owner),lodged=0;for(int i=0;i<Phys::bodies.n;i++){auto& b=Phys::bodies[i];lodged+=b.first>=0&&!b.pinned&&Phys::longest(b.half)>.3f&&Phys::StreetBreak::lodged(b);}
   logline("BLAST %s hanging=%d lodged=%d buried=%d heaped=%.0f tiles=%d kept=%d foot=%.1f",name,loose,lodged,Phys::Mound::buried,Phys::Mound::heaped,Phys::Mound::count,Phys::StreetBreak::owners[owner-70000+7000].kept,Phys::StreetBreak::owners[owner-70000+7000].foot);BellQA::check(!loose,"Nothing is left hanging after a collapse");BellQA::check(lodged<4,"No rubble clings to the buildings next door");
  }
  while(*q&&*q!='\n')++q;if(*q)++q;
 }
}
}
