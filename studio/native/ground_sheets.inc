// Included in Terrain. On a Studio map the road you see is a set of smooth strips,
// turned and tilted to follow the way, over unseen upright blocks which you stand
// on. Where the blocks have been dented the strips are cut up the same way, each
// along its own length, so the hole shows in tarmac, slabs, kerb and paint.
struct Flake {float x,z,X,Z,lift;U rgb;int next;};
struct Sheet {int row,head;float yaw,tilt,cy,sy,rise,fall,reach;};
static Phys::Pool<Flake> flakes;
static Phys::Pool<Sheet> sheets;
static void clearSheets(){if(cut)for(int i=0;i<sheets.n;i++)cut[sheets[i].row>>3]=0;sheets.n=flakes.n=sheetCuts=0;}
static V inSheet(const Sheet& s,V p){const V d=p-boxes[s.row].p;return {d.x*s.cy-d.z*s.sy,0,d.x*s.sy+d.z*s.cy};}
static Sheet sheetOf(int row){
 const Box& b=boxes[row];const U q=World::pose(row);Sheet s{row,-1,World::yawOf(q),World::tiltOf(q),1,0,0,0,0};
 const float lean=b.rgb&0x08000000u?float(int(b.flags)>>16)*(1.f/8192.f):0.f;
 s.cy=cosf(s.yaw);s.sy=sinf(s.yaw);s.rise=sinf(s.tilt)/cosf(s.tilt);s.fall=sinf(lean)/(cosf(lean)*cosf(s.tilt));s.reach=.5f*(b.s.x+b.s.z)+1;return s;
}
static bool crease(int row,V from,V path,float depth,float radial,bool apply){
 const Box& b=boxes[row];int n=-1;for(int i=0;i<sheets.n;i++)if(sheets[i].row==row)n=i;
 Sheet fresh=n<0?sheetOf(row):sheets[n];const V o=inSheet(fresh,from),to=inSheet(fresh,from+path),go=to-o;
 const float scale=radial>0?radial:scaleFor(depth),reach=1.39f*scale,hx=.5f*b.s.x,hz=.5f*b.s.z;
 // Paint and ironwork is a skin on the road. It goes where the road breaks.
 const bool skin=b.s.y<.05f;
 const float x=mx(-hx,fl((mn(o.x,to.x)-reach)*4)*.25f),z=mx(-hz,fl((mn(o.z,to.z)-reach)*4)*.25f);
 const float X=mn(hx,-fl((-mx(o.x,to.x)-reach)*4)*.25f),Z=mn(hz,-fl((-mx(o.z,to.z)-reach)*4)*.25f);
 if(X-x<.002f||Z-z<.002f)return false;
 if(!apply){ // does it come near enough to matter
  const V c{clamp(o.x+.5f*go.x,-hx,hx),0,clamp(o.z+.5f*go.z,-hz,hz)};const V off=c-o;const float inv=1.f/mx(.0001f,dot(go,go));
  return len(off-go*clamp(dot(off,go)*inv,0,1))<1.2f*scale;
 }
 if(n<0){fresh.head=flakes.add({-hx,-hz,hx,hz,0,b.rgb,-1});n=sheets.add(fresh);++sheetCuts;edited(row);cut[row>>3]|=B(1<<(row&7));}
 int current=sheets[n].head,head=-1;const float inv=1.f/mx(.0001f,dot(go,go));bool changed=false;
 auto keep=[&](Flake f,float a,float c,float e,float g){if(e-a<.0005f||g-c<.0005f)return;f.x=a;f.z=c;f.X=e;f.Z=g;f.next=head;head=flakes.add(f);};
 while(current>=0){
  const int id=current;const Flake old=flakes[id];current=old.next;const float a=mx(x,old.x),c=mx(z,old.z),e=mn(X,old.X),g=mn(Z,old.Z);
  if(e-a<.0005f||g-c<.0005f){flakes[id].next=head;head=id;continue;}
  keep(old,old.x,old.z,a,old.Z);keep(old,e,old.z,old.X,old.Z);keep(old,a,old.z,e,c);keep(old,a,g,e,old.Z);
  bool first=true;
  for(float u=a;u<e-.0004f;){
   const float right=mn(e,.25f*(fl(u*4+.0001f)+1));
   for(float v=c;v<g-.0004f;){
    const float back=mn(g,.25f*(fl(v*4+.0001f)+1));Flake s=old;s.x=u;s.X=right;s.z=v;s.Z=back;v=back;
    const V off=V{.5f*(u+right),0,.5f*(s.z+back)}-o;const float d=len(off-go*clamp(dot(off,go)*inv,0,1))/scale;
    const U k=U(fl(u*4))*92837111u^U(fl(s.z*4))*689287499u;const float grain=Phys::noise(k),lift=liftAt(d,scale,depth,grain,radial,old.lift);
    if(lift<old.lift-.005f||(old.lift>=0&&lift>old.lift+.005f)){
     if(skin&&(lift<-.07f||(lift<-.02f&&grain<.45f)))continue; // chipped away
     s.lift=lift;s.rgb=skin?b.rgb:broken(b,lift,grain,depth);changed=true;
    }
    if(first){s.next=head;flakes[id]=s;head=id;first=false;}else{s.next=head;head=flakes.add(s);}
   }
   u=right;
  }
 }
 sheets[n].head=head;return changed;
}
// Every strip drawn near a dent that has just been made.
static void creaseAll(V from,V path,float depth,float radial){
 if(!mapMode||flakes.n>400000)return;
 const V mid=from+path*.5f;const float r=1.4f*(radial>0?radial:scaleFor(depth))+.5f*len(path);
 static int near[512];int most=0;
 for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){
  const Page& g=pages[pageOf(mid+V{i*24.f,0,j*24.f})];bool seen=false;for(int q=0;q<most&&q<9;q++)seen|=near[q]==int(&g-pages);if(seen)continue;if(most<9)near[most++]=int(&g-pages);
 }
 const int pagesN=most;int list[256],n=0;
 for(int q=0;q<pagesN;q++){const Page& g=pages[near[q]];if(!g.n||mid.x+r<g.lo.x||mid.x-r>g.hi.x||mid.z+r<g.lo.z||mid.z-r>g.hi.z)continue;
  for(int k=0;k<g.n&&n<256;k++){
   const int row=int(renderRows[g.start+k]&0x7fffffffu);const Box& b=boxes[row];if(b.group||!(b.flags&4096u)||(b.flags&255u)>4||b.s.y>.8f||removed[row])continue;
   const float e=.5f*(b.s.x+b.s.z)+r;if(ab(b.p.x-mid.x)>e||ab(b.p.z-mid.z)>e)continue;
   const U pose=World::pose(row);if(!(pose&World::Untouched))continue;
   const Sheet s=sheetOf(row);const V l=inSheet(s,mid);const float y=b.p.y+.5f*b.s.y+clamp(l.x,-.5f*b.s.x,.5f*b.s.x)*s.rise-clamp(l.z,-.5f*b.s.z,.5f*b.s.z)*s.fall;if(ab(y-from.y)>.45f)continue;
   list[n++]=row;
  }}
 for(int k=0;k<n;k++)if(crease(list[k],from,path,depth,radial,false))crease(list[k],from,path,depth,radial,true);
}
// Out of view, or too far off for a hole in the ground to show: 1 is drawn whole.
static int sheetSeen(V p,float r){
 const V d=p-camera.eye;const float z=dot(d,camera.dir),v=z*camera.tanHalfY,far2=dot(d,d);
 if(far2>(40+r)*(40+r)&&(z<-r||ab(dot(d,camera.right))>v*camera.aspect+2.f*r||ab(dot(d,camera.up))>v+2.f*r))return -1; // near ones still cast shadows
 const float most=(140+r)*mx(1.f,.7f/camera.tanHalfY);return far2>most*most;
}
static void drawSheets(){
 for(int j=0;j<sheets.n;j++){
  const Sheet& s=sheets[j];const Box& b=boxes[s.row];const int far=sheetSeen(b.p,s.reach);if(far<0)continue;
  const float top=b.p.y+.5f*b.s.y;const U mat=b.flags&(b.rgb&0x08000000u?0xffff10ffu:0x10ffu);
  if(far){emit({b.p,b.s*.5f,b.rgb,mat,s.yaw,s.tilt});continue;}
  for(int k=s.head;k>=0;k=flakes[k].next){
   const Flake& a=flakes[k];const float x=.5f*(a.x+a.X),z0=.5f*(a.z+a.Z),thick=a.lift<0?mx(b.s.y,.62f):b.s.y;
   const float y=top+x*s.rise-z0*s.fall+a.lift-.5f*thick;
   const bool loose=a.X-a.x<.3f&&a.Z-a.z<.3f&&a.lift<-.05f&&b.s.y>.05f;const float g=loose?lump(a.x,a.z)-.5f:0,more=loose?.035f:0;
   emit({{b.p.x+x*s.cy+z0*s.sy,y,b.p.z-x*s.sy+z0*s.cy},{.5f*(a.X-a.x)+more,.5f*thick,.5f*(a.Z-a.z)+more},(a.rgb&0x00ffffffu)|(b.rgb&0x08000000u),mat,s.yaw+g*.9f,s.tilt+(loose?(lump(a.z,a.x)-.5f)*.2f:0)});
  }
 }
}
