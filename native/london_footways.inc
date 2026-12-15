// A landing is part of a route. Carry the dropped kerb back to the
// main street and on to the first full-width footway in the development.
// The local Z axis points into the development, even on rotated sites.
namespace Footways {
static void link(F f,const Junction& m,int id,int side,float half,float z){
 bool village=id<LondonVillages::count;
 float first=village?LondonVillages::places[id].approach:Outskirts::streets[id-LondonVillages::count].throat;
 float target=village?.175f:.185f;
 float outer=village?4.40f:4.42f;
 float rear=3.696f;
 int offset=12+side*12;
 float approach=m.edge[offset];
 if(approach< -9)approach=m.nearEdge;
 float start=clamp(approach+.12f,-5.f,z-2.36f);
 // The two streets share a single corner. Turn the inner footway once,
 // on the outside of the entire swept rectangle of both approaches.
 bool mill=id==6,yew=id==LondonVillages::count+15;
 if(mill)start=side<0?5.625f:4.8f;
 if(yew)start=side>0?6.40f:4.9f;
 auto lay=[&](float x0,float x1,float a,float b,float h,U rgb){
  if(b-a>.001f&&x1-x0>.001f)f.b(side*(x0+x1)*.5f,-.042f,(a+b)*.5f,x1-x0,h+.042f,b-a,rgb);
 };
 // The tactile centre and the two dropped wing kerbs have separate
 // collision rows. Keep a through path behind them, clear of beacons.
 lay(rear,outer,z-1.31f,z+1.31f,.263f,0xbdb7a9);
 for(int k=0;k<3;k++)for(int s=-1;s<=1;s+=2){
  float mid=z+s*(1.485f+.35f*k);
  lay(rear,outer,mid-.175f,mid+.175f,.267f+.019f*k,0xbdb7a9);
 }
 float finish=mx(first,z+5.4f);
 auto run=[&](float a,float b,bool towards){
  if(b<=a+.004f)return;
  // Follow the narrowing of the village access lane. Longer spans break
  // at paving slab joints. Lower the rear path to the older pavement
  // in small increments, keeping every top surface clear of the asphalt.
  float t=a;
  while(t<b-.001f){
   float stop=mn(b,t+.91f);
   float cut=z+3.44f;
   if(t<cut&&stop>cut)stop=cut;
   float middle=.5f*(t+stop);
   float h=towards?.304f:.305f-.099f*clamp((middle-z-2.36f)/2.94f,0,1);
   if(!towards&&b>z+5.6f)h-=(.206f-target)*clamp((middle-z-5.4f)/1.8f,0,1);
   float kerb=village&&middle>cut?2.1f:half;
   if(h<target+.002f)h=target;
   lay(kerb,kerb+.15f,t,stop,h+.012f,0xd2cbbb);
   lay(kerb+.15f,outer,t,stop,h,0xbdb7a9);
   t=stop;
  }
 };
 if((mill&&side<0)||(yew&&side>0))run(start,z-2.36f,true);
 else{
  // Round both returns away from traffic. Each narrow section starts at
  // the actual main road edge, with an asphalt fillet under the radius.
  // Use matching faces to avoid projecting an entire rectangular end slab.
  constexpr int pieces=32;
  float step=(outer-half)/pieces;
  float limit=z-2.36f;
  for(int i=0;i<pieces;i++){
   float a=half+i*step,b=a+step;
   float boundary=mx(m.curbAt(side*a),m.curbAt(side*b));
   if(mill||yew)boundary=start+.045f;
   if(id==3&&side<0)boundary=1.18f-.69f*(outer-b);
   if(id==30&&side>0)boundary=-1.175f-.63f*(outer-b);
   float t=clamp(1.f-(a-half)/1.24f,0,1);
   float round=1.18f*(1.f-__builtin_sqrtf(mx(0,1.f-t*t)));
   float begin=mn(limit-.04f,boundary+.075f+round);
   float stoneEnd=mn(limit,begin+(i<3?4.f:.166f));
   float lip=mn(boundary-(id==3?1.26f:.16f),begin-.052f);
   f.b(side*(a+b)*.5f,.118f,(lip+begin)*.5f,step+.0004f,.095f,begin-lip+.001f,0x454e57,2);
   lay(a,b,begin,stoneEnd,.316f,0xd2cbbb);
   lay(a,b,stoneEnd,limit,.304f,0xbdb7a9);
  }
 }
 run(z+2.36f,finish,false);

}
}
