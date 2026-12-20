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
 constexpr float root[]={-.29f,.94f,1.14f,.72f,.36f,.54f,-.55f,.864f};
 constexpr float rake[]={-.006f,.178f,.30f,.345f,.088f,.323f,.987f,.3312f};
 return {2.f/span(id),root[id],rake[id]};
}
