// Build a lightweight breakable shell from the actual coach triangles.
// Positions in the mesh are (right, up, -forward). Quantise only the
// detached panels. A wheel is a separate assembly, even inside an arch.
// Zones are semantic car parts (Cars06::partForZone): lower bays are
// boot / rear quarter / doors / bonnet, upper bays are the windows, and
// glass (coat 8) always belongs to its bay's window zone even where a
// raked windscreen dips below the belt line, so windows shatter and shed
// as one assembly instead of leaving a glass strip on the door.
struct Block06 {V p,h;U ink;};
struct Shell06 { Phys::Pool<Block06> zone[24];U available; };
constexpr int modelCount=18+Cars06::merseySlots;
static Shell06 shells[modelCount];
static int streetType(int k){return Cars06::mersey(k)?18+(k-Cars06::merseyFirst):9+(k==7?5:k==1?3:k==3?4:k==2?1:k==9?8:k==8?6:k==11?2:0);}
static int type06(int k){
 if(streetMode)return streetType(k);
 return k==7?5:k==1?3:k==3?4:k==2||k==10?1:k==9?8:k==8?6:k==11?2:0;
}
static float bay06(int type){return type==3?2.25f:1.f;}
static float belt06(int type){return type==3?1.5f:type==4?1.25f:type==5?.75f:1.f;}
static int section06(int type,V p){
 return int(clamp(fl(p.x/bay06(type)+2.5f),0,4))*2+int(p.z>=0)+10*int(p.y>=belt06(type));
}
static void bake06(int type,B* data,int n,int count){
 struct Sample {U ink;int zone;};
 static Sample grid[48][21][16];
 __builtin_memset(grid,0,sizeof grid);
 V* v=(V*)data;float* sw=(float*)(data+24*n);float* axle=(float*)(data+32*n);
 U* indices=(U*)(data+56*n);auto& shell=shells[type];
 for(int i=0;i<count;i+=3){
  int id=indices[i];V p=v[id],a=v[indices[i+1]]-p,b=v[indices[i+2]]-p;
  int div=1+int(mx(len(a),len(b))*9);
  float* wheel=axle+4*id;
  int zone=wheel[3]>0?20+2*int(wheel[2]>=0)+int(wheel[0]>0):-1;
  U rgb=U(sw[id*2+1])&0xffffffu;
  int coat=int(sw[id*2])&15;U mat=coat==8?5:4;
  U ink=rgb|(mat<<24);
  for(int j=0;j<=div;j++)for(int k=0;k<=div-j;k++){
   V q=p+(a*float(j)+b*float(k))/float(div);
   int x=fl(-q.z*4)+24,y=fl(q.y*4),z=fl(q.x*4)+8;
   if(U(x)>=48||U(y)>=21||U(z)>=16)continue;
   auto& cell=grid[x][y][z];
   if(cell.ink&&(cell.zone>=20||(zone<0&&!(cell.ink&0xffffff))))continue;
   int cellZone=zone>=0?zone:coat==8?10+section06(type,{-q.z,0,q.x})
                                      :section06(type,{-q.z,q.y,q.x});
   cell={ink,cellZone};
  }
 }
 // Fuse adjacent identical blocks into boxes without filling cavities.
 for(int x=0;x<48;x++)for(int y=0;y<21;y++)for(int z=0;z<16;z++){
  auto s=grid[x][y][z];if(!s.ink)continue;
  int hi[3]={x+1,y+1,z+1},end[3]={48,21,16};
  for(int d=0;d<3;d++)while(hi[d]<end[d]){
   ++hi[d];bool ok=true;
   for(int i=x;i<hi[0];i++)for(int j=y;j<hi[1];j++)for(int k=z;k<hi[2];k++){
    auto& c=grid[i][j][k];if(c.ink!=s.ink||c.zone!=s.zone)ok=false;
   }
   if(!ok){--hi[d];break;}
  }
  for(int i=x;i<hi[0];i++)for(int j=y;j<hi[1];j++)for(int k=z;k<hi[2];k++)grid[i][j][k]={};
  V h=V{float(hi[0]-x),float(hi[1]-y),float(hi[2]-z)}*.125f;
  V at=V{float(x-24),float(y),float(z-8)}*.25f+h;
  shell.zone[s.zone].add({at,h-V{.003f,.003f,.003f},s.ink});
  shell.available|=1u<<s.zone;
 }
}
