// Stored with each airframe, including the traffic fleet, replay and save.
// bend.x = chord slope, .y = vertical and .z = aft displacement at the tip.
struct WingFlex {
 V bend,rate,set,scar,prior;
 float depth,work,travel;
 int tick,patches;
 U material;
};
static V wingGuide(int id){
 // Approximate mid-chord axes in the source meshes. The shader and
 // collision samples use exactly the same polynomial in model coordinates.
 return {2.f/span(id),wingRoot[id],wingRake[id]};
}
