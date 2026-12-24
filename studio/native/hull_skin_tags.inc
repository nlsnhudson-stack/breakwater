// Inside Hull. Recover pressure boundaries from the authored station
// courses before splitting panels. Colours and the high material bits
// (taper and rotation) can vary along one uninterrupted course.
static bool exteriorPanel(int vessel,U j){
 U type=MarineKit::craft(vessel).type;
 const auto& q=MarineKit::panel(vessel,j);
 if(type==8&&MarineKit::custom)return (q.mat&2048u)!=0;
 const float bottom=q.p.y-.5f*q.size.y;
 if(bottom>=authoredDeck[type])return false;
 auto course=[&](float y,float height){
  return ab(bottom-y)<.001f&&ab(q.size.y-height)<.001f;
 };
 if(type<6){
  // original() already hollows the long bilge blocks and tags their
  // six faces. Only the matching deck and upper courses close them.
  // The solid stem beyond the forward cap has no passage to a hold.
  if(type==2){
   // Separate pontoon tops. The broad bridge spans open air between
   // them and cutting the middle of it cannot open either float.
   return course(.76f,.51f)&&ab(ab(q.p.z)-3.017f)<.001f&&q.size.x>26;
  }
  if(q.p.z!=0||q.size.x<6)return false;
  if(type<2)return course(.570f,.114f);
  if(type==3)return course(.59f,.35f)||course(.94f,.22f);
  if(type==4)return course(1.33f,.24f);
  return course(1.31f,.31f);
 }
 // The ocean yards lay a keel and deck across each station, flanked
 // by three strakes per side. Only end stations also close the stem
 // and transom. Waterline ink, sheer stripes, rails and portlights
 // occupy different intervals even when they share the hull paint.
 bool centre=q.p.z==0;
 bool end=ab(q.p.x)>MarineKit::length[type]-.30f;
 if(type==8){ // Yard::trawler
  if(centre)return course(-1.50f,.19f)||course(1.245f,.205f)||
                    (end&&course(-1.34f,2.71f));
  return course(-1.36f,.53f)||course(-.841f,.99f)||course(.14f,1.12f);
 }
 if(vessel==MarineKit::first+3){ // Meridian::plates
  if(centre)return course(-3.36f,.30f)||course(4.50f,.30f)||
                    (end&&course(-3.11f,8.68f));
  return course(-3.09f,1.19f)||course(-1.90f,2.08f)||course(.18f,4.32f);
 }
 // Yard::fairHull, including the liner's timber deck.
 float top=authoredDeck[type];
 if(centre)return course(-3.34f,.281f)||course(top-.29f,.29f)||
                   (end&&(course(-3.08f,3.28f)||course(.20f,top+.84f)));
 return course(-3.09f,1.35f)||course(-1.74f,1.94f)||course(.20f,top-.49f);
}
