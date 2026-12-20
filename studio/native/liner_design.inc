// Passenger architecture. Stations are measured at the wall centreline.
// End returns run to the side glazing, including the last half-bay.
void endFrame(float x,float y,float w,bool old){
 float r=PassengerDeck::ends*.5f;
 for(int s=-1;s<=1;s+=2){
  box(x,y,s*(w+r)*.5f,.18f,3.19f,w-r,old?walnut:white);
  box(x,y,s*(r+.07f),.24f,2.32f,.14f,old?brass:navy);
 }
 box(x,y+2.31f,0,.21f,.88f,2*r,old?walnut:white);
 box(x,y+2.35f,0,.24f,.065f,2*r+.32f,brass);
}
void frontage(float x,float y,float z,float span,float aperture,float shift,bool glazing,bool old){
 U frame=old?walnut:glazing?white:navy;
 auto run=[&](float a,float b){
  if(b-a<.01f)return;
  float u=x+.5f*(a+b),l=b-a;
  if(glazing){
   float sill=old?.87f:.39f;
   int n=1+int(l/(old?1.38f:2.1f));
   box(u,y,z,l,sill,.18f,old?cream:white);
   box(u,y+sill,z,l,2.74f-sill,.095f,old?glass:0x50798b,5);
   box(u,y+2.74f,z,l,.45f,.18f,frame);
   for(int j=0;j<n;j++)box(x+a+(j+.5f)*l/n,y+sill,z,.082f,2.74f-sill,.16f,frame);
   box(u,y+sill-.07f,z,l,.07f,.26f,old?brass:navy);
  }else{
   box(u,y,z,l,3.19f,.16f,old?0x91603c:porcelain,6);
   box(u,y,z,l,.21f,.21f,frame,6);
   box(u,y+.91f,z,l,.063f,.215f,old?brass:teak,6);
   box(u,y+2.95f,z,l,.24f,.22f,frame,6);
  }
 };
 if(aperture){
  run(-span*.5f,shift-aperture*.5f);run(shift+aperture*.5f,span*.5f);
  for(int s=-1;s<=1;s+=2)box(x+shift+s*(aperture*.5f+.065f),y,z,.13f,3.19f,.247f,frame);
  box(x+shift,y+2.31f,z,aperture,.88f,.18f,frame);
  box(x+shift,y+2.43f,z,aperture-.18f,.088f,.19f,warm,7);
 }else run(-span*.5f,span*.5f);
 box(x-span*.5f+.09f,y,z,.18f,3.19f,.24f,frame);
}
void stateroom(const PassengerDeck& p,float x,float y,int s,int id,bool old){
 float a=p.aisle,b=p.beam,r=p.pitch()*.5f;
 U wood=old?walnut:teak,cloth=old?(id%2?ruby:mossGreen):(id%2?navy:aqua);
 frontage(x,y,s*a,2*r,p.entry,0,false,old);
 if(!old)frontage(x,y,s*b,2*r,p.veranda,p.offset,true,false);
 if(x-r>p.aft+.01f)box(x-r,y,s*(a+b)*.5f,.16f,3.19f,b-a,old?0xc6a67d:cream,6);
 box(x+1.41f,y+1.42f,s*(a-.108f),.61f,.32f,.05f,wood,6);
 for(int j=0;j<3;j++)box(x+1.23f+.18f*j,y+1.49f,s*(a-.14f),.09f,.05f+.04f*((id>>j)&3),.024f,brass);
 // Separate tiled washroom with staggered screen, basin and vanity.
 float v=x+r-1.61f;
 box(v,y,s*(a+1.53f),2.92f,.026f,2.81f,old?tan:chrome,6);
 box(v-1.47f,y,s*(a+1.53f),.12f,3.19f,3.06f,porcelain,6);
 box(v+.7f,y,s*(a+3),1.61f,3.19f,.12f,porcelain,6);
 box(v+.61f,y,s*(a+.5f),1.55f,.81f,.69f,wood,6);
 box(v+.61f,y+.81f,s*(a+.5f),1.62f,.14f,.74f,white,7);
 box(v+.61f,y+.95f,s*(a+.24f),.07f,.31f,.07f,chrome);
 box(v+.61f,y+1.27f,s*(a+.135f),1.15f,.94f,.07f,glass,5);
 box(v-1,y,s*(a+.79f),.61f,.48f,.89f,white,7);
 box(v-1,y+.48f,s*(a+.29f),.58f,.51f,.31f,white,7);
 lampStrip(v,y+3.19f,s*(a+1.4f),1.37f,chrome);
 // Sleeping alcove, luggage bench and a reading group at the windows.
 float bed=x-r+2.26f;
 bunk(bed,y,s*(a+1.37f),s,id);
 box(bed,y,s*(a+2.98f),1.91f,.47f,.62f,wood,6);
 box(bed,y+.47f,s*(a+2.98f),1.95f,.11f,.65f,cloth,6);
 picture(x-r+.132f,y+1.31f,s*(a+1.8f),1,wood,id);
 box(x,y,s*(b-2.17f),5.14f,.022f,2.7f,cloth,6);
 box(x,y+.022f,s*(b-2.17f),4.94f,.009f,2.51f,old?tan:cream,6);
 float z=s*(b-2.14f);
 seat(x-1.65f,y+.031f,z,1,cloth,1.93f);
 seat(x+.95f,y+.031f,z,-1,id%3?cloth:tan,.87f);
 box(x-.35f,y+.031f,z,.32f,.52f,.45f,wood,6);
 box(x-.35f,y+.551f,z,.89f,.073f,1.22f,wood,6);
 journal(x-.43f,y+.624f,z-.24f,cloth);cup(x-.24f,y+.624f,z+.32f,white);
 box(x-r+.54f,y,s*(b-1.73f),.76f,.83f,2.5f,wood,6);
 box(x-r+.54f,y+.83f,s*(b-1.73f),.82f,.085f,2.6f,cream,6);
 box(x-r+.24f,y+.915f,s*(b-1.73f),.094f,1.05f,1.76f,old?brass:ink);
 if(old)roundDial(x-r+.31f,y+1.48f,s*(b-1.73f),.41f,1,white,ink);
 else box(x-r+.3f,y+1,s*(b-1.73f),.04f,.89f,1.61f,0x284451,5);
 lampStrip(bed,y+3.19f,s*(a+2.16f),2.1f,wood);
 lampStrip(x,y+3.19f,z,2.75f,wood);
 if(!old){
  float deck=s*10.99f;
  seat(x-3.2f,y,deck,1,cloth,.74f);seat(x-.85f,y,deck,-1,cloth,.74f);
  box(x-2,y,deck,.12f,.62f,.12f,white);
  box(x-2,y+.62f,deck,.73f,.062f,.68f,teak,6);
  cup(x-2,y+.682f,deck,white);
  box(x-r,y,s*10.98f,.12f,1.91f,1.81f,glass,5);
 }
}
void pendantDrum(float x,float y,float z,bool old){
 for(int j=0;j<3;j++){
  float r=(old?.84f:1.04f)-j*.21f;
  for(int i=-5;i<=5;i++){
   float u=i/5.5f;
   box(x+r*u,y+3.04f-j*.15f,z,r/5.5f,.15f,2*r*__builtin_sqrtf(1-u*u),j==1?warm:old?brass:chrome,j==1?7:4);
  }
 }
 for(int j=0;j<12;j++){
  float t=.5235988f*j;
  box(x+.32f*cosf(t),y+2.49f,z+.32f*sinf(t),.085f,.25f,.085f,warm,7);
 }
}
void tableService(float x,float y,float z,bool old,int id){
 U cloth=old?(id%2?ruby:mossGreen):navy;
 box(x,y,z,2.99f,.019f,2.68f,old?0x873832:0x55737b,6);
 box(x,y+.019f,z,.63f,.72f,.86f,old?walnut:teak,6);
 box(x,y+.739f,z,1.66f,.12f,2.13f,old?tan:white,6);
 box(x,y+.859f,z,.34f,.008f,2.13f,cloth,6);
 for(int d=-1;d<=1;d+=2)for(int j=-1;j<=1;j+=2){
  seat(x+1.17f*d,y+.019f,z+j*.53f,-d,cloth,.73f);
  box(x+.52f*d,y+.859f,z+j*.53f,.36f,.032f,.36f,porcelain,7);
  box(x+.52f*d,y+.891f,z+j*.53f,.14f,.031f,.26f,old?cream:aqua,7);
  box(x+.53f*d,y+.859f,z+j*.8f,.31f,.021f,.032f,chrome);
  box(x+.27f*d,y+.859f,z+j*.77f,.046f,.126f,.046f,chrome);
  box(x+.27f*d,y+.985f,z+j*.77f,.116f,.119f,.116f,glass,5);
 }
 box(x,y+.867f,z,.18f,.31f,.18f,old?brass:glass);
 for(int i=-1;i<=1;i++)box(x+i*.114f,y+1.177f,z+.052f*i,.139f,.16f-.04f*ab(i),.147f,i?ruby:cream,7);
}
void counter(float x,float y,int s,float w,bool drinks,bool old){
 float z=s*(w-2.72f);
 U trim=old?brass:chrome;
 box(x,y,z,5.1f,1.12f,.77f,old?walnut:navy,6);
 box(x,y+1.12f,z,5.38f,.11f,.91f,old?teak:porcelain,6);
 for(int j=-6;j<=6;j++)box(x+.396f*j,y+.13f,z-s*.4f,.043f,.99f,.05f,trim);
 box(x,y,s*(w-.55f),4.97f,2.66f,.64f,old?walnut:ink,6);
 for(int j=0;j<3;j++){
  float h=y+.94f+.54f*j;
  box(x,h,s*(w-.94f),5,.064f,.38f,trim);
  for(int i=-6;i<=6;i++){
   float a=x+.36f*i;
   if(drinks){
    float tall=.2f+.035f*((i+6+j)%4);
    box(a,h+.064f,s*(w-.94f),.153f,tall,.153f,i%3?mossGreen:ruby,5);
    box(a,h+.064f+tall,s*(w-.94f),.077f,.112f,.077f,brass);
   }else box(a,h+.064f,s*(w-.94f),.27f,.34f,.23f,i%2?tan:cream,6);
  }
 }
 for(int j=-2;j<=2;j++){
  float a=x+j*.99f;
  if(drinks){
   box(a,y,z-s*.91f,.29f,.69f,.29f,trim);
   box(a,y+.69f,z-s*.91f,.52f,.14f,.52f,old?ruby:aqua,6);
   cup(a,y+1.23f,z,white);
  }else if(j%2){
   box(a,y+1.23f,z,.13f,.23f,.12f,trim);
   box(a,y+1.45f,z,.73f,.48f,.085f,ink);
  }else journal(a,y+1.23f,z,navy);
 }
 lampStrip(x,y+3.19f,z,4.83f,trim);
}
void lounge(float x,float y,float z,bool old,int id){
 U fabric=old?(id%2?ruby:mossGreen):(id%2?aqua:navy);
 box(x,y,z,4.32f,.014f,2.94f,old?brass:chrome,6);
 box(x,y+.014f,z,4.19f,.012f,2.81f,old?0x6a3034:0x406272,6);
 for(int i=-1;i<=1;i+=2){
  seat(x+i*1.35f,y+.026f,z,-i,fabric,2.14f);
  for(int j=-1;j<=1;j+=2){
   box(x+i*1.36f,y+.026f,z+j*1.06f,.83f,.72f,.184f,fabric,6);
   box(x+i*1.43f,y+.566f,z+j*.65f,.21f,.34f,.38f,j==i?tan:cream,6);
  }
 }
 box(x,y+.026f,z,.71f,.45f,1.26f,walnut,6);
 box(x,y+.476f,z,.94f,.08f,1.6f,old?teak:porcelain,6);
 journal(x,y+.556f,z-.29f,fabric);cup(x+.18f,y+.556f,z+.42f,cream);
}
void atlantic(float x,float y,int s){
 // An inlaid transatlantic route with a ship's clock and fluted surrounds.
 float z=5.98f*s;
 box(x,y,z,.24f,3.19f,6.3f,walnut,6);
 box(x-.13f,y+.52f,z,.045f,2.35f,5.63f,brass);
 box(x-.16f,y+.61f,z,.039f,2.16f,5.43f,0x253c41,6);
 for(int i=-15;i<=15;i++){
  float u=i/15.f;
  box(x-.19f,y+1.39f+.49f*(1-u*u),z+2.39f*u,.044f,.049f,.099f,brass);
  if(ab(i)>9){
   float h=.53f+.36f*cosf(i*1.61f);
   box(x-.19f,y+2.77f-h,z+.17f*i,.034f,h,.174f,tan,6);
  }
 }
 roundDial(x-.23f,y+2.23f,z,.43f,-1,cream,ink);
 for(int j=-1;j<=1;j+=2)for(int i=-2;i<=2;i++)
  box(x-.15f,y,z+j*2.98f+i*.079f,.116f,3.19f,.063f,i%2?teak:brass);
}
void piano(float x,float y,float z){
 for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2)
  box(x+i*.61f,y,z+j*.61f,.12f,.84f,.12f,ink,6);
 for(int i=0;i<10;i++){
  float w=1.76f-.009f*i*i;
  box(x-.72f+i*.17f,y+.81f,z,.17f,.38f,w,ink,6);
  box(x-.72f+i*.17f,y+1.19f,z,.17f,.039f,w,brass);
 }
 for(int j=-11;j<=11;j++)box(x-.92f,y+.83f,z+j*.069f,.26f,.082f,.067f,white,6);
 for(int j=-11;j<11;j++)if((j+11)%7!=2&&(j+11)%7!=6)
  box(x-.86f,y+.912f,z+(j+.5f)*.069f,.14f,.061f,.04f,ink,6);
 box(x-1.52f,y,z,.43f,.53f,1.09f,walnut,6);
}
void publicBay(const PassengerDeck& p,int j,float y,int s,bool old,bool upper){
 float x=p.centre(j),w=p.beam,z=s*(w-3.59f);
 bool exit=p.landing(j);
 frontage(x,y,s*w,p.pitch(),exit?p.veranda:0,0,true,old);
 U trim=old?brass:chrome;
 // Paired structural colonnades frame the stair courts and circulation.
 float col=x-3;
 box(col,y,s*3.14f,.32f,3.19f,.32f,porcelain);
 for(int cap=0;cap<2;cap++){
  float h=2.88f*cap;
  box(col,y+h,s*3.14f,.51f,.31f,.51f,old?walnut:navy,6);
  box(col,y+h+.12f,s*3.14f,.54f,.066f,.54f,trim);
 }
 if(s==1)lampStrip(x,y+3.19f,0,2.54f,trim);
 if(exit){
  for(int b=-1;b<=1;b+=2){
   box(x+2.1f*b,y,s*(w-.71f),.71f,.76f,.71f,old?brass:white);
   for(int i=-2;i<=2;i++)
    box(x+2.1f*b+i*.129f,y+.76f,s*(w-.71f),.15f,.93f-.156f*ab(i),.38f,i%2?mossGreen:0x598758,6);
  }
  return;
 }
 if(!upper&&x<6){
  pendantDrum(x,y,z,old);
  tableService(x-1.48f,y,z,old,2*j);
  tableService(x+1.48f,y,z,old,2*j+1);
 }else if(!upper&&x==9&&!old){
  counter(x,y,s,w,false,false);
 }else if(!upper&&x>=p.fore-3&&old){
  atlantic(p.fore-.27f,y,s);
  seat(x,y,z,1,ruby,2.31f);
 }else if((upper&&x==-27&&!old)||(x==21&&s==1)){
  counter(x,y,s,w,true,old);
 }else if(x==15&&s<0){
  box(x,y,z,5.41f,.13f,3.72f,walnut,6);
  piano(x,y+.13f,z);pendantDrum(x,y,z,old);
 }else if(upper&&old&&x<0){
  // Ocean library. Book stacks behind paired writing desks.
  box(x,y,s*(w-.39f),5.24f,2.61f,.51f,walnut,6);
  for(int i=0;i<4;i++){
   float h=y+.42f+i*.53f;
   box(x,h,s*(w-.59f),5.26f,.062f,.31f,teak,6);
   for(int n=0;n<22;n++){
    int id=(j+n*3+i)%7;
    box(x-2.39f+.226f*n,h+.062f,s*(w-.58f),.211f,.28f+.026f*id,.22f,id<2?ruby:id<4?navy:id<6?mossGreen:tan,6);
   }
  }
  for(int d=-1;d<=1;d+=2){
   float a=x+d*1.38f;
   box(a,y,z,.51f,.77f,.97f,walnut,6);
   box(a,y+.77f,z,1.16f,.078f,1.71f,teak,6);
   seat(a+d*.96f,y,z,-d,mossGreen);
   journal(a,y+.848f,z,navy);
   box(a,y+.848f,z+.59f,.061f,.38f,.061f,brass);
   box(a,y+1.228f,z+.59f,.43f,.18f,.25f,0x397460,5);
  }
  lampStrip(x,y+3.19f,z,4,brass);
 }else{
  lounge(x,y,z,old,j);pendantDrum(x,y,z,old);
 }
}
// The end doors open onto a continuous weather deck. Extend short
// landings past the facade before fitting the transverse guardrails.
void weatherDeck(const PassengerDeck& p,float y,bool old,int d){
 float a=old?(d==1?-54.f:-48.f):(d==3?-45.f:-54.f);
 float b=old?42.f:(d==3?39.f:48.f);
 float edge=old?(d==1?11.66f:11.32f):11.74f;
 for(int s=-1;s<=1;s+=2){
  float x=s<0?a:b;
  float extra=mx(0,3.2f-(s<0?p.aft-a:b-p.fore));
  if(extra>.01f)box(x+s*extra*.5f,y-.21f,0,extra,.21f,2*edge+.08f,teak,6);
  x+=s*extra;
  for(int j=-8;j<=8;j++)box(x,y,edge*j*.125f,.085f,1.07f,.081f,old?walnut:white);
  for(int j=1;j<=3;j++)box(x,y+j*.34f,0,.081f,.058f,2*edge,j==3?teak:white);
  if(s<0)a=x;else b=x;
  // Aft benches face out to sea with a clear central route.
  if(s<0)for(int side=-1;side<=1;side+=2){
   seat(x+1.84f,y,side*5.7f,-1,old?mossGreen:navy,3.27f);
   box(x+1.84f,y+.53f,side*5.7f,.39f,.075f,3.21f,old?tan:cream,6);
  }
 }
 for(int s=-1;s<=1;s+=2)rail((a+b)*.5f,y,s*edge,b-a);
}
void passengerDecks(bool old){
 for(int d=0;d<(old?3:4);d++){
  const auto& p=old?packetPlan[d]:cruisePlan[d];
  float y=4.8f+3.4f*d,mid=.5f*(p.aft+p.fore),span=p.fore-p.aft;
  // The packet shell carries the first ceiling. The lido caps the cruise ship.
  if((old&&d>0)||(!old&&d<3)){
   float w=old?(d==2?10.925f:11.46f):11.89f;
   box(mid,y+3.19f,0,span,.21f,2*w,old?0xb47b48:0xc29970,6);
  }
  endFrame(p.aft,y,p.beam,old);
  endFrame(p.fore,y,p.beam,old);
  if(d>0)weatherDeck(p,y,old,d);
  for(int s=-1;s<=1;s+=2){
   for(int j=0;j<p.bays;j++){
    float x=p.centre(j);
    if(p.privateRooms){
     stateroom(p,x,y,s,j+2*d+(s==1?5:0),old);
     lampStrip(x,y+3.19f,s*1.96f,3.7f,old?brass:chrome);
    }else publicBay(p,j,y,s,old,d==(old?2:1));
   }
  }
 }
}
