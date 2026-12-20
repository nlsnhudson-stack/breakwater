// Inside LondonRoadQA. Find emitted pairs independently of layout tables.
// The first landing has n zebra rows behind it, then seventeen tactile
// ridges between it and the second landing. All dimensions are in metres.
namespace Minor {
static void run(){
 int pairs=0,good=0,obstructed=0,broken=0,unsupported=0;
 for(int i=J::priorRows;i+18<nbox;i++){
  const Box& a=boxes[i];
  if(a.group||a.rgb!=0xd8b780||ab(a.s.y-.152f)>.0001f)continue;
  const Box& b=boxes[i+18];
  if(b.group||b.rgb!=a.rgb||b.s.y!=a.s.y)continue;
  V t=b.p-a.p;
  int n=int(len(t)-1.48f+.5f);
  if(n<4||n>18||i<n||ab(len(t)-n-1.48f)>.02f)continue;
  HighStreet::F f={(a.p+b.p)*.5f,t.x>1?1:t.x< -1?-1:0,t.z>1?1:t.z< -1?-1:0,0,0};
  f.o.y=0;
  int id=pairs++,walls=0,buried=0,gaps=0,wallRow=-1,badRow=-1,missing=0,road=0;
  good+=Walk::inspect(id,0,a.p,f);
  good+=Walk::inspect(id,1,b.p,f);
  for(int j=0;j<n;j++){
   const Box& stripe=boxes[i-n+j];
   if(stripe.rgb!=HighStreet::chalk||stripe.flags!=HighStreet::lit)missing++;
   for(int x=-2;x<=2;x++)for(int z=-12;z<=12;z++){
    Sample s=probe(f.at(j-(n-1)*.5f+.1f*x,0,z*.1f));
    if(s.paint<.224f||s.visual>s.paint+.002f){buried++;badRow=s.row;}
   }
  }
  for(int x=-5*n-7;x<=5*n+7;x++)for(int z=-12;z<=12;z++){
   Sample s=probe(f.at(x*.1f,0,z*.1f));
   if(s.wall>=0){walls++;wallRow=s.wall;}
   if(s.body<.08f||s.visual<.08f)gaps++;
   if(ab(x*.1f)<n*.5f-.4f&&s.asphalt<.10f)road++;
  }
  logline("MINOR CROSS id=%d centre=%.2f/%.2f axis=%d/%d n=%d wall=%d row=%d buried=%d row=%d missing=%d gaps=%d noRoad=%d",id,f.o.x,f.o.z,f.dx,f.dz,n,walls,wallRow,buried,badRow,missing,gaps,road);
  obstructed+=walls>0;broken+=buried+missing>0;unsupported+=gaps+road>0;
  i+=18;
 }
 logline("MINOR SUMMARY issued=%d pairs=%d linked=%d stranded=%d blocked=%d paint=%d base=%d",J::minor,pairs,good,2*pairs-good,obstructed,broken,unsupported);
 BellQA::check(pairs==J::minor&&pairs>=29,"London minor crossing coverage");
 BellQA::check(good==2*pairs&&!obstructed&&!broken&&!unsupported,
               "London minor crossings need both footways, clear stripes and road support");
}
}
