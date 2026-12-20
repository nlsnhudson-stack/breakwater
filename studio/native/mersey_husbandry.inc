// The north-west and north-east holdings predate the outer hill belt.
// Ease the banks down to their surveyed yards and field margins. Called
// after the ordinary bench rejection so removed trees can retain their
// fixture slots. Distances include the half-diagonal of an 8.57 m tile.
static bool gradeBench(float u,float v,float& h){
 float x=ab(u);
 if(x<4210||v>-2129)return false;
 auto pad=[&](float a,float b,float w,float d){
  float dx=mx(0,ab(x-a)-w),dz=mx(0,ab(v-b)-d);
  return __builtin_sqrtf(dx*dx+dz*dz);
 };
 float distance;
 if(u<0){
  distance=mn(pad(4930,-2290,296,250),pad(4395,-2297,240,55));
  // Southern headland of the next holding up the old coach road.
  distance=mn(distance,pad(4637,-2849,296,250));
 }else{
  distance=mn(pad(4650,-2442,294,250),pad(4260,-2376,139,127));
 }
 h=mn(h,.156f*(distance-9.f));
 return h<.21f;
}

// Keep the survey and the emitted track on the very same knots. In particular
// the end of a drive can double back through a headland on a skewed field.
static constexpr Bend outlying[]={{-4506,-3892},{4447,-4332},{4681,-3308},{-4489,-2849},{-4771,-2290},{4494,-2442}};
struct Drive {Bend p[7];int n;};
static Drive drive(Holding h){
 float s=h.x>0?1.f:-1.f;
 if(h.x>4000)return {{{4517,38},{4549,6},{4512,-45},{4473,-116},{4488,-152},{4516,-152},{4562,-152}},7};
 if(h.x< -4000)return {{{-4760,22},{-4718,59},{-4645,105},{-4669,144},{-4701,144},{-4753,144}},6};
 V a=roadPoint({s*2100,0,h.turnoff});
 float run=h.x-a.x;
 return {{{a.x,a.z},{a.x+38*s,a.z},{a.x+.29f*run,a.z+h.bow},{a.x+.54f*run,(h.z+a.z)*.5f-h.bow*.63f},
          {a.x+.78f*run,h.z-h.bow*.18f},{h.x-46*s,h.z},{h.x,h.z}},7};
}
static Drive fellDrive(int i){
 auto f=outlying[i];
 float x=f.x,z=f.z,s=x<0?-1.f:1.f,drop=i<2?-3840:i==2?-3250:i==3?-2746:-2310;
 float join=i<2?4020:i==2?4073:i==3?3961:4074;
 return {{{join*s,drop},{s*4180,drop+34},{x-s*166,z-38},{x-s*75,z+11},{x,z}},5};
}
struct Clearance {
 Bend points[10000],nearby[1024];int total,count;
 void trace(Drive d){
  for(int i=0;i+1<d.n;i++){
   int n=1+fl(chord(knot(d.p,d.n,i,1)-knot(d.p,d.n,i,0))/2);
   for(int j=0;j<=n;j++){
    V p=knot(d.p,d.n,i,float(j)/n);
    if(total==10000)fail("Farm drive survey");
    points[total++]={p.x,p.z};
   }
  }
 }
 void survey(){
  total=0;
  for(auto& h:farms)trace(drive(h));
  for(int i=0;i<int(sizeof(outlying)/sizeof(*outlying));i++)trace(fellDrive(i));
 }
 void select(Acre a){
  count=0;
  for(int j=0;j<total;j++){
   Bend b=points[j];
   if(ab(b.x-a.x)>a.rx+ab(a.skew)*1.2f+19||ab(b.z-a.z)>a.rz*1.16f+19)continue;
   if(count==1024)fail("Farm headland survey");
   nearby[count++]=b;
  }
 }
 bool clear(V p,float r)const{
  for(int j=0;j<count;j++){
   float x=p.x-nearby[j].x,z=p.z-nearby[j].z;
   if(x*x+z*z<r*r)return false;
  }
  return true;
 }
 // Project the verge circles onto each plough line. Merge touching cuts
 // before issuing rows so that wide unbroken strips still cost one box.
 template<class Emit>void strips(V a,V b,Emit emit)const{
  struct Gap {float l,r;};
  Gap gaps[32];int n=0;
  V d=norm(b-a);float span=len(b-a);
  for(int j=0;j<count;j++){
   V p={nearby[j].x-a.x,0,nearby[j].z-a.z};
   float x=p.x*d.z-p.z*d.x;
   if(ab(x)>=5.8f)continue;
   float t=dot(p,d),r=__builtin_sqrtf(5.8f*5.8f-x*x);
   if(t+r<=0||t-r>=span)continue;
   Gap g={t-r,t+r};
   int k=0;
   while(k<n&&g.l>gaps[k].r)k++;
   while(k<n&&g.r>=gaps[k].l){
    g.l=mn(g.l,gaps[k].l);g.r=mx(g.r,gaps[k].r);
    --n;for(int m=k;m<n;m++)gaps[m]=gaps[m+1];
   }
   if(n==32)fail("Farm drive crossings");
   for(int m=n;m>k;m--)gaps[m]=gaps[m-1];
   gaps[k]=g;++n;
  }
  float start=0;
  for(int k=0;k<=n;k++){
   float end=k<n?gaps[k].l:span;
   if(end>start+.1f)emit(start==0?a:a+d*start,k==n?b:a+d*end);
   if(k<n)start=gaps[k].r;
  }
 }
};
static Clearance clearance;

// Random rubble with a broad foot, inward batter, through stones and
// upright coping. All courses bear on the previous lift. 'a' and 'b'
// are at the terrain surface, even when the next section steps uphill.
static void drystone(F owner,V a,V b,U seed){
 V v=b-a;
 float run=len(v);
 if(run<.12f)return;
 U rock=seed%3?0x918978:0x87847b;
 for(int lift=0;lift<4;lift++){
  float h=lift==0?.338f:lift==1?.289f:.245f;
  float y=lift==0?-.092f:lift==1?.244f:lift==2?.531f:.774f;
  int n=1+fl(run/(lift==3?.39f:lift==0?1.17f:.86f));
  float t=0;
  for(int k=1;k<=n;k++){
   U g=hash(seed+lift*1567+k*113);
   float end=k==n?1.f:(k+.004f*(int(g%101)-50))/n;
   float w=lift==3?.477f:.707f-.106f*lift;
   if(lift==2&&g%6==2)w=.685f;
   float high=lift==3?h+.009f*((g>>8)%14):h;
   V base=a+V{0,y,0};
   chord(owner,base+v*t,base+v*end,w+.006f*((g>>5)%9),high,
         tint(lift==3?0xa49d89:rock,int((g>>16)%39)-19),brick);
   t=end;
  }
 }
}
// A hung galvanised gate folded into the field next to a pair of stone
// stoops. Keep a full tractor opening between them, parallel to the hedge.
static void fieldGate(F f,V a,V b,int inward,U seed,bool fell=false){
 V along=norm(b-a),into=V{along.z,0,-along.x}*float(inward);
 V hinge=a+along*.17f,tip=hinge+into*(len(b-a)-.53f)+along*.18f;
 auto stake=[&](V p,float w,float h,U colour,U mat){
  F post=f;post.o=merseyOrigin+p;
  post.b(0,0,0,w,h,w,colour,mat);
 };
 for(int i=0;i<2;i++){
  V end=i?b:a;
  stake(end,.357f,1.57f,0x898272,brick);
  stake(end+V{0,1.567f,0},.392f,.109f,stone,brick);
  for(int j=0;j<2;j++)stake(end+along*(i?-.152f:.152f)+V{0,.32f+.88f*j,0},.159f,.121f,iron,metal);
 }
 U colour=seed%3?0x94a09b:0x435f4e;
 for(int j=0;j<3;j++)stake(hinge+(tip-hinge)*(.5f*j)+V{0,.199f,0},.089f,1.127f,colour,metal);
 for(int j=0;j<5;j++){
  V y={0,.202f+.26f*j,0};
  chord(f,hinge+y,tip+y,.079f,.082f,colour,metal);
 }
 for(int j=-1;j<=1;j+=2){
  V track=(a+b)*.5f+along*(.87f*j)+V{0,-.015f,0};
  chord(site(a.x,a.z),track-into*3,track+into*(fell?3.76f:6.f),.39f,.154f,0x937854,1);
 }
}

// Moorland intakes above the two remote cross-valley lanes. Work in
// actual bench indices rather than interpolating the analytic hillside.
// Only the remote belts at |x|>4300, 320<|z|<1650 are used here.
constexpr float pitch=60.f/7;
static float centre(int cell){
 int tile=fl(cell/7.f);
 return 30.f+60*tile+(cell-7*tile-3)*pitch;
}
static float turf(int i,int j){
 float u=centre(i),v=centre(j);
 float edge=mn(mn(ab(u)-4210,ab(v)-270),1710-ab(v));
 edge=mn(edge,Villages::cutting(u,v));
 float h=mn(.216f*edge,53+29*sinf(u*.0037f)+17*cosf(v*.0048f)+7*sinf((u+v)*.014f));
 return h<.21f?-.05f:h-.053f;
}
// Split at every change of bench, rather than bridging a dip with the
// ends of a long straight wall. Half tiles at the turns meet on centre.
static void rake(int ax,int az,int bx,int bz,U seed,int entry=-1){
 int dx=(bx>ax)-(bx<ax),dz=(bz>az)-(bz<az);
 int n=int(ab(float(bx-ax))+ab(float(bz-az)));
 V along={float(dx),0,float(dz)},normal={-along.z,0,along.x};
 V a={centre(ax),0,centre(az)};
 for(int k=0;k<=n;k++){
  int x=ax+k*dx,z=az+k*dz;
  float y=turf(x,z);a.y=y;
  V b={centre(x),y,centre(z)};
  if(k!=n)b+=along*(pitch*.5f)+normal*(.73f*sinf(k*.69f+float(seed%41)));
  F ground=site(a.x,a.z);
  // Carry the wall around the mature trees generated on the same bench.
  bool treeHere=hash(119*int(centre(x))+743*int(centre(z)))%211==2;
  if(k==entry){
   // Keep the leaf and both stoops on a single terrace, well away from
   // its lip. This side of the enclosure runs from high Z to low Z.
   V mid={centre(x),y,centre(z)};
   V left=mid+along*2.245f,right=mid-along*2.245f;
   drystone(ground,a,right,seed+23);
   fieldGate(ground,left,right,1,seed,true);
   drystone(ground,left,b,seed+53);
  }else if(treeHere){
   V mid={centre(x),y,centre(z)};
   V turn=mid+V{1.55f,0,1.55f};
   if(k)drystone(ground,a,turn,hash(seed+17*k));
   if(k!=n)drystone(ground,turn,b,hash(seed+17*k+7));
  }else drystone(ground,a,b,hash(seed+17*k));
  a=b;
 }
}
static void intakes(){
 // Each contour has its own width and dog-leg. Opposite sides of the
 // lane are deliberately staggered, with a broad clear strip for stock.
 constexpr int spans[][4]={
  {512,38,29,45},{556,48,39,33},{523,141,34,36},{573,138,31,46},
  {-538,42,31,43},{-591,51,38,34},{-542,140,28,44},{-593,143,35,33},
  {-551,-83,37,35},{-601,-89,32,45},{-558,-179,41,34},{-607,-184,29,41},
  {510,-87,42,36},{570,-81,31,41},{523,-182,38,43},{574,-177,30,39}
 };
 for(auto& s:spans){
  int x=s[0],z=s[1],w=s[2],d=s[3],k=z+d/2;
  U seed=hash(x*43+z*853);
  int offset=3+int(seed%6);
  rake(x,z,x+w,z,seed);
  rake(x+w,z,x+w,k,seed+1);
  rake(x+w,k,x+w-offset,k,seed+2);
  rake(x+w-offset,k,x+w-offset,z+d,seed+3);
  rake(x+w-offset,z+d,x,z+d,seed+4);
  // Seek a naturally low crossing to the grazing, clear of tree trunks.
  int entry=3;float best=10000;
  for(int j=3;j<d-2;j++){
   if(ab(float(z+d-j-k))<3)continue;
   int t=z+d-j;
   float y=turf(x,t);
   if(hash(119*int(centre(x))+743*int(centre(t)))%211==2)continue;
   float score=y+.3f*j+25*(ab(turf(x-1,t)-y)+ab(turf(x+1,t)-y));
   if(score<best){entry=j;best=score;}
  }
  rake(x,z+d,x,z,seed+5,entry);
  // A short return and a stock gap connect the two grazing compartments.
  rake(x,k,x+w-offset-1,k,seed+6);
 }
}

// A single-track lane needs an occasional place for two vehicles to pass.
// The outside strip flares on the same spline used by the gravel and wheel
// ruts. At the opposite verge a low hedge or wall returns into open land.
static void passingPlace(Drive d,int segment,U seed){
 V a=knot(d.p,d.n,segment,0),b=knot(d.p,d.n,segment,1);
 int n=1+fl(chord(b-a)/2.45f);
 float side=seed%2?1.f:-1.f;
 auto edge=[&](int i,V p){
  V tangent=knot(d.p,d.n,segment,mn(1,(i+.5f)/n))-knot(d.p,d.n,segment,mx(0,(i-.5f)/n));
  return p+norm(V{-tangent.z,0,tangent.x})*(side*3.83f);
 };
 V start=edge(0,a);
 for(int j=1;j<=n;j++){
  V p=knot(d.p,d.n,segment,float(j)/n);
  V finish=edge(j,p);
  float distance=chord((a+p)*.5f-knot(d.p,d.n,segment,.5f));
  float flare=soft((18-distance)/10);
  if(flare>.01f){
   V outward=norm((a+p)-(start+finish));
   V shoulder=outward*(1.79f+1.16f*flare);
   ribbon(a+shoulder,p+shoulder,1.12f+2.32f*flare,.14f,0,0x9b8869,1,-.008f);
  }
  U g=hash(seed*95+j);
  if(j>1&&j<n&&distance<42){
   V ground={0,-.05f,0};
   if(seed%3==0)drystone(site(a.x,a.z),start+ground,finish+ground,g);
   else{
    chord(site(a.x,a.z),start+ground,finish+ground,1.09f,.314f,0x6f6847,1);
    V rise={0,.234f,0};
    chord(site(a.x,a.z),start+rise,finish+rise,1.16f,.69f+.027f*(g%18),tint(0x4e6635,int(g%31)-15),leaf);
   }
  }
  if(g%11!=0)ribbon(a,p,.37f+.025f*(g%8),.097f,0,tint(0x878448,int(g%13)-6),1,.008f);
  a=p;start=finish;
 }
}
