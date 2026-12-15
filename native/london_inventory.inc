// --test --boroughs. Record every London owner and every physical piece
// tagged as road to the isolated QA directory. A material row is not a named
// street. Distinguish road surfacing from narrow markings in the report.
namespace LondonInventory {
namespace L=Details::Joinery06::London;
struct Owner {
 int rows,added,windows,storeys;
 float x,z,roof;
 U wall,slate,pattern;
};
struct Area {
 int roads,surfaces,original,added,features;
};
static void inspect(){
 constexpr int width=224,side=50,offset=width/2;
 auto all=make<Owner>(170000);auto areas=make<Area>(width*width);
 auto zone=[&](V p)->Area&{
  int x=fl(p.x/side)+offset,z=fl(p.z/side)+offset;
  return areas[int(clamp(z,0,width-1))*width+int(clamp(x,0,width-1))];
 };
 int roads=0,surfaces=0,invalid=0,plots=0,existing=0,extras=0;
 for(int r=0;r<streetFirst;r++){
  const auto& b=boxes[r];U id=b.group/100;
  if(r>=londonOldEnd){
   // London extends north to -5400 in the field survey. Only solid turf
   // banks may use that fringe. Check their entire footprint, and keep
   // the separate Bell Street map south of 4900 off limits.
   bool bank=!b.group&&b.rgb==0x7a9451&&b.flags==1&&b.p.z<=-4900&&
             b.p.z-.5f*b.s.z>=-5400&&ab(b.p.x)+.5f*b.s.x<=5400;
   if(!(b.s.x>0&&b.s.y>0&&b.s.z>0&&ab(b.p.x)<7100&&(ab(b.p.z)<4900||bank)&&districtAt(b.p.z)==0&&ab(b.p.y)<900&&id<170000)){
    if(invalid++<6)logline("LONDON INVALID row=%d id=%d size=%.4f %.4f %.4f",r,id,b.s.x,b.s.y,b.s.z);
   }
   if(b.p.y>.31f)zone(b.p).features++;
  }
  if((b.flags&255)==2){
   auto& a=zone(b.p);a.roads++;roads++;
   if(b.s.x*b.s.z>=4&&b.s.y>.031f){a.surfaces++;surfaces++;}
  }
  if(!id||id>=170000)continue;
  auto& o=all[id];o.rows++;o.added+=r>=londonOldEnd;
  if(o.rows==1){o.x=b.p.x;o.z=b.p.z;}
  o.roof=mx(o.roof,b.p.y+b.s.y*.5f);
  o.windows+=(b.flags&255)==5;
  if(o.storeys<=int(b.group%100))o.storeys=1+int(b.group%100);
 }
 for(int id=1;id<170000;id++){
  Owner& o=all[id];if(!o.rows)continue;
  auto& p=L::plots[L::slot(id)];
  if(p.finish){
   o.x=p.centre.x;o.z=p.centre.z;o.wall=p.clay;o.slate=p.roof;o.pattern=p.pattern+1;
   if(id<92000){existing++;zone(p.centre).original++;}else{extras++;zone(p.centre).added++;}
   plots++;
  }
 }
 H f=openf("london-inventory.dat",true);
 bool ok=valid(f)&&put(f,all,sizeof(Owner)*170000)&&put(f,areas,sizeof(Area)*width*width);
 closef(f);dealloc(all);dealloc(areas);
 logline("LONDON INVENTORY tagged=%d surfaced=%d plots=%d existing=%d extra=%d invalid=%d",roads,surfaces,plots,existing,extras,invalid);
 BellQA::check(ok&&roads>200000&&plots>8000&&!invalid,"London inventory bounds and dimensions");
}
}
