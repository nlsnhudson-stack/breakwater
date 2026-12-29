namespace WeaponSettings {
struct Detail {V p,size;U colour,material;};
struct Design {V sight;float zoom;U paint,n;Detail detail[12];};
static_assert(sizeof(Design)==408);
static Design designs[4];static bool tried,loaded;
static int slot(int tool){return tool==15?0:tool==3?1:tool==2?2:tool==4?3:-1;}
static const Design* find(int tool){
 int i=slot(tool);if(i<0)return nullptr;
 if(!tried){
  tried=true;H f=openf("weapons.bin");if(!valid(f))return nullptr;
  U tag=0;loaded=get(f,&tag,4)&&tag==0x31575042&&get(f,designs,sizeof designs);closef(f);
  for(auto& d:designs){
   loaded=loaded&&d.zoom>=1&&d.zoom<=6&&d.n<=12&&dot(d.sight,d.sight)<40000;
   for(U j=0;loaded&&j<d.n;j++){auto& b=d.detail[j];loaded=b.material<=4&&dot(b.p,b.p)<40000&&dot(b.size,b.size)<40000&&b.size.x>0&&b.size.y>0&&b.size.z>0;}
  }
 }
 return loaded?designs+i:nullptr;
}
static float lens(int who){
 const Design* d=find(who?Toy::guestSelected:Toy::selected);
 return 1-aim06[who]*(d?1-1/d->zoom:.42f);
}
static bool scope(int who,int tool){return aim06[who]>.83f&&slot(tool)>=2&&find(tool);}
}
