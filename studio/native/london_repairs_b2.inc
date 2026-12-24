// Included inside HighStreet::Junctions, before the ground survey.
namespace RepairsB2 {
static bool terrace(const Box& b){return b.group/100>=350&&b.group/100<=355;}
static float inland(float x){return -1326.2f+(x+1326.2f)*.862f;}
static void fit(Box& b){b.p.x=inland(b.p.x);b.s.x*=.862f;}
static void apply(int n){
 namespace C=ClutterHouses;
 if(n<633834)return;
 // Clear the whole 18 m carriageway under the station. Stay under the
 // continuous beam, behind the kerbs, clear of the bench and flower tub.
 Box& west=boxes.plain[633829];Box& east=boxes.plain[633833];
 if(west.p.x==-1418&&east.p.x==-1407&&west.p.z==-715&&east.p.z==-715&&
    ab(west.s.y-8.69f)<.02f&&ab(east.s.y-8.69f)<.02f){
  west.p.x=-1423.10f;east.p.x=-1403.35f;east.p.z=-714.60f;
  west.s.x=east.s.x=1.04f;
 }
 Box& soil=boxes.plain[537905];Box& drive=boxes.plain[537906];
 if(soil.p.x!=-1367||drive.p.x!=-1367||soil.p.z!=-579||
    boxes.plain[537907].p.x!=-1401||!terrace(boxes.plain[537907]))return;
 // One continuous terrace. Hold the far party line fixed so all openings,
 // boundary walls and fitted pieces move by exactly the same map.
 int moved=0;
 for(int r=537907;r<n;r++){
  Box& b=boxes.plain[r];
  if(terrace(b)||(!b.group&&(b.flags&2048)&&b.p.x>=-1409.8f&&
     b.p.x<=-1324.2f&&b.p.z>=-598&&b.p.z<=-563)){
   fit(b);moved++;
  }
 }
 // Cut the two shared slabs to just beneath the oblique pavement edge.
 for(int r=537905;r<=537906;r++){
  Box& b=boxes.plain[r];float right=b.p.x+b.s.x*.5f;
  b.p.x=(right-1398.60f)*.5f;b.s.x=right+1398.60f;
 }
 // Runtime window dressing uses the cached bounds. Appended clutter
 // has no owner group, but its original door anchor is still available.
 for(int id=350;id<=355;id++){
  auto& a=C::ownerStats[id];
  a.lo.x=inland(a.lo.x);a.hi.x=inland(a.hi.x);
 }
 for(int i=0;i<C::nParts;i++){
  int anchor=C::parts[i].anchor;
  if(anchor>=0&&anchor<sourceCount&&terrace(boxes.plain[anchor])){
   fit(boxes.plain[londonBase-C::nParts+i]);moved++;
  }
 }
 logline("LONDON B2 terrace rows=%d",moved);
}
}
