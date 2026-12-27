// The scene sends positions and stable event keys. Only the mixer advances
// playback, even when several video frames pass between audio callbacks.
struct Spot {
 U key;int id,wait,cool;float pos,gain,rate,lp;Location where;
 void add(float* l,float* r,const Location& src,int family,int repeat=0){
  if(cool)--cool;
  if(!id&&src.id&&(!repeat?src.id!=key:!cool)){
   bool firstOrder=family==BedAudio::Police0&&!key;
   key=src.id;where=src;id=firstOrder?family:BedAudio::choose(family);
   if(firstOrder)BedAudio::previous[family]=0;
   pos=lp=0;
   wait=int(src.dist*SR/343);gain=src.gain*(.92f+.16f*roll());
   rate=(.963f+.074f*roll())*(2.f/3);cool=repeat;
  }
  if(!id)return;
  if(wait>=N){wait-=N;return;}
  float a,b;pans(where.pan,a,b);
  for(int i=wait;i<N;i++){
   if(pos>=BedAudio::entries[id].frames){id=0;break;}
   float y=gain*hush(lp,BedAudio::read(id,pos),.78f/(1+.024f*where.dist+(where.wall?5:0)));
   l[i]+=a*y;r[i]+=b*y;pos+=rate;
  }
  wait=0;
 }
};
struct Response {
 Spot ladder,order,hit;
 BedAudio::Layer blade,nearRotor,farRotor;
 U cutting;int bladeId,wait;float rpm,lpL,lpR;
 void add(float* l,float* r){
  ladder.add(l,r,scene.ladder,BedAudio::Ladder0);
  order.add(l,r,scene.police,BedAudio::Police0,1220);
  hit.add(l,r,scene.rotorHit,BedAudio::Plate0);
  auto& saw=scene.saw;
  if(saw.id&&cutting!=saw.id){
   bladeId=BedAudio::choose(BedAudio::Saw0);cutting=saw.id;wait=int(saw.dist*SR/343);
  }
  static float x[N],y[N];memset(x,0,sizeof x);memset(y,0,sizeof y);
  wait=mx(0,wait-N);
  blade.fill(x,y,bladeId,wait?0:saw.gain,.95f+.065f*(cutting%7)/6,.16f,saw.pan);
  float filter=.82f/(1+.022f*saw.dist+(saw.wall?5:0));
  for(int i=0;i<N;i++){l[i]+=hush(lpL,x[i],filter);r[i]+=hush(lpR,y[i],filter);}
  auto& h=scene.rotor;
  hush(rpm,scene.rotorSpeed,.085f);
  float rate=mx(.11f,rpm)*h.rate,volume=h.gain*mn(1,rpm*3);
  nearRotor.fill(l,r,BedAudio::RotorNear,volume*.62f,rate,.21f,h.pan);
  farRotor.fill(l,r,BedAudio::Rotor,volume*.58f,rate,.43f,h.pan);
 }
};
static Response response;
