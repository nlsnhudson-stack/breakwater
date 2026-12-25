// Rides in the lifts of a map: up from the street to the top, down again, and
// what happens when a landing has been knocked out. --map --map-lift.
namespace LiftQA {
using BellQA::check;using BellQA::frame;
static void go(int n){for(int k=0;k<n;k++){tick();eventCount=0;Phys::blend=1;}}
static void all(){
 BellQA::mapStart();static V seen[4000];int banks=0,rode=0,bad=0,shy=0;float highest=0;
 for(int r=streetFirst;r<havenFirstRow&&banks<4000;r++){
  bool across;if(!Lifts::doors(r,across))continue;const Box b=boxes[r];bool again=false;for(int k=0;k<banks&&!again;k++)again=ab(seen[k].x-b.p.x)<.05f&&ab(seen[k].z-b.p.z)<.05f;if(again)continue;seen[banks++]=b.p;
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
   }
   break;
  }
 }
 logline("LIFT banks=%d rode=%d failed=%d no way in=%d highest=%.1f",banks,rode,bad,shy,highest);check(rode>0&&!bad,"Every lift arrives");
}
}
