// Building layers + carve policy, live in carve.inc (item 7).
// Skin/structure/interior/opening/street each get a bite-radius scale,
// hardness scale and course-keeping rule. Included from city.inc so both
// carve.inc (physics, included after city) and clutter_houses.inc (later)
// share one definition. Menu toggle: Layers06::enabled
// (Settings > Engine), default on; off restores pre-layer carve numbers.
#pragma once
namespace Layers06 {
static bool enabled=true;
enum Layer {LayerSkin,LayerStructure,LayerInterior,LayerOpening,
            LayerStreet,LayerVegetation,LayerPermanent,LayerGround};
static Layer classifyLayer(const Box&b){
 U f=b.flags,mat=f&255;
 if(f&4096)return LayerPermanent;
 if(f&16384)return LayerSkin;                 // visual-only dressing
 if(f&2048||mat==8)return LayerVegetation;
 if(f&1024)return LayerStreet;
 if(f&512||f&8192)return LayerInterior;       // room / lift contents
 if(f&256)return LayerStructure;              // post: load path
 if(mat==5)return LayerOpening;               // glazing / shopfront
 if(mat==6&&b.s.y>1.8f&&mx(b.s.x,b.s.z)<1.8f)return LayerOpening; // door
 if(!b.group&&(mat==1||mat==2||b.p.y-.5f*b.s.y<.4f))return LayerGround;
 return LayerSkin;                            // brick/stone/metal shell
}
struct CarvePolicy {float bite,hardness;bool keepCourses,immune;};
static CarvePolicy carvePolicy(Layer layer,U flags){
 // Multipliers on carve.inc affectedRadius()/hardness06(). Skin brick keeps
 // its courses (staggered joints read as masonry); structure resists;
 // interior contents and street clutter give way easily and never hold
 // a building up. Permanent/ground stay immune as today.
 switch(layer){
  case LayerStructure:return {.82f,1.9f,false,false};
  case LayerSkin:return {1.f,1.f,(flags&255)==3,false};
  case LayerOpening:return {1.25f,.45f,false,false};
  case LayerInterior:return {1.3f,.4f,false,false};
  case LayerStreet:return {1.2f,.55f,false,false};
  case LayerVegetation:return {1.45f,.2f,false,false};
  case LayerPermanent:return {0,0,false,true};
  default:return {0,0,false,true};            // ground / water
 }
}
static CarvePolicy policyForRow(const Box&b){
 if(!enabled)return {1.f,1.f,false,false};
 return carvePolicy(classifyLayer(b),b.flags);
}
}
