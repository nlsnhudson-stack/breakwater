// What each window belongs to. A pane made in Studio says how brightly its room
// is lit in the last four bits of its colour. Here, once for each different
// building, every lamp is given the number of the window it shines out of, so
// that both go out together, and every pane learns how high above its own floor
// it stands, for the room drawn behind it from far off (drawnRoom, renderer.inc).
namespace World {
static bool glazing(const Box& b){return (b.flags&255u)==5u&&(b.rgb&0xfffff0u)==0x92bbc0u;}
static float chance(U q){q^=q>>15;q*=0x2c1b3c6du;q^=q>>12;q*=0x297a2d39u;q^=q>>15;return float(q>>8)*(1.f/16777216.f);}
constexpr U bellGlass=0x92bcceu;
static void furnish(int part){
 const auto& t=parts[part];if(!t.owners)return;Box* src=(Box*)(data+t.offset);const int rows=int(t.rows);
 int nl=0,ng=0,nf=0,nw=0;U top=0;
 for(int k=0;k<rows;k++){
  Box& b=src[k];const U kind=b.flags&255u;top=mx(top,b.group/100);
  if(kind==7u&&(b.rgb&0xff0000u)==0xfd0000u)b.rgb-=0x010000u;
  if(b.flags&16384u)continue;
  // Bell Street's own windows, made before panes had numbers, get theirs here.
  if(kind==5u&&(b.rgb&0xffffffu)==bellGlass&&b.p.y-.5f*b.s.y>2.9f&&b.s.y>.4f&&mx(b.s.x,b.s.z)>.25f&&mn(b.s.x,b.s.z)<.12f)
   b.rgb=0x92bbc0u|(3u+U(11*chance(b.group*131u+U(int(b.p.x*.28f+90))*7u+U(int(b.p.z*.2f+90))*977u)));
  nl+=kind==7u&&!(b.flags&1024u)&&RoomPower::lamp(b);ng+=glazing(b);
  nf+=b.s.x*b.s.z>=5&&b.s.y<.95f&&kind!=5u;nw+=kind!=5u&&kind<7u&&b.s.y>1.2f&&mx(b.s.x,b.s.z)>.6f&&mn(b.s.x,b.s.z)<.7f;
 }
 if(!ng)return;
 int* lamps=make<int>(nl+1);int* panes=make<int>(ng);int* floors=make<int>(nf+1);int* walls=make<int>(nw+1);V* lo=make<V>(int(top)+1);V* hi=make<V>(int(top)+1);
 for(U i=0;i<=top;i++){lo[i]={1e9f,1e9f,1e9f};hi[i]=-lo[i];}nl=ng=nf=nw=0;
 for(int k=0;k<rows;k++){
  const Box& b=src[k];const U kind=b.flags&255u;if(b.flags&16384u)continue;auto& l=lo[b.group/100];auto& h=hi[b.group/100];
  l={mn(l.x,b.p.x-.5f*b.s.x),0,mn(l.z,b.p.z-.5f*b.s.z)};h={mx(h.x,b.p.x+.5f*b.s.x),0,mx(h.z,b.p.z+.5f*b.s.z)};
  if(kind==7u&&!(b.flags&1024u)&&RoomPower::lamp(b))lamps[nl++]=k;if(glazing(b))panes[ng++]=k;
  if(b.s.x*b.s.z>=5&&b.s.y<.95f&&kind!=5u)floors[nf++]=k;if(kind!=5u&&kind<7u&&b.s.y>1.2f&&mx(b.s.x,b.s.z)>.6f&&mn(b.s.x,b.s.z)<.7f)walls[nw++]=k;
 }
 for(int i=0;i<ng;i++){
  Box& g=src[panes[i]];const float foot=g.p.y-.5f*g.s.y;float best=-1e9f;
  for(int j=0;j<nf;j++){const Box& f=src[floors[j]];const float y=f.p.y+.5f*f.s.y;if(y>foot+.2f||y<=best||ab(f.p.x-g.p.x)>.5f*f.s.x+1.2f||ab(f.p.z-g.p.z)>.5f*f.s.z+1.2f)continue;best=y;}
  g.rgb=(g.rgb&0xffffffu)|U(clamp((foot-(best<-1e8f?foot-.8f:best))*4+.5f,0,7))<<28;
 }
 int* close=make<int>(nw+1);
 for(int i=0;i<nl;i++){
  Box& lamp=src[lamps[i]];int nc=0,pick=-1;float least=1e9f;
  for(int j=0;j<nw;j++){const Box& w=src[walls[j]];if(ab(w.p.x-lamp.p.x)<7.6f+.5f*w.s.x&&ab(w.p.z-lamp.p.z)<7.6f+.5f*w.s.z&&ab(w.p.y-lamp.p.y)<1.6f+.5f*w.s.y)close[nc++]=walls[j];}
  for(int j=0;j<ng;j++){
   const Box& g=src[panes[j]];const V d=g.p-lamp.p;if(g.group/100!=lamp.group/100||ab(d.y)>2.5f||dot(d,d)>=mn(60.f,least))continue;
   const V c=(lo[g.group/100]+hi[g.group/100])*.5f-g.p;const float room=g.s.x<g.s.z?c.x:c.z,side=g.s.x<g.s.z?-d.x:-d.z;if(room*side<=0||ab(side)<.2f)continue;
   bool open=true;
   for(int q=0;q<nc&&open;q++){
    // Where the line from lamp to glass meets the wall's middle plane.
    const Box& w=src[close[q]];const bool thinX=w.s.x<w.s.z;const float run=thinX?d.x:d.z;if(ab(run)<.05f)continue;
    const float at=((thinX?w.p.x:w.p.z)-(thinX?lamp.p.x:lamp.p.z))/run;if(at<.04f||at>.93f)continue;const V p=lamp.p+d*at;
    open=!(ab(p.y-w.p.y)<.5f*w.s.y&&ab(thinX?p.z-w.p.z:p.x-w.p.x)<.5f*(thinX?w.s.z:w.s.x));
   }
   if(open){pick=panes[j];least=dot(d,d);}
  }
  if(pick>=0)lamp.rgb=(lamp.rgb&0xff00fff0u)|0xfd0000u|(src[pick].rgb&15u);
 }
 dealloc(close);dealloc(lamps);dealloc(panes);dealloc(floors);dealloc(walls);dealloc(lo);dealloc(hi);
}
static void furnishAll(){
 const double t=now();parallel(int(head.parts),16,[](int a,int b){for(int k=a;k<b;k++)furnish(k);});logline("WORLD rooms ms=%.1f",1000*(now()-t));
}
// The rooms of one copy which are dark tonight. Doorways and halls mostly keep
// their light; of the rest about half are lit, more in some houses.
static U outTonight(U seed){
 U q=1u;const float share=.40f+.28f*chance(seed*37u+5u);
 for(U k=1;k<16;k++)if(chance(seed*101u+k*17u)>(k==12?.9f:k==11||k==8?.68f:share))q|=1u<<k;
 return q;
}
}
