// Split an already free component. Move each local origin to its own
// sampled centroid without moving a single point of skin at release.
// The parent's velocity is the new pair's mass-weighted velocity.
namespace Sections {
struct Cloud {
 V sum;int n;
 void add(V p){sum+=p;++n;}
 V centre()const{return sum/float(n);}
};
static void separate(Debris& core,Debris& outer,V in,V out,float share,float shock){
 auto& a=currentAir();
 auto q=core.orient();V offset=q.rotate(out-in);
 V axis=norm(offset),across=cross(axis,q.y);
 float kick=clamp((shock-10.f)*.051f,.35f,4.1f);
 V differential=limit(cross(core.omega,offset),11.f)+axis*kick;
 V spin=limit(across*(kick/mx(1.1f,len(offset)*.32f)),1.15f);
 outer=core;
 outer.mass=core.mass*share;core.mass-=outer.mass;
 outer.p+=q.rotate(out-core.pivot);outer.pivot=out;
 core.p+=q.rotate(in-core.pivot);core.pivot=in;
 outer.v+=differential*(1-share);core.v-=differential*share;
 outer.omega=limit(outer.omega+spin*(1-share),5.f);
 core.omega=limit(core.omega-spin*share,5.f);
 outer.quiet=core.quiet=0;outer.away=core.away=1;
 ++a.breaks;
 puff({(outer.p+core.p)*.5f,.31f,0x9ca6ad,4,(outer.v+core.v)*.5f});
}
// Each free panel can itself tear at the next strike. Do not change
// the area or control authority of the surviving aircraft a second time.
static bool panel(int owner,float station,float shock){
 auto& a=currentAir();auto& m=fleet[a.model];
 if(streetMode||shock<13||!(wing(owner)||(owner>=6&&owner<wingEnd)))return false;
 int k=2+(owner&1),slot=k+4;
 while(slot<wingEnd&&a.piece[slot].away)slot+=2;
 if(slot>=wingEnd)return false;
 auto& b=a.piece[owner];
 if(!b.away||b.mass<.014f)return false;
 float half=span(a.model)*.5f;
 float l=owner==k?m.spec.radius*.95f:b.lo,h=owner==k?a.spar[k].reach:b.hi;
 float r=mn(h,half),width=r-l;
 float minPanel=mx(.83f,wingRadius[a.model]*2.42f);
 if(width<2*minPanel)return false;
 float inset=mx(minPanel,.285f*width);
 float cut=clamp(station,l+inset,r-inset);
 // Preserve the two outer turbines on the Sovereign. They belong to
 // the wing mesh and cannot be clipped through the middle of a fan.
 if(a.model==7&&cut>23.45f&&cut<28.75f){
  cut=cut<26.1f?23.45f:28.75f;
  if(cut<l+minPanel||cut>r-minPanel)return false;
 }
 Cloud inner={},outer={};
 for(int i=0;i<m.n;i++){
  auto& p=m.samples[i];if(p.part!=k||fragment(a,p)!=owner)continue;
  (ab(p.p.x)<cut?inner:outer).add(p.p);
 }
 if(inner.n<2||outer.n<2)return false;
 // Integrate the same tapered chord used by the flight lift model.
 auto area=[&](float x){return x*(1-.5f*taper[a.model]*x/half);};
 float share=(area(r)-area(cut))/(area(r)-area(l));
 auto& tip=a.piece[slot];
 separate(b,tip,inner.centre(),outer.centre(),share,shock);
 tip.lo=cut;tip.hi=owner==k&&slot==k+4?1.12f*half:h;
 if(owner==k)a.spar[k].reach=cut;else b.hi=cut;
 return true;
}
static bool tail(float shock){
 auto& a=currentAir();auto& m=fleet[a.model];
 if(streetMode||!a.snapped||!a.piece[1].away||a.piece[aftBay].away||shock<23)return false;
 // The aft skin is already clear of the cabin. Only separate a bay
 // where there are surviving physical stations on both sides.
 float hi=a.seam+.58f*(m.joint[1].pivot.z-a.seam);
 if(hi-a.seam<1.65f)return false;
 Cloud aft={},bay={};
 for(int i=0;i<m.n;i++){
  auto& p=m.samples[i];if(fragment(a,p)!=1||cutOut(a,p))continue;
  if(p.part||p.p.z>=hi)aft.add(p.p);else bay.add(p.p);
 }
 if(!bay.n||!aft.n)return false;
 auto& body=a.piece[aftBay];
 separate(a.piece[1],body,aft.centre(),bay.centre(),.34f,shock);
 body.lo=a.seam;body.hi=hi;
 return true;
}
static void release(int k){
 auto& a=currentAir();
 if(!a.crashed||streetMode||(!wing(k)&&k!=1))return;
 float shock=mx(a.load*speed(a.model),mx(a.startSpeed-len(a.v),-a.v.y));
 if(a.impactTick&&a.age-a.impactTick<22)shock=mx(shock,a.impactSpeed);
 if(k==1){tail(shock);return;}
 if(shock<16)return;
 float reach=a.spar[k].reach;
 float at=reach*(k==2?.71f:.64f);
 if(a.impactTick){
  float x=a.orient().inverse(a.impactSite-a.p).x;
  if((k==2?-x:x)>fleet[a.model].spec.radius)at=ab(x);
 }
 if(panel(k,at,shock)&&shock>39)
  panel(k,a.spar[k].reach*.56f,shock*.81f);
}
} // namespace Sections
