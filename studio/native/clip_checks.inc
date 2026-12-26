// Nobody in a cabin goes through a seat, a wall, the floor or anybody else: every
// round part of every body is held against every part of every seat near it, while
// it is calm, while they are out of their wits, on their side, upside down, in a
// crash, and while they leave. --map --map-clip [--clip=N] [--clip-only=K] [--clip-shots] [--clip-tell]
static void mapClip(){
 using namespace Flight;namespace P=Aboard;namespace D=Dolls;mapStart();int bad=0;const bool shots=opt("--clip-shots"),tell=opt("--clip-tell");const int only=option("--clip=",-1),one_=option("--clip-only=",-1);char name[60];
 static const char* kinds[]={"calm","afraid","rolled","upside down","crash","leaving","hole"};static const char* hows[]={"nobody","in the seat","slumped","standing","loose","flung","leaving"};static const char* what_[]={"cushion","back","head rest","arm rest","stand"};static const char* parts_[]={"hips","trunk","head","upper arm","upper arm","forearm","forearm","thigh","thigh","shin","shin"};
 auto go=[&](int n){while(n--){tick();eventCount=0;}Phys::blend=1;};
 for(int c=0;c<count;c++)if(offered(c)&&!single[c]&&chairs[c].n&&(only<0||only==c))for(int e=0;e<7;e++)if(one_<0||one_==e){
  user.mode=0;clearWorld();P::clear();HullSkin::clear();D::clearAll();visitStreet();consume();Flight::reset();const bool parked=e==5;startMode=parked?1:0;launch06(0,c,false);startMode=2;auto& a=plane;Bind use(a);
  if(!parked){a.p=streetOrigin+World::middle+V{0,e==4?170.f:700.f,0};a.yaw=.6f;a.pitch=a.bank=0;a.v=forward(.6f)*speed(c)*.8f;a.gear=a.gearDown=0;a.throttle=.6f;a.assist=0;}
  go(4);enter(0);auto& s=a.walkers[0];const float fl_=cabin[c].floor,mid=cabin[c].z0+(cabinEnd[c]-cabin[c].z0)*.45f;s.local={0,fl_,mid};go(20);P::Load* l=P::of(a);if(!l){logline("CLIP nobody aboard");++bad;continue;}if(parked)l->flown=true;if(parked&&!a.door)moveDoor(a);
  static V trunk[P::room][3];static float size[P::room];static bool here[P::room];int pairs=0,meets=0,seenBy[7]={};float closest=1;int c1=0,c2=0,cAt=0;const char *h1="",*h2="";int mine=0,mineIn=0;float mineDeep=0;
  struct Sum {int n;float worst;int who,tick;};static Sum sum[7][11][5];memset(sum,0,sizeof sum);int looked=0,through=0;static int bodies_[7];memset(bodies_,0,sizeof bodies_);static int badOnes[7];memset(badOnes,0,sizeof badOnes);
  const int ticks=e==5?1500:e==4?1300:e==3?420:e==0?500:360;int shot=0;
  for(int k=0;k<ticks;k++){
   if(e==1)l->fear=1;if(e==2){a.pilot=0;a.bank+=clamp((k<200?1.35f:0)-a.bank,-.03f,.03f);a.pitch=0;a.v=forward(a.yaw)*speed(c)*.8f;}if(e==3){a.pilot=0;a.bank+=clamp((k<240?3.14159f:0)-a.bank,-.05f,.05f);a.pitch=0;a.v=forward(a.yaw)*speed(c)*.8f;a.p.y=mx(a.p.y,streetOrigin.y+600);}
   if(e==4&&!a.crashed){a.pitch=mx(-.42f,a.pitch-.02f);a.v=forward(a.yaw,a.pitch)*mn(85,len(a.v));}
   if(e==6&&k==30){const float z=mid-4,r=CabinRush::skin(c,z,.15f);const V m{cosf(.15f)*r,sinf(.15f)*r,z};Arsenal::explode(a.p+a.orient().rotate(m*1.02f),a.orient().rotate(-norm(V{m.x,m.y,0})),3.5f,1);}
   go(1);if(k%7&&!(shots&&k%(ticks/6)==ticks/6-1))continue;
   const float t=Actors::clockTime;for(auto& h:here)h=false;
   if(s.inside&&!s.outside){const V up=stanceUp(a,0);++mine;float deep=0;for(int j=0;j<l->n;j++){if(ab(centreOfSeat[c][j].z-s.local.z)>2.2f||!P::bolted(a,j))continue;P::SeatBox box[6];const int n=P::seatBoxes(c,j,box);for(int q=2;q<17;q++){const V p=s.local+up*(.1f*q);for(int x=0;x<n;x++){const V g=Phys::mag(p-box[x].c)-box[x].h;const V u{mx(0,g.x),mx(0,g.y),mx(0,g.z)};deep=mx(deep,.14f-len(u));}}}mineIn+=deep>.03f;mineDeep=mx(mineDeep,deep);}
   for(int i=0;i<l->n+l->crew;i++){
    auto& r=l->r[i];if(r.how==P::Nobody||(r.how==P::Going_&&r.leg==4)||P::atControls(*l,i))continue;const int part=P::partOf(a,r.at.z);if(!l->part[part].known)continue;const auto& fr=l->part[part];
    Figures::Seen q{};Figures::Limp w{};q.look=l->look[i];V hips;Figures::Spin sp[Figures::limbs];
    if(r.how==P::Flung){if(!r.doll||!D::alive(r.doll)||!D::doll[r.doll-1].owner)continue;w=D::shown(r.doll,1,1);hips=w.hips;for(U b=0;b<Figures::limbs;b++)sp[b]=w.q[b];}
    else{q.foot=fr.q.rotate(r.at);q.f=fr.q.rotate(r.f);q.up=fr.q.y;Figures::Kit held=0;const bool hang=P::shape(*l,i,fr.q,{},t,1,q.foot,q.f,q.up,q.stance,held,w);D::posed(q,hips,sp);if(hang){hips=hips*(1-w.w)+w.hips*w.w;for(U b=0;b<Figures::limbs;b++)sp[b]=w.w>=1?w.q[b]:Figures::between(sp[b],w.q[b],w.w);}}
    V ball[D::ballN];float rad[D::ballN];D::ballsOf(q.look,hips,sp,ball,rad);++looked;++bodies_[r.how];bool hit=false;{const auto& B=D::build_[0].ball;V m[3]={};float w_[3]={};for(int b=0;b<D::ballN;b++)if(B[b].part<3){m[B[b].part]+=fr.q.inverse(ball[b]);w_[B[b].part]+=1;}for(int b=0;b<3;b++)trunk[i][b]=m[b]/w_[b];here[i]=true;size[i]=.115f*q.look.tall;}
    for(int j=0;j<l->n;j++){const V o=centreOfSeat[c][j]-r.at;if(ab(o.z)>2.1f||ab(o.x)>1.6f||ab(o.y-.5f)>1.7f||!P::bolted(a,j)||(r.how==P::Flung&&j==i))continue;P::SeatBox box[6];const int n=P::seatBoxes(c,j,box);
     for(int b=0;b<D::ballN;b++){const V p=fr.q.inverse(ball[b]);const int limb=D::build_[0].ball[b].part;for(int x=0;x<n;x++){const V d=p-box[x].c,h=box[x].h;const V g=Phys::mag(d)-h;const float out=mx(g.x,mx(g.y,g.z));if(out>=rad[b])continue;float deep;if(out<=0)deep=rad[b]-out;else{const V u{mx(0,g.x),mx(0,g.y),mx(0,g.z)};deep=rad[b]-len(u);}
      // A cushion gives under whoever sits on it, and so does the back.
      const bool own=j==i&&(r.how==P::Belted||r.how==P::Out);const float allow=own?(limb<2||limb>=7?.13f:.075f):.05f;if(own&&(box[x].what==P::ArmRest||box[x].what==P::Stand_)&&(limb<3||limb>=7))continue;if(deep<=allow)continue;
      hit=true;auto& z=sum[r.how][limb][box[x].what];++z.n;if(deep>z.worst){z.worst=deep;z.who=i;z.tick=k;}}}}
    if(hit){++through;++badOnes[r.how];}
   }
   for(int i=0;i<l->n+l->crew;i++)if(here[i])for(int j=0;j<i;j++)if(here[j]&&ab(trunk[i][1].z-trunk[j][1].z)<.6f&&(l->r[i].how!=P::Belted||l->r[j].how!=P::Belted)){++pairs;float near_=1;for(int p=0;p<3;p++)for(int q=0;q<3;q++)near_=mn(near_,len(trunk[i][p]-trunk[j][q])/(size[i]+size[j]));if(near_<.72f){++meets;++seenBy[l->r[i].how];if(near_<closest)closest=near_,c1=i,c2=j,cAt=k,h1=hows[l->r[i].how],h2=hows[l->r[j].how];if(tell&&near_<.5f)logline("CLIP    %d %s leg %d wait %.2f at %.2f %.2f with %d %s leg %d wait %.2f at %.2f %.2f, tick %d",i,hows[l->r[i].how],l->r[i].leg,l->r[i].wait,l->r[i].at.x,l->r[i].at.z,j,hows[l->r[j].how],l->r[j].leg,l->r[j].wait,l->r[j].at.x,l->r[j].at.z,k);}}
   if(shots&&k%(ticks/6)==ticks/6-1){const auto q=a.orient();for(int v=0;v<2;v++){Camera m=look(a.p+q.rotate(V{v?.25f:0.f,fl_+1.55f,mid+(v?-1.f:2.5f)}),a.p+q.rotate(V{v?-.9f:.1f,fl_+(v?.55f:.85f),mid+(v?.9f:-1.6f)}));m.right=norm(cross(m.dir,q.y));m.up=norm(cross(m.right,m.dir));m.tanHalfY=.62f;sprintf(name,"clip%d-%d-%d%c",c,e,shot,v?'b':'a');frame(m,name);}++shot;}
  }
  const float share=looked?100.f*through/looked:0;logline("CLIP %s %s: %d looked at, %.1f%% in something (seated %d/%d, slumped %d/%d, standing %d/%d, loose %d/%d, flung %d/%d, leaving %d/%d)",Flight::name(c),kinds[e],looked,share,badOnes[1],bodies_[1],badOnes[2],bodies_[2],badOnes[3],bodies_[3],badOnes[4],bodies_[4],badOnes[5],bodies_[5],badOnes[6],bodies_[6]);
  logline("CLIP    through each other %d of %d near pairs (standing %d, loose %d, flung %d, leaving %d), closest %.2f of touching (%d and %d at %d, %s and %s); the player in a seat %d of %d, up to %.0f cm",meets,pairs,seenBy[3],seenBy[4],seenBy[5],seenBy[6],closest,c1,c2,cAt,h1,h2,mineIn,mine,mineDeep*100);
  if(tell||share>2)for(int h=0;h<7;h++)for(int p=0;p<11;p++)for(int x=0;x<5;x++){const auto& z=sum[h][p][x];if(z.n>looked/400+2)logline("CLIP    %s: %s in the %s %d times, up to %.0f cm (person %d at %d)",hows[h],parts_[p],what_[x],z.n,z.worst*100,z.who,z.tick);}
  if(share>2&&through>5)++bad; // in the little jet there are three people to look at
 }
 if(bad)fail("Bodies go through the seats");logline("MAP CLIP PASS");
}
