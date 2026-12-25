#pragma once
// The low byte is the map.cjs material ID. Upper bits describe the
// particular object or its rendering, never a different material.
// Density is gameplay mass per volume relative to concrete, not kg/m3.
// Water response is independent: glazing is thin but still sinks.
namespace Materials {
enum Id : unsigned {Concrete,Earth,Asphalt,Brick,Steel,Glass,Wood,Prop,Foliage};
struct Profile {
 float density,resistance,toolRadius;
 double reach,blast;
 float postExponent,crushSpeed,fragmentSize;
 float ignition,drag; // retained velocity after supported contact
 bool buoyant;
};
constexpr Profile table[]={
 // mass  work  tool   reach blast  post  crush shard  heat drag floats
 {1.f,  1.f,  .225f, .91, .73, 1.30f,6.12f,.58f,0,    .82f,false}, // concrete
 {1.f,  1.5f, .295f, .74, .88, 1.30f,0,    0,   0,    .73f,false}, // soil
 {.80f, 1.35f,.214f,1.00, .84, 1.30f,0,    0,   0,    .79f,false}, // asphalt
 {.83f, .62f, .254f,1.05, .81, 1.78f,5.85f,.51f,0,    .81f,false}, // brick
 {1.38f,1.12f,.170f, .76, .66,  .92f,0,    0,   0,    .89f,false}, // steel
 {.36f, .12f, .365f,1.34, .98, 1.30f,3.80f,.29f,0,    .86f,false}, // glass
 {.25f, .30f, .274f,1.14, .87, 1.50f,0,    0,   1.f,  .83f,true }, // wood
 {.26f, .19f, .259f,1.21, .91, 1.30f,0,    0,   1.25f,.78f,false}, // props
 {.15f, .07f, .320f,1.28, .96, 1.30f,0,    0,    .90f,.69f,true }  // foliage
};
static_assert(sizeof(table)/sizeof(*table)==Foliage+1);
// How each breaks, whatever struck it. How far its pieces are thrown for the
// same push, how much they tumble, how long a piece is against its width, how
// much of it goes up as dust, and how far a bare edge of it crumbles back.
struct Break {float fling,tumble,grain,dust;};
constexpr Break breaks[]={
 // fling tumble grain dust
 {.82f, .70f,1.00f,1.00f}, // concrete: heavy lumps in a great deal of dust
 {.70f, .60f,1.00f,.60f},  // soil
 {.75f, .70f,1.00f,.70f},  // asphalt
 {1.00f,1.00f,1.00f,.85f}, // brick: courses and single bricks
 {.62f, .45f,2.60f,.05f},  // steel: long members, sparks and no dust
 {1.55f,1.60f,1.00f,.02f}, // glass: thrown furthest
 {1.25f,1.50f,2.10f,.22f}, // wood: long splinters that spin
 {1.30f,1.40f,1.00f,.15f}, // props
 {.60f, .80f,1.00f,.05f}   // foliage
};
constexpr const Break& ways(unsigned flags){const unsigned id=flags&255u;return breaks[id<=Foliage?id:Concrete];}
constexpr double furthest=1.34; // the longest reach in the table
constexpr const Profile& get(unsigned flags){
 unsigned id=flags&255u;
 return table[id<=Foliage?id:Concrete];
}
// Work to clear a circular impact footprint. Callers supply effective
// thickness along the contact normal and any load-bearing multiplier.
constexpr float workPerVolume=110.f;
inline float perforation(float radius,float thickness,float resistance){
 return (.62f+radius*radius)*resistance*(.38f+1.46f*thickness)*(.75f*workPerVolume);
}
// Tonnes, metres and seconds give kN s and kJ. Normal effective mass
// includes the rotational and target response supplied by the solver.
struct Strike {
 float mass,speed,momentum,energy;
 Strike(float effectiveMass,float closing):mass(effectiveMass),speed(closing),
  momentum(mass*speed),energy(.5f*momentum*speed){}
 float loss(float work)const{
  return work>=energy?speed:speed-__builtin_sqrtf((energy-work)*2.f/mass);
 }
 float radius(float nominal,float thickness,float resistance)const{
  float cost=perforation(nominal,thickness,resistance);
  if(cost<=0||energy<=0)return 0;
  float scale=__builtin_sqrtf(__builtin_sqrtf(energy/cost));
  return nominal*(scale<1.65f?scale:1.65f);
 }
};
}
