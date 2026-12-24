// Inside Junctions. The two legacy paving slabs are set back from the
// running lane, so the general kerb drop correctly leaves them in place.
// Their inside edge still overlaps the new tactile surface. Trim it at
// the back of the pad, retaining the old lamp footing and outside edge.
namespace PadRepairs {
static void lower(int index,int side,const F& curb){
 if(side>=0)return;
 int close=index-LondonVillages::count;
 if(close!=26&&close!=27)return; // Willow Lea, Oxley Green
 int row=close==26?5559965:5593404;
 if(row>=sourceCount)return;
 Box& b=boxes.plain[row];
 if(b.group||b.flags!=1024||b.rgb!=0xbdb7a9)return;
 V v=b.p-curb.o;
 float x=v.x*curb.dx+v.z*curb.dz,z=v.x*curb.dz-v.z*curb.dx;
 float& width=curb.dx?b.s.x:b.s.z;
 float trim=x+.5f*width+.536f;
 float reach=(curb.dx?b.s.z:b.s.x)*.5f;
 if(ab(z)>reach+1.31f||trim<=0||trim>1.f||width<3.9f)return;
 b.p=b.p-V{float(curb.dx),0,float(curb.dz)}*(trim*.5f);
 width-=trim;
 // A final amber blister at Oxley is wholly outside the dropped road
 // strip but protrudes through its new approach. Keep the same level
 // correction as its neighbours on the original tactile strip.
 if(close==27){
  Box& dot=boxes.plain[5593346];float top=dot.p.y+dot.s.y*.5f;
  if(!dot.group&&dot.flags==1024&&dot.rgb==0xe7b674&&top>.3f&&top<.33f)
   dot.p.y+=.143f+.54f*(top-.222f)-top;
 }
}
}
