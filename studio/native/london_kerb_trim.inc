// Inside HighStreet::Junctions. The source detail mesh keeps the authored
// length independently of Box::s. Replace the overhanging portion and its
// collision together, keeping the original row indices for replays.
namespace Trim {
static void band(float z0,float z1,float x0,float x1,float width,float top,U colour,U mat){
 float slope=(x1-x0)/(z1-z0);
 U shear=U(int((4.f+slope)*4096.f+.5f))<<16;
 F f={{.5f*(x0+x1),0,.5f*(z0+z1)},1,0,0,street};
 f.b(0,.035f,0,width,top-.035f,z1-z0,colour,shear|mat);
}
static void apply(int n){
 if(n<=5636125||sourceCount<=5636125||length+5>=londonCapacity)return;
 int tips=0,paint=0;
 // Ferry Rise. Join the new corner at z=1722.92 to the original return
 // at 1723.99. Back the kerb with paving and underlay the exposed wedge
 // between the straight and diagonal road beds just below their grade.
 Box& a=boxes.plain[5636125];
 if(Outskirts::fronts[13]&&!a.group&&a.flags==1024&&a.rgb==0xd2cbbb&&ab(a.p.x-3053.921f)<.01f&&ab(a.p.z-1722.768f)<.01f){
  a.p.y-=.5f;
  // A second pair of pale concrete strips follows the two tangents of
  // the old bend. Both extend past the new corner. The fitted kerb
  // below and 5636127 cover the entire remaining diagonal section.
  if(sourceCount>7449685&&boxes.plain[7449684].rgb==0xbdb7aa&&boxes.plain[7449685].rgb==0xbdb7aa&&
     ab(boxes.plain[7449684].p.z-1722.164f)<.01f&&ab(boxes.plain[7449685].p.z-1723.468f)<.01f){
   boxes.plain[7449684].p.y-=.5f;boxes.plain[7449685].p.y-=.5f;
  }
  band(1722.908f,1723.993f,3053.859f,3053.377f,.29f,.321f,0xd2cbbb,0);
  band(1722.908f,1724.012f,3054.30f,3053.81f,.94f,.206f,0x454e57,2);
  band(1722.913f,1723.994f,3052.859f,3052.377f,1.86f,.293f,0xb4a48f,0);
  tips++;
 }
 // Mill Way. The remaining return runs from the end of 5617066 to the
 // shoulder at z=2909.08. Only retire the four obsolete approach strokes,
 // preserving the zebra bars, crossing deck and stop line opposite.
 Box& b=boxes.plain[5617068];
 if(Outskirts::fronts[14]&&!b.group&&b.flags==1024&&b.rgb==0xd2cbbb&&ab(b.p.x+2087.716f)<.01f&&ab(b.p.z-2909.547f)<.01f){
  b.p.y-=.5f;
  band(2908.422f,2909.09f,-2087.025f,-2087.435f,.311f,.323f,0xd2cbbb,0);
  band(2908.422f,2909.09f,-2085.98f,-2086.39f,1.86f,.293f,0xb4a48f,0);
  tips++;
  for(int r=5616983;r<=5616986;r++){
   Box& s=boxes.plain[r];
   if(s.group||s.flags!=1026||s.rgb!=0xf1efe2||ab(s.s.y-.018f)>.001f)continue;
   s.p.y-=.085f;paint++;
  }
 }
 logline("LONDON KERB TRIM returns=%d zigzag=%d",tips,paint);
}
}
