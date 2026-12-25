// A building brought down or blown open on a map, photographed as it goes and
// timed. blast.views holds: name, eye, target, lens, place struck, manner.
// Manner 0 takes the ground floor away, 1 is one charge, 3 is three of them.
namespace BlastQA {
static int nearest(V p){
 int best=0;float least=60*60;
 query(p,{14,9,14},[&](int row){const Box& b=boxes[row];const int id=b.group/100;if(!Phys::StreetBreak::building(id)||!(b.flags&256))return;const float q=Phys::dist2(p,b.p,b.s*.5f);if(q<least){least=q;best=id;}});
 return best;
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
    if(k%90==89){logline("BLAST %s t=%d mean=%.2f worst=%.2f over8=%d draw=%.1f bodies=%d parts=%d moving=%d bursts=%d",name,k+1,sum/90,most,over,pics,Phys::bodies.n,Phys::parts.n,Phys::moving,bursts);most=sum=pics=0;over=bursts=0;}
   }
   int loose=Phys::StreetBreak::Hanging::count(owner),lodged=0;for(int i=0;i<Phys::bodies.n;i++){auto& b=Phys::bodies[i];lodged+=b.first>=0&&!b.pinned&&Phys::longest(b.half)>.3f&&Phys::StreetBreak::lodged(b);}
   logline("BLAST %s hanging=%d lodged=%d",name,loose,lodged);BellQA::check(!loose,"Nothing is left hanging after a collapse");BellQA::check(lodged<4,"No rubble clings to the buildings next door");
  }
  while(*q&&*q!='\n')++q;if(*q)++q;
 }
}
}
