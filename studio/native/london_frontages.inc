// Ordinary London plots only. Pick a local palette, then compare the actual
// footprint with plots already fitted on this street. A shared owner keeps
// one bond, one window pattern and one roof finish on all its elevations.
// All colours are applied after the city digest and decoration file load.
namespace London {
constexpr int original=15000,infill=92000,sites=original+2000;
struct Plot {
 V centre,half;
 U clay,roof,frame,stone,seed;
 int link,ridge;
 B finish,pattern,corner,units;
};
static Plot plots[sites];
static int bins[128*128];
static int slot(U id){return id<original?id:id-infill<2000?original+id-infill:0;}
static U tint(U c,int delta){
 return U(clamp(float(c>>16)+delta,0,255))<<16|
        U(clamp(float((c>>8)&255)+delta,0,255))<<8|U(clamp(float(c&255)+delta,0,255));
}
struct Fabric {U colour;B bond;};
constexpr Fabric brick[]={
 {0xc8a16b,1},{0xb08c60,1},{0x926e4a,1},{0xdaba85,1}, // London stocks
 {0x994931,2},{0xb96946,2},{0x823f34,2},{0xc68158,2}, // red rubber and orange
 {0xe2d6bf,6},{0xc7c1ae,6},{0xe7dfd0,6},{0xb6a79a,6}, // painted brick
 {0x68483b,4},{0x805951,4},{0x624b45,4},{0x785240,4}, // fired brown and purple
 {0xb5a589,5},{0xd1c2a4,5},{0x948e81,5},{0xa49b90,5}
};
static int cell(float n){return int(clamp(fl(n/128.f)+64,1,126));}
// Work from the broad weathering surface, not the lid of a lift room.
// Reserve each prospective bank of vents against existing glazing, stacks,
// access hatches and other rooftop equipment on this actual owner.
static void surveyDeck(int id,Plot& q,int row){
 auto& block=blocks[id];
 if(block.deck>=0&&roles[block.deck]==Deck)roles[block.deck]=Plain;
 block.deck=-1;
 if(q.ridge>=0||row<0)return;
 const auto& panel=boxes.plain[row];
 if(q.centre.y+q.half.y-panel.p.y>6.5f)return;
 block.deck=row;roles[row]=Deck;
 bool along=panel.s.x>=panel.s.z;
 float x=mx(panel.s.x,panel.s.z)*.5f,z=mn(panel.s.x,panel.s.z)*.5f;
 float side=(along?panel.p.z>=q.centre.z:panel.p.x>=q.centre.x)?1.f:-1.f;
 float top=panel.p.y+.5f*panel.s.y;
 if(x<2.5f||z<1.75f)return;
 for(int k=0;k<8;k++){
  U corner=((q.seed>>10)+k)%4;
  int units=x>6.5f&&k<4?2+int(q.seed%2):1;
  float u=(corner&1?-1:1)*(x-1.58f-.775f*(units-1));
  float n=(corner&2?-1:1)*(z-1.55f)*side;
  V p=panel.p+(along?V{u,0,n}:V{n,0,u});
  float w=.775f*units+.14f;
  bool clear=true;
  for(int j=ownerStart[id];j<ownerStart[id+1];j++){
   const auto& b=boxes.plain[ownerRows[j]];
   if(b.p.y+.5f*b.s.y<=top+.014f||b.p.y-.5f*b.s.y>=top+1.1f)continue;
   if(ab(b.p.x-p.x)<.5f*b.s.x+(along?w:.85f)&&ab(b.p.z-p.z)<.5f*b.s.z+(along?.85f:w)){
    clear=false;break;
   }
  }
  if(clear){q.corner=B(corner);q.units=B(units);return;}
 }
}
static void fit(){
 int count=0,painted=0,glazed=0,pitched=0,adjacent=0,matches=0,kit=0;
 for(int& head:bins)head=0;
 for(int i=1;i<sites;i++){
  // The low-numbered city contains monuments, bridges, airport and prop
  // owners. Keep the two older runs of terraced plots in this pass too.
  if(i<698&&!(i>=340&&i<=430)&&!(i>=493&&i<590))continue;
  int id=i<original?i:i-original+infill;
  int start=ownerStart[id],end=ownerStart[id+1];
  if(start==end)continue;
  bool added=i>=original;
  Plot& q=plots[i];q={};q.ridge=-1;
  V lo=blocks[id].lo,hi=blocks[id].hi;
  if(added){
   // Infill's first box is its surveyed foundation. Do not include
   // garden fences or loose items when comparing nearby frontages.
   const Box& foot=boxes.plain[ownerRows[start]];
   if(mn(foot.s.x,foot.s.z)>20)continue; // bespoke picture palaces
   lo=foot.p-foot.s*.5f;hi=foot.p+foot.s*.5f;
  }
  if(hi.x-lo.x<3||hi.z-lo.z<3)continue;
  int windows=0,brickWalls=0,deck=-1;
  for(int k=start;k<end;k++){
   int r=ownerRows[k];const Box& b=boxes.plain[r];
   if(!added&&r>=4143488)break;
   if(b.flags&~511u)continue;
   if((b.flags&255)==5&&b.s.y>.7f)windows++;
   if((b.flags&255)==3&&b.s.y>.6f)brickWalls++;
   if(added)hi.y=mx(hi.y,b.p.y+b.s.y*.5f);
   else if(tapers[r]){
    if(q.ridge<0||boxes.plain[q.ridge].p.y<b.p.y)q.ridge=r;
   }else if((b.flags==0||b.flags==4)&&b.s.y>.08f&&b.s.y<.8f&&b.p.y>3.4f&&
            mn(b.s.x,b.s.z)>2.95f&&b.s.x*b.s.z>.35f*(hi.x-lo.x)*(hi.z-lo.z)&&
            (deck<0||boxes.plain[deck].p.y<b.p.y))deck=r;
  }
  if(!windows)continue;
  q.centre=(hi+lo)*.5f;q.half=(hi-lo)*.5f;q.seed=noise(id*0x96db79u+471);
  if(!added)surveyDeck(id,q,deck);
  const V p=q.centre;
  bool modern=hi.y>29||brickWalls*5<windows;
  // West End stucco and stone, eastern stocks and warehouse browns,
  // southern red brick, northern mixed stock and rubbed red.
  int family=modern?4:p.x< -570&&ab(p.z)<1100?2:p.x>700?(p.z<0?0:3):p.z>600?1:0;
  int bin=cell(p.x)+128*cell(p.z);
  int weights[20]={},patterns[7]={};U slates=0;
  for(int x=-1;x<=1;x++)for(int z=-1;z<=1;z++)
   for(int j=bins[bin+x+128*z];j;j=plots[j].link){
    auto& a=plots[j];V d=p-a.centre,size=q.half+a.half;
    if(ab(d.x)>size.x+9||ab(d.z)>size.z+9)continue;
    adjacent++;patterns[a.pattern]++;
    slates|=1u<<((a.roof>>16)/8);
    for(int n=0;n<20;n++){
     U c=brick[n].colour,t=a.clay;
     int diff=int(ab(int(c>>16)-int(t>>16))+2*ab(int(c>>8&255)-int(t>>8&255))+ab(int(c&255)-int(t&255)));
     if(diff<92)weights[n]+=92-diff;
    }
   }
  int best=-100000;
  for(int n=0;n<20;n++){
   int score=int(noise(q.seed+n)%44)+(n/4==family?25:0)-weights[n]*3;
   if(score>best){best=score;q.clay=tint(brick[n].colour,int(noise(q.seed+300)%15)-7);q.finish=brick[n].bond;}
  }
  best=-100000;
  for(int n=0;n<7;n++){
   int score=int(noise(q.seed+n+23)%23)+(modern==(n>=4)?13:0)-patterns[n]*64;
   if(score>best){best=score;q.pattern=B(n);}
  }
  matches+=patterns[q.pattern];
  q.link=bins[bin];bins[bin]=i;
  constexpr U slate[]={0x424855,0x685149,0x744639,0x46454a,0x635b54,0x97593d,0x474e4e,0x393f46};
  constexpr U join[]={0xf3ebd9,0x364142,0x334f49,0x474443,0xdfd9c6,0xf1eee7,0x344353,0xcac3ab};
  constexpr U door[]={0x1b4436,0x773333,0x233445,0x1e272a,0x456465,0x503934,0x3f464c,0x913c2c};
  for(U step=0;step<8;step++){
   q.roof=tint(slate[((q.seed>>9)+step)%8],int(q.seed%13)-6);
   if(!(slates&(1u<<((q.roof>>16)/8))))break;
  }
  // Small changes of undertone are independent of the firing temperature.
  q.clay+=int(noise(q.seed+481)%9)-4;
  q.frame=blocks[id].frame=join[(q.seed>>15)%8];q.stone=blocks[id].stone;
  count++;kit+=added;pitched+=q.ridge>=0;
  for(int k=start;k<end;k++){
   int r=ownerRows[k];Box& b=boxes.plain[r];
   if(!added&&r>=4143488)break;
   if(b.flags&~511u)continue;
   U m=b.flags&255;
   if(!added&&tapers[r]){
    if(m!=0||mn(b.s.x,b.s.z)>1.35f)b.rgb=q.roof;
    continue;
   }
   if(!added&&roles[r]==Door){b.rgb=door[noise(q.seed+U(r))%8];continue;}
   if(!added&&roles[r]==Window){glazed++;continue;}
   if(m!=0&&m!=3)continue;
   float w=mx(b.s.x,b.s.z),d=mn(b.s.x,b.s.z),h=b.s.y;
   if(h<.29f||w<.31f||d<.23f||d>1.45f)continue;
   // Keep internal walls, lintels, signs, shop dressings and floor finishes.
   if(added){
    if(m!=3||HighStreet::taper(r)||h<.36f)continue;
   }else{
    V at=b.p-p;
    if(q.half.x-ab(at.x)-.5f*b.s.x>2.25f&&q.half.z-ab(at.z)-.5f*b.s.z>2.25f)continue;
    if(!m&&(h<.45f||(!modern&&!(b.flags&256)&&(d>.55f||w<1.08f))))continue;
   }
   int tone=(b.group%100==0?-6:0)+(h<.66f?5:0);
   b.rgb=tint(q.clay,tone+int(noise(q.seed+r)%7)-3);painted++;
  }
  if(q.ridge>=0){
   const Box& b=boxes.plain[q.ridge];
   if(mx(b.s.x,b.s.z)>4&&mn(b.s.x,b.s.z)<5)roles[q.ridge]=Ridge;
  }
 }
 logline("LONDON FRONTAGES owners=%d infill=%d walls=%d windows=%d pitched=%d adjacent=%d sameWindow=%d",
         count,kit,painted,glazed,pitched,adjacent,matches);
}
}
