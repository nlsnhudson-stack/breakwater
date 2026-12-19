// Inside Hull. All six companionways run forward. The Meridian wells
// fall between cabin doors. Stagger the freighter wells so containers
// leave a passage along the opposite side of the centre aisle.
static V stairHatch(int vessel,int cell){
 constexpr float liner[]={-36,30,-36,30,-6,6};
 constexpr float cargo[]={-34,26,-34,33,-6,6};
 bool merchant=vessel==MarineKit::first+1;
 float z=merchant?(cell==0||cell==2?1.55f:.53f):vessel==MarineKit::first?1.79f:.95f;
 return {merchant?cargo[cell]:liner[cell],deck[merchant?7:6],cell==0||cell==1||cell==4?-z:z};
}
static float stairWidth(int vessel,int cell){
 if(vessel==MarineKit::first+1)return cell==0||cell==2?1.12f:.80f;
 return vessel==MarineKit::first?1.06f:.92f;
}
static V stairTop(int vessel,int cell){
 return stairHatch(vessel,cell)+V{2.85f,0,0};
}
constexpr float stairGoing=.28f;
static int stairTreads(int vessel){return vessel==MarineKit::first+1?33:38;}
static V stairBase(int vessel,int cell){
 V p=stairHatch(vessel,cell);
 p.x+=1.15f-stairTreads(vessel)*stairGoing;
 // Top of the keel plate. The contemporary ships have 281 mm plating.
 p.y=vessel==MarineKit::first+3?-3.06f:-3.059f;
 return p;
}
// Upper companionways are actual holes and treads. Feed the same spans
// to the fluid solver, the collision mesh, and the visible stair builder.
template<class F>static void upperFlights(int vessel,F visit){
 int slot=vessel-MarineKit::first;
 if(slot<0||slot>3||slot==2)return;
 bool cargo=slot==1;
 int flights=slot==0?3:2;
 for(int k=0;k<flights;k++){
  float x=cargo?-39.f:-25.f;
  V lip={x+(k%2)*7.f,deck[cargo?7:6]+3.4f*(k+1),cargo?2.8f:0.f};
  visit(lip,1.06f,3.64f);
 }
}
template<class F>static void fitUpper(int vessel,Piece q,F visit){
 bool trimmed=false;
 upperFlights(vessel,[&](V c,float width,float length){
  V a=q.p-q.h,b=q.p+q.h;
  if(b.y<c.y-.34f||a.y>c.y+.07f||q.h.y>.23f||trimmed)return;
  float x0=mx(a.x,c.x-.5f*length),x1=mn(b.x,c.x+.5f*length);
  float z0=mx(a.z,c.z-.5f*width),z1=mn(b.z,c.z+.5f*width);
  if(x1<=x0||z1<=z0)return;
  trimmed=true;
  auto strip=[&](float l,float r,float p,float t){
   if(r-l<.001f||t-p<.001f)return;
   Piece cut=q;cut.p.x=(l+r)*.5f;cut.h.x=(r-l)*.5f;
   cut.p.z=(p+t)*.5f;cut.h.z=(t-p)*.5f;visit(cut);
  };
  strip(a.x,x0,a.z,b.z);strip(x1,b.x,a.z,b.z);
  strip(x0,x1,a.z,z0);strip(x0,x1,z1,b.z);
 });
 if(!trimmed)visit(q);
}
// Cut the deck plate, any second floor above it, and the dining room
// carpet and its thin border together. Keep all the original metadata
// on surviving strips so later damage still sees the pressure boundary.
template<class F>static void fitStairs(int vessel,Piece q,F visit){
 float y=deck[vessel==MarineKit::first+1?7:6];
 float top=q.p.y+q.h.y;
 if(top>y+.04f){fitUpper(vessel,q,visit);return;}
 if(top<y-.001f||top>y+.037f||q.h.y>.151f||ab(q.p.z)>q.h.z+2.34f){
  visit(q);return;
 }
 // Every pair of slots has either identical or disjoint X intervals.
 // Splitting X first makes each new slot affect at most one remnant.
 Piece strips[1+3*6];int n=1;strips[0]=q;
 for(int i=0;i<6;i++){
  V c=stairHatch(vessel,i);float r=.5f*stairWidth(vessel,i);
  for(int j=0;j<n;j++){
   Piece a=strips[j];V lo=a.p-a.h,hi=a.p+a.h;
   float x0=mx(lo.x,c.x-2),x1=mn(hi.x,c.x+2);
   float z0=mx(lo.z,c.z-r),z1=mn(hi.z,c.z+r);
   if(x1<=x0+.0001f||z1<=z0+.0001f)continue;
   strips[j]=strips[--n];
   auto keep=[&](float x,float end,float z,float edge){
    if(end-x<.0001f||edge-z<.0001f)return;
    Piece b=a;
    b.p.x=(end+x)*.5f;b.h.x=(end-x)*.5f;
    b.p.z=(edge+z)*.5f;b.h.z=(edge-z)*.5f;
    strips[n++]=b;
   };
   keep(lo.x,x0,lo.z,hi.z);keep(x1,hi.x,lo.z,hi.z);
   keep(x0,x1,lo.z,z0);keep(x0,x1,z1,hi.z);
   break;
  }
 }
 for(int j=0;j<n;j++)visit(strips[j]);
}
template<class F>static void addStairs(int vessel,F visit){
 constexpr U steel=0x354954,brass=0xd8ae64,paint=0xe5e1cd;
 bool cargo=vessel==MarineKit::first+1;
 U trim=cargo?0xeda527:brass;
 auto box=[&](float x,float y,float z,float l,float h,float w,U rgb,U mat=4){
  visit(Piece{{x,y,z},{.5f*l,.5f*h,.5f*w},rgb,mat,none,false});
 };
 upperFlights(vessel,[&](V lip,float w,float span){
  constexpr int n=18;
  float rise=3.4f/(n+1);
  for(int j=0;j<n;j++){
   float x=lip.x+.5f*span-(n-j-.5f)*stairGoing;
   box(x,lip.y-(n-j+.5f)*rise,lip.z,stairGoing,rise,w,j%2?steel:0x475b62);
  }
 });
 for(int i=0;i<6;i++){
  V c=stairHatch(vessel,i),base=stairBase(vessel,i);
  int n=stairTreads(vessel);
  float width=stairWidth(vessel,i),rise=(c.y-base.y)/(n+1);
  float x0=c.x+2-n*stairGoing;
  // Closed risers and bright nosings. The final rise is onto the
  // original deck. No invisible ramp remains when treads break away.
  for(int j=0;j<n;j++){
   float x=x0+j*stairGoing,y=base.y+(j+1)*rise;
   box(x+.5f*stairGoing,y-.5f*rise-.012f,c.z,stairGoing,rise+.024f,width,
       cargo?steel:0x815338,cargo?4:6);
   box(x+.022f,y-.011f,c.z,.044f,.024f,width+.002f,trim);
  }
  float slope=atan2f(rise,stairGoing);
  float diagonal=__builtin_sqrtf(rise*rise+stairGoing*stairGoing);
  for(int side=-1;side<=1;side+=2){
   float z=c.z+side*(width*.5f-.026f);
   // Short raked lengths give handrails local collision and damage.
   for(int j=0;j<n;j+=3){
    int span=n-j<3?n-j:3;
    float x=x0+j*stairGoing,y=base.y+(j+1)*rise;
    box(x+.033f,y+.426f,z,.049f,.917f,.049f,paint);
    box(x+.5f*span*stairGoing,y+.868f+.5f*span*rise,z,
        diagonal*span+.017f,.058f,.057f,trim,Passage::Rivercraft::tilt(4,slope));
   }
   // Guard the long edges at deck level and leave the high end open.
   for(int j=-2;j<=2;j++)box(c.x+j,c.y+.464f,z,.053f,.956f,.053f,paint);
   box(c.x,c.y+.106f,z,4,.213f,.059f,steel);
   box(c.x,c.y+.536f,z,4,.042f,.042f,paint);
   box(c.x,c.y+.938f,z,4.06f,.065f,.064f,trim);
  }
  box(c.x-2,c.y+.106f,c.z,.059f,.213f,width,steel);
  box(c.x-2,c.y+.536f,c.z,.044f,.044f,width,paint);
  box(c.x-2,c.y+.938f,c.z,.064f,.065f,width,trim);
 }
}
