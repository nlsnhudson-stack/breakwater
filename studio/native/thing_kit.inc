// The shapes of everything that is not bolted down in a cabin, and where the
// lockers are that some of it comes out of. Drawn like the aircraft themselves,
// up to twenty of a kind at a time. What they do is in cabin_things.inc.
enum Thing_:B {Magazine,PaperSheet,PaperCup,Bottle,Tablet,Blanket,Pillow,RedCase,BlueCase,GreyCase,GreenPack,YellowPack,HandBag,Trolley,AirMask,MaskBag,OpenLocker,thingKinds};
struct Locker {V p;float half;};
static Locker lockers[count][240];static int lockerN[count];
static V thingHalf[thingKinds];
struct ThingShown {V x,y,z,p;B kind;};
static ThingShown thingsShown[600];static int nThingsShown;
static U thingVao,thingFrom[thingKinds+1];
static bool readLockers(H f,int id){U n;if(!get(f,&n,4)||n>240||(n&&!get(f,lockers[id],n*sizeof(Locker))))return false;lockerN[id]=int(n);return true;}
static bool readThings(H f){
 using namespace Render::GPU;U h[4];if(!get(f,h,16)||h[0]!=0x474e4854u||h[1]!=thingKinds||h[2]>60000||h[3]>300000||!get(f,thingFrom,sizeof thingFrom)||!get(f,thingHalf,sizeof thingHalf))return false;
 const U bytes=h[2]*32+h[3]*4;B* data=make<B>(bytes);if(!get(f,data,bytes)){dealloc(data);return false;}U a,b;
 GenVertexArrays(1,&thingVao);BindVertexArray(thingVao);GenBuffers(1,&a);BindBuffer(ARRAY,a);BufferData(ARRAY,h[2]*32,data,0x88e4);attribute(0,3,32,0);attribute(1,3,32,12);attribute(2,2,32,24,true);for(int i=0;i<3;i++)VertexAttribDivisor(i,0);
 GenBuffers(1,&b);BindBuffer(ELEMENTS,b);BufferData(ELEMENTS,h[3]*4,data+h[2]*32,0x88e4);BindVertexArray(0);dealloc(data);return true;
}
static void showThing(int kind,const Attitude& q,V p){if(nThingsShown<int(sizeof thingsShown/sizeof *thingsShown))thingsShown[nThingsShown++]={q.x,q.y,q.z,p,B(kind)};}
static void drawThings(){
 if(!nThingsShown||!thingVao)return;using namespace Render::GPU;UseProgram(shade);BindVertexArray(thingVao);Disable(CULL);BindBuffer(UBO,palette);static Transform pose[43];memset(pose,0,sizeof pose);
 for(int kind=0;kind<thingKinds;kind++){int n=0;auto flush=[&]{if(!n)return;BufferData(UBO,sizeof pose,pose,STREAM);BindBufferBase(UBO,2,palette);DrawElementsInstanced(TRIS,thingFrom[kind+1]-thingFrom[kind],UINT32,(const void*)(size_t(thingFrom[kind])*4),n);n=0;};
  for(int i=0;i<nThingsShown;i++){const auto& t=thingsShown[i];if(t.kind!=kind)continue;pose[n++]={t.x,0,t.y,0,t.z,0,t.p,1};if(n==20)flush();}flush();}
}
