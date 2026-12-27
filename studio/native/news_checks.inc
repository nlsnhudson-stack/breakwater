// The news van and helicopter: a call is started, both come, and then the helicopter
// is hit in one place after another. Each time it has to come down the way it
// should, lie on something, be solid, and shut nobody in. --map --map-news [--news=K]
// [--news-spot=S] [--news-shots] [--news-van] [--late]
namespace BellQA {
static void mapNews(){
 using namespace Live;namespace C=Crowd;namespace E=Emergency;namespace T=WorldTraffic;mapStart();char name[70];
 static const V spots[]={{-232,1,59},{3440,1,890},{262,1,34},{2650,1,-2590}};const bool shots=opt("--news-shots");const int only=option("--news=",-1);const V hit=streetOrigin+spots[option("--news-spot=",0)&3];if(opt("--late"))Menu::act(Menu::NIGHT);
 clearWorld();visitStreet();consume();user.mode=0;V eye=hit+V{-14,3,14};const float g0=floorY(eye+V{0,60,0},90);if(g0>-900)eye.y=g0+6;V at=hit;
 auto run=[&](int n){for(int k=0;k<n;k++){user.mode=0;user.eye=eye;user.yaw=atan2f(at.x-eye.x,-(at.z-eye.z));camera=look(eye,at);tick();if(shots)Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}};
 auto photo=[&](const char* tag,V from,V to){if(!shots)return;Phys::blend=1;sprintf(name,"news-%s",tag);BellQA::frame(look(from,to),name);};
 run(150);int failed=0;static const char* fates[]={"tail","engine","pilot","rocket","rounds","plane"};
 if(opt("--news-van")){
  C::alarm(hit,95,C::Blast);bool seen=false;U stood=0;T::Unit* van=nullptr;News::nearly=true;for(int k=0;k<60*option("--news-for=",150);k++){run(1);for(auto& u:T::units)if(u.stage&&u.design==Cars06::Van)van=&u;if(!van)continue;auto* a=E::carOf(*van);if(a&&van->stage==T::Standing&&!stood){stood=simTick;logline("NEWS van stands %.0fm off after %ds",len(a->p-hit),int(simTick-E::calls[van->scene].born)/60);}
   if(stood&&a&&simTick-stood==60*9){const V f=a->dir,r=E::rightOf(f);photo("van",a->p-f*7.f+r*5.5f+V{0,2.4f,0},a->p+V{0,1.7f,0});photo("van-side",a->p+f*4.f-r*6.5f+V{0,1.9f,0},a->p+V{0,1.6f,0});}
   if(E::onAir>60*4&&!seen){seen=true;auto& c=E::calls[van->scene];photo("report",c.stand+c.face*4.6f+E::rightOf(c.face)*1.7f+V{0,1.75f,0},c.stand+V{0,1.2f,0});photo("filmer",c.stand+c.face*1.2f-E::rightOf(c.face)*3.2f+V{0,1.7f,0},c.stand+c.face*1.7f+V{0,1.2f,0});logline("NEWS on air after %ds",int(simTick-c.born)/60);}
   if(seen&&stood&&simTick-stood>60*14)break;}
  if(!seen){++failed;logline("NEWS nobody on air: van %d stage %d",van!=nullptr,van?van->stage:0);}
 }else for(int f=0;f<6;f++){if(only>=0&&only!=f)continue;
  C::clearAll();Phys::blend=1;run(30);C::alarm(hit,95,C::Blast);News::nearly=true;News::Craft* c=nullptr;int k=0;at=hit;
  for(;k<60*60;k++){run(1);c=nullptr;for(auto& q:News::craft)if(q.phase==News::Flying)c=&q;if(c&&len(V{c->p.x-c->centre.x,0,c->p.z-c->centre.z})<c->ring*1.15f)break;}
  if(!c){++failed;logline("NEWS FAIL %s: no helicopter came",fates[f]);continue;}
  const int came=k/60;float low=1e9f,far=0,tilt=0;bool struck=false;for(k=0;k<60*(only>=0?26:8);k++){run(1);V p,n;News::own_=true;struck|=News::touches(*c,p,n);News::own_=false;low=mn(low,c->p.y-hit.y);far=mx(far,ab(len(V{c->p.x-c->centre.x,0,c->p.z-c->centre.z})-c->ring));tilt=mx(tilt,1-c->b.y.y);}
  if(shots&&only>=0){const V z=c->b.z*c->side,x=c->b.x;photo("side",c->p+z*9.f+x*3.f+V{0,1,0},c->p-x*1.6f);photo("front",c->p+x*8.f+z*4.f+V{0,.4f,0},c->p);photo("door",c->p+z*3.6f+x*1.f+V{0,.2f,0},c->p+x*-.1f);photo("back",c->p-x*13.f+z*5.f+V{0,3,0},c->p-x*2.f);photo("street",hit+V{-9,2,9},c->p);photo("over",c->p-c->b.x*16.f+V{0,9,0},hit);}
  // From the ground, a round where it counts.
  auto fire=[&](V local,int times){for(int i=0;i<times;i++){const V to=c->p+c->b.turn(local),from=c->p+V{7,-13,5};const V d=norm(to-from);float t=600;V n;const int row=ray(from,d,t,n);if(row!=-4){logline("NEWS round %d met row %d at %.1f of %.1f",i,row,t,len(to-from));continue;}News::shot(from+d*t,d);}};
  int fell=0;const V left=c->p;if(f==0)fire({-6.3f,1.05f,0},4);else if(f==1)fire({-.75f,1.1f,0},5);else if(f==2)fire({News::seat.x,.25f,News::seat.z},6);else if(f==3)Arsenal::explode(c->p-c->b.y*1.2f,{0,1,0},3.5f,0);else if(f==4)fire({.3f,.1f,0},1);
  else{Flight::launch06(0,2,false);auto& a=Flight::plane;const V d=norm(V{c->v.x,0,c->v.z});a.p=c->p-d*170.f+V{0,1.5f,0};a.pitch=a.bank=0;a.v=d*80.f;a.gear=a.gearDown=0;a.grounded=0;a.assist=0;a.yaw=atan2f(a.v.x,-a.v.z);if(a.pilot){Flight::leave();a.pilot=0;a.walkers[0].inside=0;}}
  const int phase0=c->phase;V down={};for(;fell<60*45;fell++){at=c->p;if(f==5&&c->phase<News::TailGone&&fell<240){auto& a=Flight::plane;const V d=norm(c->p-a.p);a.v=d*80.f;a.yaw=atan2f(d.x,-d.z);a.pitch=a.bank=0;}run(1);if(shots&&only>=0&&(fell==20||fell==70||fell==150||fell==260)){sprintf(name,"fall%03d",fell);char tag[20];sprintf(tag,"%s",name);photo(tag,c->p+norm(eye-c->p)*24.f+V{0,3,0},c->p);}if(c->phase==News::Settling&&down.y==0)down=c->p;if(c->phase==News::Down&&fell>1)break;if(f==4&&fell>240)break;}
  const float g=floorY(c->p+V{0,1,0},8);News::own_=true;V p,n;const float under=level(c->p+V{0,.5f,0},8);News::own_=false;
  const bool solid=overlap(c->p,{.3f,.3f,.3f});float t=9;V nn;const bool shut=Flight::airportRay(c->p+V{0,5,0},{0,-1,0},t,nn);const int now_=c->phase;
  run(60*(only>=0?14:4));at=c->p;int dead=0,near=0,call=0;for(int i=0;i<C::count;i++){auto& s=C::souls[i];if(len(s.p-c->p)>14)continue;++near;dead+=s.state==C::Down&&s.dead;}for(auto& q:E::calls)call+=q.on;
  if(shots&&only>=0){const V o=C::level(eye-c->p);photo("wreck",c->p+o*13.f+V{0,5,0},c->p);photo("wreck-near",c->p+E::rightOf(o)*8.f+V{0,2,0},c->p);}
  const bool ok=!struck&&far<14&&(f==4?now_==News::Flying:now_==News::Down&&solid&&shut&&c->p.y-under<1.7f&&c->p.y-under>.5f);failed+=!ok;
  logline("NEWS %-7s %s came in %ds, ring %.0f high %.0f (lowest %.0f, off its ring %.1f, leaned %.2f, touched %d) | hit: phase %d, down after %.1fs %.0fm away, phase %d soft %d tail %d fire %.2f, stands %.2f off the ground %.2f, solid %d ray %d | people by it %d dead %d calls %d",fates[f],ok?"PASS":"FAIL",came,c->ring,c->high-c->centre.y,low,far,tilt,struck,phase0,fell/60.f,len(V{c->p.x-left.x,0,c->p.z-left.z}),now_,c->soft,c->tail,c->fire,c->p.y-g,c->p.y-under,solid,shut,near,dead,call);
  if(only<0){Flight::reset();News::reset();}
 }
 logline("MAP NEWS %s failed=%d",failed?"FAIL":"PASS",failed);if(failed)fail("The news helicopter does not behave");
}
}
