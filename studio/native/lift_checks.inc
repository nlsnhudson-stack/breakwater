// Rides in the lifts of a map: up from the street to the top, down again, and
// what happens when a landing has been knocked out. --map --map-lift.
namespace LiftQA {
using BellQA::check;using BellQA::frame;
static void go(int n){for(int k=0;k<n;k++){tick();eventCount=0;Phys::blend=1;}}
static void all(){
 BellQA::mapStart();static V seen[4000];int banks=0,rode=0,bad=0,shy=0,split2=0;float highest=0;
 for(int r=streetFirst;r<havenFirstRow&&banks<4000;r++){
  bool across;if(!Lifts::doors(r,across))continue;const Box b=boxes[r];bool again=false;for(int k=0;k<banks&&!again;k++)again=ab(seen[k].x-b.p.x)<.05f&&ab(seen[k].z-b.p.z)<.05f;if(again)continue;seen[banks++]=b.p;
  {Lifts::Ride a{};a.door=b.p;query({b.p.x,b.p.y+199,b.p.z},{.04f,460,.04f},[&](int q){bool w;if(a.n<Lifts::MOST&&Lifts::doors(q,w)&&ab(boxes[q].p.x-b.p.x)<.03f&&ab(boxes[q].p.z-b.p.z)<.03f)a.base[a.n++]=boxes[q].p.y;});for(int i=1;i<a.n;i++)for(int j=i;j&&a.base[j]<a.base[j-1];j--){float t=a.base[j];a.base[j]=a.base[j-1];a.base[j-1]=t;}float g=1e9f,w=0;for(int i=1;i<a.n;i++){g=mn(g,a.base[i]-a.base[i-1]);w=mx(w,a.base[i]-a.base[i-1]);}if(a.n>1&&w>=g*1.9f){++split2;if(split2<6)logline("LIFT floors far apart at %.1f %.1f: %.2f and %.2f",b.p.x-streetOrigin.x,b.p.z-streetOrigin.z,g,w);}}
  if(rode>=40)continue;
  // Stand before it, on whichever side there is a floor.
  for(int s=-1;s<=1;s+=2){
   const V out=Lifts::front(r,across);if(s>0||dot(out,out)<.5f)break;V p=b.p+out*1.3f;p.y=b.p.y-1.2f;const float y=footing(p+V{0,.45f,0},.8f);if(y<p.y-.3f||overlap(V{p.x,y+.95f,p.z},{.24f,.84f,.24f})){if(shy++<8)logline("LIFT no way in at %.1f %.1f y=%.1f out=%.0f %.0f foot=%.2f",p.x-streetOrigin.x,p.z-streetOrigin.z,p.y,out.x,out.z,y);continue;}
   user.mode=1;user.eye={p.x,y+1.696f,p.z};user.yaw=atan2f(-out.x,out.z);user.pitch=0;user.v=user.vy=0;user.grounded=true;go(2);
   if(Lifts::facing(user)<0){++shy;continue;}
   if(!Lifts::use(0)||!Lifts::riding(0)){if(Lifts::rides[0].n>1){++shy;}continue;}
   auto& a=Lifts::rides[0];const int from=a.here,to=a.aim,floors=a.n;const float want=a.base[to],start=a.base[from];if(!rode)frame(getCamera(),"lift-0-choose");
   Lifts::use(0);if(a.stage!=2){user.mode=1;a={};++shy;continue;}
   go(24);if(!rode)frame(getCamera(),"lift-1-opening");go(36);if(!rode)frame(getCamera(),"lift-2-inside");go(60);if(!rode){frame(getCamera(),"lift-3-moving");user.yaw+=2.2f;frame(getCamera(),"lift-3-back");user.yaw-=2.2f;}
   int k=0;while(Lifts::riding(0)&&k++<900)go(1);if(!rode)frame(getCamera(),"lift-4-top");
   const bool ok=user.mode==1&&ab(user.eye.y-want-1.7f)<.4f&&user.eye.y>0;go(10);const bool stands=ab(user.eye.y-want-1.7f)<.5f;highest=mx(highest,user.eye.y);
   ++rode;if(!ok||!stands){++bad;logline("LIFT FAIL at %.1f %.1f floors=%d want=%.1f eye=%.1f mode=%d",b.p.x-streetOrigin.x,b.p.z-streetOrigin.z,floors,want,user.eye.y,user.mode);}
   if(rode==1){
    // Down again, then with the way in at the bottom gone.
    user.yaw=atan2f(-out.x,out.z);go(1);check(Lifts::use(0)&&Lifts::riding(0),"Calling it from the top");Lifts::use(0);k=0;while(Lifts::riding(0)&&k++<900)go(1);check(ab(user.eye.y-start-1.7f)<.4f,"Down to the street again");
    user.yaw=atan2f(-out.x,out.z);removed[r]=1;const bool gone=!Lifts::use(0)&&!Lifts::riding(0);removed[r]=0;check(gone,"Broken doors carry nobody");
    // The landing at the top goes while the lift is on its way.
    int top=-1;query({b.p.x,want+1.2f,b.p.z},{.05f,.05f,.05f},[&](int q){bool w;if(Lifts::doors(q,w))top=q;});user.yaw=atan2f(-out.x,out.z);go(1);Lifts::use(0);Lifts::use(0);go(80);if(top>=0)removed[top]=1;k=0;while(Lifts::riding(0)&&k++<900)go(1);if(top>=0)removed[top]=0;check(user.mode==1&&ab(user.eye.y-start-1.7f)<.4f,"A lost landing brings the rider back");
    // The shaft is broken above the car half way up: brakes, then out at the nearest floor.
    user.yaw=atan2f(-out.x,out.z);go(1);Lifts::use(0);Lifts::use(0);go(74+a.travel/2);const float mid=a.at;int cut[Lifts::MOST],cuts=0;for(int i=0;i<a.n;i++)if(a.base[i]>mid+1)query({b.p.x,a.base[i]+1.2f,b.p.z},{.05f,.05f,.05f},[&](int q){bool w;if(cuts<Lifts::MOST&&Lifts::doors(q,w))cut[cuts++]=q;});
    {const User kept=Lifts::outside(0);check(kept.mode==1&&kept.eye.y>start&&dot(kept.eye-a.door,a.out)>.5f,"A game saved in a lift starts outside its doors");}
    for(int i=0;i<cuts;i++)removed[cut[i]]=1;go(8);check(a.jam>0,"A broken shaft stops the car");go(12);frame(getCamera(),"lift-5-brakes");k=0;while(Lifts::riding(0)&&k++<900)go(1);frame(getCamera(),"lift-6-out");
    logline("LIFT broken shaft: car at %.1f, out at %.1f after %d ticks",mid,user.eye.y-1.7f,k);check(user.mode==1&&user.eye.y-1.7f<mid+1.2f&&user.eye.y-1.7f>mid-8,"Out at the nearest floor left");
    // From below, the floors past the break cannot be asked for.
    if(cuts>3){for(int i=0;i<cuts;i++)removed[cut[i]]=i%2?1:0;user.mode=1;user.eye={p.x,start+1.7f,p.z};user.yaw=atan2f(-out.x,out.z);user.v=user.vy=0;user.grounded=true;go(2);Lifts::use(0);check(a.base[a.high]<mid+4,"The car stays this side of a break");a.stage=0;user.mode=1;}
    // Everything gone at once lets go of the rider.
    for(int i=0;i<cuts;i++)removed[cut[i]]=0;
   }
   break;
  }
 }
 logline("LIFT banks=%d rode=%d failed=%d no way in=%d highest=%.1f",banks,rode,bad,shy,highest);check(!split2,"No whole lift looks broken");check(rode>0&&!bad,"Every lift arrives");
}
}
