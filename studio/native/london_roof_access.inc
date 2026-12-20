// Inside Junctions. The west parapet of 14481 is also the outer cheek
// of a stair. Retain every existing tread and the flat roof beside it.
namespace RoofAccess {
static void build(int n){
 if(n<=2441646||length+150>=londonCapacity)return;
 const Box& deck=boxes[2441642];
 const Box& last=boxes[2441606];
 const Box& parapet=boxes[2441645];
 float y=deck.p.y+deck.s.y*.5f;
 if(deck.group!=1448102||last.group!=deck.group||parapet.group!=deck.group||
    ab(last.p.y+.5f*last.s.y-y)>.002f||ab(last.p.z+425.6f)>.01f||
    ab(parapet.p.x-last.p.x+1.48f)>.002f||ab(parapet.s.y-.71f)>.002f)return;
 int start=length;
 // The original flight rises towards +Z. Exit at right angles to the
 // east, onto the two-metre strip between the head and the slate pitch.
 F f={{last.p.x,y,deck.p.z},1,0,deck.group,0};
 U masonry=parapet.rgb,trim=0xead8b7,frame=0x384548,lead=0x45494b;
 auto box=[&](float x,float bottom,float z,float w,float h,float d,U c,U m=0){
  f.b(x,bottom,-z,w,h,d,c,m);
 };
 // Solid end cheeks and a matching upstand below the clerestory.
 for(int i=0;i<2;i++)box(-.075f,0,i?4.78f:-2.90f,2.55f,2.43f,.20f,masonry,brick);
 box(-1.48f,.71f,.89f,.26f,.51f,7.88f,masonry,brick);
 box(1.30f,0,0,.20f,1.22f,6.f,masonry,brick);
 box(1.30f,0,4.74f,.20f,2.43f,.28f,masonry,brick);
 for(int s=-1;s<=1;s+=2){
  float x=s<0?-1.48f:1.30f,w=s<0?.26f:.20f;
  float middle=s<0?.89f:0.f,run=s<0?7.88f:6.f;
  box(x,1.22f,middle,w+.085f,.086f,run,trim);
  box(x,1.306f,middle,w,.864f,.226f,masonry,brick);
  for(int j=-1;j<=1;j+=2){
   box(x,1.306f,middle+j*(run*.5f-.055f),w,.864f,.11f,masonry,brick);
   float l=middle+j*(run*.25f+.0015f),span=.5f*run-.223f;
   box(x,1.306f,l,.074f,.864f,span,0x45636c,pane);
   for(int k=-2;k<=2;k++){
    float u=l+k*(span-.062f)*.25f;
    box(x,1.306f,u,.136f,.864f,.062f,frame,metal);
   }
   box(x,1.908f,l,.142f,.045f,span,frame,metal);
   box(x,1.306f,l,.133f,.047f,span,frame,metal);
   box(x,2.123f,l,.133f,.047f,span,frame,metal);
  }
  box(x,2.17f,middle,w,.26f,run,masonry,brick);
 }
 // Recessed opening with a fully open painted door against the end
 // wall. The two rails follow the flight edges and stop at the landing.
 box(1.30f,2.20f,3.80f,.20f,.23f,1.60f,trim);
 for(int j=-1;j<=1;j+=2){
  box(1.30f,0,3.80f+.76f*j,.242f,2.20f,.08f,frame,metal);
  box(j*1.112f,.91f,2.05f,.055f,.055f,1.49f,0xad7947,wood);
  for(int k=0;k<3;k++){
   float drop=k?0:last.s.y;
   box(j*1.112f,-drop,1.57f+.485f*k,.04f,.91f+drop,.04f,frame,metal);
  }
 }
 box(1.30f,2.146f,3.8f,.242f,.054f,1.44f,frame,metal);
 box(.487f,.026f,4.529f,1.42f,2.10f,.074f,0x325654,wood);
 box(.487f,.043f,4.483f,1.34f,.21f,.019f,0x7b8180,metal);
 box(-.089f,.903f,4.487f,.112f,.318f,.01f,brass,metal);
 // Shallow lead cap, raised seams, pale cornice and a hood over the exit.
 box(-.105f,2.43f,.89f,3.14f,.115f,8.04f,trim);
 box(-.105f,2.545f,.89f,3.26f,.102f,8.16f,lead,metal);
 for(int i=-2;i<=2;i++)box(-.105f+.62f*i,2.647f,.89f,.031f,.039f,8.14f,0x565e62,metal);
 box(1.68f,2.254f,3.8f,.56f,.069f,1.884f,lead,metal);
 box(1.685f,2.195f,3.8f,.212f,.059f,.414f,0xffe3aa,lamp);
 logline("LONDON ROOF ACCESS owner=14481 rows=%d headroom=2.146 clear=1.44",length-start);
}
} // namespace RoofAccess
