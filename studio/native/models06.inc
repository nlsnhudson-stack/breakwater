// One streamed triangle batch for both players and the local kit. Depth
// remains in world space for bodies. The near band keeps the first-person
// hands self-occluding without pushing them through cabin walls.
namespace Models06 {
struct Vertex { V p;U rgb; };
constexpr int limit=3*56000;
static Vertex stream[limit];static int count,heldCount,bodyCount[2];static bool foreground;
static U meshVAO,vbo,shader,sunShader;
static void tri(V a,V b,V c,U hex){
 if(count+3>limit){if(isTest)fail("crew mesh capacity");return;}
 U ink=(hex&0xffffffu)|(foreground?0x1000000u:0u);
 stream[count++]={a,ink};stream[count++]={b,ink};stream[count++]={c,ink};
}
#include "player06.inc"
#include "kit06.inc"
static bool prepare(){
 using namespace Render::GPU;
 if(shader&&sunShader)return true;
 sunShader=program("Crew shadows","layout(location=0) in vec3 xyz;void main(){gl_Position=casterSpace(xyz);}",sunFS);
 shader=program("Crew and kit",R"GLSL(
 layout(location=0) in vec3 xyz;
 layout(location=1) in uint paint;
 flat out vec3 dye;
 out vec3 pos;
 void main(){
  pos=xyz-eye;
  dye=linearPaint(rgb(paint));
  gl_Position=camera(xyz);
  if((paint&0x1000000u)!=0u)gl_Position.z=.66*gl_Position.w+.004;
 }
 )GLSL",R"GLSL(
 flat in vec3 dye;
 in vec3 pos;
 layout(location=0) out vec4 result;
 void main(){
  vec3 n=normalize(cross(dFdx(pos),dFdy(pos))),v=normalize(-pos);
  if(dot(n,v)<0.)n=-n;
  float up=n.y*.5+.5;
  vec3 key=normalize(.53*sun+.43*v+.49*camY-.29*camX);
  float lambert=max(0.,dot(key,n));
  float rim=pow(1.-max(0.,dot(n,v)),3.);
  vec3 fill=vec3(.105,.115,.145)+skyLight()*(.18+.24*up);
  float lit=lightAt(eye+pos,n,dot(n,sun));
  vec3 white=vec3(.28,.253,.216)+sunlight()*(.052+.091*lit);
  vec3 c=dye*(fill+white*lambert)+(.006+.025*rim)*skyLight();
  c+=vec3(.022)*pow(max(0.,dot(n,normalize(key+v))),22.);
  for(int j=0;j<4;j++){
   vec3 delta=flashes[j].xyz-eye-pos;
   c+=dye*vec3(.9,.33,.08)*min(.9,max(0.,flashes[j].w)/(2.+dot(delta,delta)))*max(.08,dot(n,normalize(delta)));
  }
  result=vec4(c,1.);
 }
 )GLSL","",shadowing);
 if(!shader||!sunShader){if(isTest)fail("crew program");return false;}
 GenVertexArrays(1,&meshVAO);GenBuffers(1,&vbo);BindVertexArray(meshVAO);BindBuffer(ARRAY,vbo);
 EnableVertexAttribArray(0);VertexAttribPointer(0,3,FLOAT32,0,sizeof(Vertex),nullptr);
 EnableVertexAttribArray(1);VertexAttribIPointer(1,1,UINT32,sizeof(Vertex),(void*)sizeof(V));
 return true;
}
static void draw(Camera cam,int viewer,bool shadow){
 if(mapMode){Figures::flush(cam.eye,shadow);HorseModel::flush(cam.eye,shadow);}
 count=heldCount=bodyCount[0]=bodyCount[1]=0;foreground=false;
 if(Menu::blocks(viewer))return;
 bool kit=false;
 for(int i=0;i<1+int(split);i++){
  bool self=i==viewer;if(Horse::riding(i)||Park::riding(i))continue;
  const User& u=mapMode?Arsenal::standing(i):i?guest:user;
  auto* a=Flight::aboard(i);
  bool seated=false;
  V up={0,1,0},f=forward(u.yaw),foot=u.eye-up*1.68f,eye=u.eye;float scale=1;
  if(a){
   Flight::Bind use(*a);Flight::InPiece in(*a,Flight::pieceOf(*a,i));auto q=a->orient();auto& s=a->walkers[i];
   if(s.inside){
    {const auto h=Flight::headOf(*a,s,0);up=h.y;f=-h.z;}foot=a->p+q.rotate(s.local);
    eye=a->p+q.rotate(Flight::localEyes(s));scale=Flight::cabin[a->model].eyes/1.68f;
   }else{
    if(self&&len(cam.eye-a->p-q.rotate(Flight::pilotEye(*a)))<1.f)continue;
    up=q.y;f=-q.z;eye=a->p+q.rotate(Flight::pilotEye(*a));
    foot=eye-up*1.68f;seated=true;
   }
  }else if(i?ShipGuest::active():Marine::active()){
   seated=i?ShipGuest::driving(-1):!Marine::fleet.seat.walk.deck;
   if(self&&seated)continue;
   foot=eye-up*Marine::OnDeck::eyeHeight(i);
  }else if(u.mode!=1||(i?passengerCar:watching))continue;
  if(!a&&!(i?ShipGuest::active():Marine::active())&&!Swim::current(i,u))eye-=up*(Gait::drop*Gait::body[i].low);
  V r=norm(cross(f,up));bool first=!shadow&&self&&len(cam.eye-eye)<.22f;
  if(!self&&(len(cam.eye-eye)>85||dot(eye-cam.eye,cam.dir)<-2.f||len(cam.eye-eye)<.23f))continue;
  if(!shadow&&self&&!first&&len(cam.eye-eye)<.65f)first=true;
  if(!a&&Swim::current(i,u)){
   int start=count;
   // In first person keep the equipped tool visible when submerged or
   // in use. Surface strokes resume when the player stops using it.
   if(first&&(Swim::bath[i].submerged||simTick-kitTick06[i]<28))kit=true;
   else AvatarMesh::swimPose(i,eye,r,f,first,shadow);
   bodyCount[i]=(count-start)/3;
   continue;
  }
  if(self&&first&&!seated)kit=true;
  // No local geometry above the first-person eyeline.
  if(first&&dot(cam.dir,up)>.58f)continue;
  int start=count;
  avatar(i,foot,r*scale,up*scale,f*scale,stride06[i],pace06[i],!seated,first,seated,a?(seated?a->viewPitch:a->walkers[i].pitch):u.pitch);
  foot-=up*(.47f*Gait::body[i].low*scale);
  if(!first&&!seated&&mapMode)ArsenalArt::other(i,i?Toy::guestSelected:Toy::selected,foot,r*scale,up*scale,f*scale);
  else if(!first&&!seated)otherKit(i,i?Toy::guestSelected:Toy::selected,foot,r*scale,up*scale,f*scale);
  bodyCount[i]=(count-start)/3;
 }
 if(kit){
  foreground=true;int start=count;
  int tool=viewer?Toy::guestSelected:Toy::selected;
  if(mapMode)ArsenalArt::held(viewer,tool,cam.eye,cam.right,cam.up,cam.dir,cam.aspect,cam.tanHalfY,stride06[viewer],pace06[viewer]);else{
  float use=clamp(1-(simTick-kitTick06[viewer])/(tool==15?5.f:16.f),0,1);
  held(viewer,tool,cam.eye,cam.right,cam.up,cam.dir,cam.aspect,cam.tanHalfY,use,stride06[viewer],pace06[viewer]);}
  heldCount=(count-start)/3;foreground=false;
 }
 if(mapMode){ArsenalArt::world(cam,shadow);ArsenalArt::flush(shadow);}
 if(!count||!prepare())return;
 using namespace Render::GPU;
 Disable(CULL);BindVertexArray(meshVAO);BindBuffer(ARRAY,vbo);
 BufferData(ARRAY,count*sizeof(Vertex),stream,STREAM);
 UseProgram(shadow?sunShader:shader);DrawArrays(TRIS,0,count);Enable(CULL);
 if(shadow)BindVertexArray(boxVao);
}
}

