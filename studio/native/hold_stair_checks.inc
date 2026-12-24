// Inside LondonHelmQA. Walk each companionway continuously, reversing
// on the upper landing without replacing the walker or clearing gravity.
static void stairs(){
 auto& motion=M::OnDeck::motion[0];auto saved=motion;
 int legs=0;
 for(int model=0;model<M::Kit::oceanCount;model++){
  int v=M::Kit::first+model;
  U type=M::Kit::craft(v).type;if(!M::Hull::large(type))continue;
  M::Hull::Damage damage={};
  for(int cell=0;cell<6;cell++){
   V base=M::Hull::stairBase(v,cell),top=M::Hull::stairTop(v,cell);
   M::Walker w={M::OnDeck::nearestDeck(v,base),base,0,0};
   M::Hull::Cabin::Water water={};motion={};
   for(int leg=0;leg<2;leg++){
    V target=leg?base:top;
    float dir=leg?-1.f:1.f;
    int ticks=0,idle=0,stuck=0;
    float worst=0,steepest=0;
    bool valid=true;
    for(;ticks<255&&idle<12;ticks++){
     V old=w.foot;
     float remaining=(target.x-old.x)*dir;
     float input=dir*clamp(remaining/.06f,0.f,1.f);
     if(remaining<.001f)idle++;
     if(!M::walkDeck(w,v,damage,input,0,1.f/60,false,0,&water)||!w.deck){
      valid=false;break;
     }
     if(remaining>.015f&&ab(w.foot.x-old.x)<.001f){
      if(++stuck>=8)break;
     }else stuck=0;
     // A missing flight must not pass by falling onto the keel.
     float progress=clamp((w.foot.x-base.x-.85f)/(top.x-base.x-1.7f),0,1);
     worst=mx(worst,ab(w.foot.y-(base.y+progress*(top.y-base.y))));
     steepest=mx(steepest,w.foot.y-old.y);
    }
    bool pass=valid&&idle==12&&motion.grounded&&len(w.foot-target)<.025f&&
              steepest<=.211f&&worst<.85f&&M::Hull::bayAt(type,w.foot)==cell;
    if(!pass){
     logline("STAIRS FAIL model=%d cell=%d down=%d tick=%d idle=%d stuck=%d valid=%d grounded=%d deck=%d",
             model,cell,leg,ticks,idle,stuck,valid,motion.grounded,w.deck);
     logline("STAIRS foot=%.4f %.4f %.4f target=%.4f %.4f %.4f rise=%.4f deviation=%.4f",
             w.foot.x,w.foot.y,w.foot.z,target.x,target.y,target.z,steepest,worst);
     V probe=w.foot+V{dir*.06f,0,0};
     M::Hull::each(damage,v,[&](const M::Hull::Piece& p){
      if(ab(probe.x-p.p.x)>p.h.x+.24f||ab(probe.z-p.p.z)>p.h.z+.24f||p.p.y+p.h.y<=probe.y+.002f||
         p.p.y-p.h.y>=probe.y+1.79f)return;
      logline("STAIRS obstruction at %.4f %.4f %.4f half=%.4f %.4f %.4f rgb=%x",
              p.p.x,p.p.y,p.p.z,p.h.x,p.h.y,p.h.z,p.rgb);
     });
    }
    check(pass,"continuous hold stair traversal");legs++;
   }
  }
  logline("STAIRS model=%d holds=6 traversals=12",model);
 }
 motion=saved;
 check(legs==36,"all 18 companionways in both directions");
 logline("STAIRS PASS holds=%d traversals=%d",legs/2,legs);
}
