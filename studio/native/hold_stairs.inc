// Inside Hull. All six companionways run forward. The Meridian wells
// fall between cabin doors. Stagger the freighter wells so containers
// leave a passage along the opposite side of the centre aisle.
static V stairHatch(int vessel,int cell){
 if(MarineKit::own(vessel))return MarineKit::design(vessel).head->hatch[cell].lip;
 constexpr float liner[]={-36,30,-36,30,-6,6};
 constexpr float cargo[]={-34,26,-34,33,-6,6};
 bool merchant=vessel==MarineKit::first+1;
 float z=merchant?(cell==0||cell==2?1.55f:.53f):1.56f;
 return {merchant?cargo[cell]:liner[cell],deck[merchant?7:6],cell==0||cell==1||cell==4?-z:z};
}
static float stairWidth(int vessel,int cell){
 if(MarineKit::own(vessel))return MarineKit::design(vessel).head->hatch[cell].width;
 if(vessel==MarineKit::first+1)return cell==0||cell==2?1.12f:.80f;
 return 1.36f;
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
 if(slot==0){
  // Two independent routes. The wide flights open into double-height
  // stair halls. The narrower stacks land between the two lido uptakes.
  for(int d=1;d<=4;d++)for(int end=0;end<2;end++){
   float x=d==1?(end?12.7f:-28.9f):(end?22.5f:-19.5f);
   visit(V{x,deck[6]+3.4f*d,0},d==1?4.5f:1.84f,d==1?6.8f:4.32f);
  }
  return;
 }
 bool cargo=slot==1;
 int flights=cargo?2:4;
 for(int k=0;k<flights;k++){
  constexpr float stations[]={-24,14,-22,16};
  float x=cargo?-39.f+7.f*(k%2):slot==3&&k==3?34.f:stations[k];
  V lip={x,deck[cargo?7:6]+3.4f*(k+1),cargo?2.8f:0.f};
  visit(lip,cargo?1.06f:1.86f,cargo?3.64f:4.32f);
 }
}
template<class F>static void fitUpper(int vessel,Piece q,F visit){
 if(vessel==MarineKit::first){
  // A full-width slab crosses both wells. Cut the surviving strips again
  // for the second opening so collision, damage and water see the same holes.
  Piece pieces[8];int count=1;pieces[0]=q;
  V a=q.p-q.h,b=q.p+q.h;
  if(q.h.y>.23f||a.z>2.25f||b.z< -2.25f){visit(q);return;}
  upperFlights(vessel,[&](V c,float w,float span){
   if(b.y<c.y-.34f||a.y>c.y+.07f)return;
   for(int j=count-1;j>=0;j--){
    Piece p=pieces[j];V lo=p.p-p.h,hi=p.p+p.h;
    float l=mx(lo.x,c.x-.5f*span),r=mn(hi.x,c.x+.5f*span);
    float u=mx(lo.z,-.5f*w),v=mn(hi.z,.5f*w);
    if(l>=r||u>=v)continue;
    pieces[j]=pieces[--count];
    auto keep=[&](float x,float X,float z,float Z){
     if(X-x<.001f||Z-z<.001f)return;
     Piece part=p;part.p.x=(x+X)*.5f;part.h.x=(X-x)*.5f;
     part.p.z=(z+Z)*.5f;part.h.z=(Z-z)*.5f;
     if(count>=8)fail("Liner slab split");
     pieces[count++]=part;
    };
    keep(lo.x,l,lo.z,hi.z);keep(r,hi.x,lo.z,hi.z);
    keep(l,r,lo.z,u);keep(l,r,v,hi.z);
   }
  });
  for(int i=0;i<count;i++)visit(pieces[i]);
  return;
 }
 bool trimmed=false;
 upperFlights(vessel,[&](V c,float width,float length){
  V a=q.p-q.h,b=q.p+q.h;
  // Omit pendant lights and beams crossing the stair headroom.
  if(vessel!=MarineKit::first+1&&b.y>c.y-1.f&&b.y<=c.y-.17f&&a.y>c.y-1.3f&&
     a.x<c.x+length*.5f&&b.x>c.x-length*.5f-.75f&&a.z<width*.5f&&b.z>-width*.5f){
   trimmed=true;return;
  }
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
  bool grand=vessel==MarineKit::first&&w>4;
  float going=grand?.35f:stairGoing;
  constexpr int n=18;
  float rise=3.4f/(n+1);
  for(int j=0;j<n;j++){
   float x=lip.x+.5f*span-(n-j-.5f)*going;
   float y=lip.y-(n-j)*rise;
   box(x,y-rise*.5f,lip.z,going,rise,w,cargo?steel:grand?0x673420:0x844629,cargo?4:6);
   if(grand){
    box(x,y+.005f,0,going,.01f,3.1f,lip.x<0?0x9f3434:0x206663,6);
    box(x-going*.5f+.016f,y+.012f,0,.032f,.01f,3.15f,brass);
    for(int s=-1;s<=1;s+=2){
     box(x,y+.008f,s*1.48f,going,.009f,.065f,0xf6d9a0);
     box(x,y+.44f,s*2.15f,.076f,.89f,.076f,0x452820,6);
     box(x,y+.52f,s*2.15f,.114f,.12f,.112f,brass);
     box(x,y+.98f,s*2.15f,.413f,.104f,.14f,0x5e3020,Passage::Rivercraft::tilt(6,atan2f(rise,going)));
    }
   }
   if(cargo)continue;
   box(x-.5f*going+.02f,y-.005f,lip.z,.04f,.012f,w,brass);
   if(grand)continue;
   if(j%2==0)for(int side=-1;side<=1;side+=2){
    float z=lip.z+side*(w*.5f-.028f);
    box(x,y+.45f,z,.057f,.91f,.057f,paint);
    box(x+.14f,y+.90f+rise*.5f,z,.67f,.065f,.065f,brass,Passage::Rivercraft::tilt(4,atan2f(rise,stairGoing)));
   }
  }
  if(vessel==MarineKit::first&&(grand||lip.y>deck[6]+13.f)){
   float x=lip.x-span*.5f;
   box(x,lip.y+.52f,0,.075f,.85f,w,0x6a949a,5);
   box(x,lip.y+.98f,0,.14f,.09f,w,brass);
  }
  if(!cargo)for(int side=-1;side<=1;side+=2){
   float z=lip.z+side*(w*.5f+.03f);
   for(int m=-2;m<=2;m++)box(lip.x+m*span*.245f,lip.y+.47f,z,.076f,.94f,.076f,paint);
   box(lip.x,lip.y+.94f,z,span,.07f,.08f,brass);
   box(lip.x,lip.y+.42f,z,span,.04f,.04f,brass);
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
