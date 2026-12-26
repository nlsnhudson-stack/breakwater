// Cars06: semantic car parts, progressive crumple zones and the
// fuel-leak / engine-fire / explosion state machine.
//
// The coach shell is partitioned into 24 detachable zones (see
// coach_blocks06.inc): five longitudinal bays x two sides x lower/upper,
// plus four wheels (zones 20..23). That partition already lines up with
// real car parts, so this file names it instead of re-meshing anything:
//
//   bay 4 lower  bonnet / front clip      bay 4 upper  windscreen
//   bay 3 lower  front door + wing        bay 3 upper  front side glass
//   bay 2 lower  doors                    bay 2 upper  side glass / roof rail
//   bay 1 lower  rear door + quarter      bay 1 upper  rear side glass
//   bay 0 lower  boot / rear clip         bay 0 upper  rear window
//   zones 20..23 wheels (FL, FR, RL, RR)
//
// Every zone is clipped out of the instanced coach mesh by the shader and
// released as a physical rigid body built from the baked shell blocks, so
// doors, bonnet, boot, windows and wheels all come off as real debris and
// the cabin/engine core underneath is revealed. This header is deliberately
// self-contained (no engine types) so it can be unit-tested standalone.
//
// Menu toggle: Cars06::enabled (Settings > Engine, declared in
// systems06.inc), default on. Off keeps the pre-rework behaviour: plain
// wear-based panel shedding, no semantic thresholds, no fire/fuel/
// explosion and no arcade drift assists.
#pragma once
namespace Cars06 {
// A road actor owns one editable shell throughout its life. Kinds 12..19
// stay reserved for the old city's waterways. The first 28 slots are the car
// picker, then independent vehicles on the city routes.
enum MerseyModel {
 Hatch, Saloon, Estate, SUV, Pickup, Van, Minibus, Taxi, DoubleDeck, SingleDeck,
 CoachBus, Police, Ambulance, FireEngine, Sports, Supercar, Classic, Convertible,
 FourByFour, Lorry, Tractor, Caravan, Motorhome, IceCream, Delivery, Motorbike,
 Scooter, Bicycle, merseyModels
};
constexpr int merseyFirst=20, routeCars=12, routeCount=16;
constexpr int merseySlots=merseyModels+routeCount*routeCars;
constexpr int originalSlots=merseyModels+8*routeCars;
static_assert(merseySlots<=220&&merseyFirst+merseySlots<=256);
constexpr bool mersey(unsigned kind){return kind>=merseyFirst&&kind<merseyFirst+merseySlots;}
constexpr bool ship(unsigned kind){return kind>=12&&kind<merseyFirst;}
constexpr int stock(unsigned kind){
 if(!mersey(kind))return -1;
 int slot=int(kind)-merseyFirst;
 if(slot<merseyModels)return slot;
 constexpr int traffic[]={
   DoubleDeck,Saloon,Hatch,Taxi,Estate,Van,SingleDeck,SUV,Minibus,Delivery,Sports,Pickup,
   Police,Hatch,Taxi,Saloon,FourByFour,Van,Estate,Classic,Hatch,Motorbike,Ambulance,Saloon,
   CoachBus,Van,Hatch,SUV,Lorry,Taxi,SingleDeck,Hatch,FireEngine,Motorhome,Saloon,Scooter,
   IceCream,Saloon,Bicycle,Van,Estate,Delivery,Hatch,Taxi,Supercar,Pickup,SUV,Convertible};
 if(slot<originalSlots)return traffic[(slot-merseyModels)%(sizeof(traffic)/sizeof(traffic[0]))];
 constexpr int outer[]={
  // Shopping street, eastern suburbs, west docks, airport drop-off.
  SingleDeck,Delivery,Hatch,Saloon,Van,Minibus,DoubleDeck,Estate,Taxi,Bicycle,Classic,Motorbike,
  DoubleDeck,IceCream,Convertible,Classic,Taxi,Scooter,SingleDeck,Sports,Saloon,Motorhome,Hatch,Van,
  SingleDeck,Lorry,Van,Pickup,FourByFour,Estate,Delivery,Ambulance,Hatch,FireEngine,Lorry,Police,
  CoachBus,Taxi,Van,Minibus,Saloon,Taxi,SingleDeck,FourByFour,Hatch,Delivery,Estate,Taxi,
  // The smaller villages see farm traffic and touring caravans. Keep
  // slow vehicles away from the express lanes of the dual carriageways.
  Tractor,Pickup,FourByFour,Saloon,Estate,Motorhome,Caravan,Van,Classic,Pickup,Van,Hatch,
  Motorhome,Tractor,Van,FourByFour,Hatch,Classic,Pickup,Caravan,Estate,Saloon,FourByFour,SUV,
  Saloon,Van,SUV,Police,Sports,Supercar,Hatch,Delivery,Saloon,FourByFour,Estate,Ambulance,
  Estate,SUV,Saloon,Van,Pickup,Hatch,Supercar,Police,Saloon,Van,Sports,Convertible};
 static_assert(sizeof(outer)/sizeof(*outer)==merseySlots-originalSlots);
 return outer[slot-originalSlots];
}
// A Studio map can change the 28 vehicles and add up to 40 of its own. Each
// made vehicle behaves like the built-in one it grew from. See map_vehicles.inc.
constexpr int maxMade=42;
// The last four of those are the carriages of trains. Nobody drives them.
constexpr int railModel=merseyModels+maxMade-6,offered=railModel;
static bool drawn,known[merseyModels+maxMade];
static unsigned char slotModel[merseySlots],modelBase[merseyModels+maxMade];
static float steer[merseyModels+maxMade],rearWheel[merseyModels+maxMade],seatLift[merseyModels+maxMade];
// Springs, bounce, lean and slide of a Studio vehicle, times its usual ones.
static float ride[merseyModels+maxMade][4];
inline int model(unsigned kind){return !mersey(kind)?-1:drawn?slotModel[kind-merseyFirst]:stock(kind);}
inline int design(unsigned kind){return !mersey(kind)?-1:drawn?modelBase[slotModel[kind-merseyFirst]]:stock(kind);}
inline bool bus(unsigned k){return k==1||(design(k)>=DoubleDeck&&design(k)<=CoachBus);}
inline bool bike(unsigned k){return design(k)>=Motorbike;}
inline unsigned wheelMask(unsigned kind,unsigned missing){
 return bike(kind)?missing|((missing&0x500000u)<<1):missing;
}


inline float clampf(float v,float lo,float hi){return v<lo?lo:v>hi?hi:v;}
inline float maxf(float a,float b){return a>b?a:b;}
inline float minf(float a,float b){return a<b?a:b;}
inline float absf(float v){return v<0?-v:v;}
inline int floori(float v){int i=int(v);return v<float(i)?i-1:i;}

enum Part { PartWheel=0, PartGlass, PartDoor, PartBonnet, PartBoot,
            PartQuarter, PartRoof, PartBody };

inline int bayOfZone(int zone){return (zone%10)/2;}
inline bool upperZone(int zone){return zone>=10&&zone<20;}
inline bool wheelZone(int zone){return zone>=20&&zone<24;}

inline Part partForZone(int zone){
 if(wheelZone(zone))return PartWheel;
 if(zone<0||zone>=20)return PartBody;
 int bay=bayOfZone(zone);
 if(upperZone(zone))return PartGlass;      // windscreens + side glass + rails
 if(bay==4)return PartBonnet;
 if(bay==0)return PartBoot;
 if(bay==1)return PartQuarter;             // rear door / rear quarter
 return PartDoor;                          // bays 2 and 3
}
// Street models own their complete panel geometry. In particular the
// windscreen, seats, floor and pillars are independent of the four doors.
inline Part component(int zone,bool street){
 if(!street||zone>=10)return partForZone(zone);
 switch(zone){
  case 0:return PartBoot;
  case 2:case 3:case 4:case 5:return PartDoor;
  case 7:return PartRoof;
  case 8:return PartBonnet;
  default:return PartBody;
 }
}
inline const char* partName(Part p){
 switch(p){
  case PartWheel:return "wheel"; case PartGlass:return "window";
  case PartDoor:return "door";   case PartBonnet:return "bonnet";
  case PartBoot:return "boot";   case PartQuarter:return "rear quarter";
  case PartRoof:return "roof";   default:return "bodywork";
 }
}
// Relative resistance of each part to coming off. Glass shatters first,
// wheels and structure last. Multiplies the zone-selection score in tear06
// (lower = shed sooner) and the primary-part detach threshold below.
inline float panelMaterial(Part p){
 // Keep wheel assembly and attachment design separate from panel stock.
 if(p==PartWheel)return 1.f;
 return p==PartGlass?Materials::get(Materials::Glass).resistance/.12f:
                     Materials::get(Materials::Steel).resistance/1.12f;
}
inline float jointStrength(Part p){
 switch(p){
  case PartGlass:return .34f;  case PartBonnet:return .68f;
  case PartBoot:return .74f;   case PartDoor:return .82f;
  case PartQuarter:return .92f;case PartWheel:return 1.85f;
  case PartRoof:return 1.6f;   default:return 1.f;
 }
}
// Damage (tear06 units) at which the struck part itself comes off, before
// accumulated wear is considered. A 25 m/s crash is ~27 units, a hard tool
// strike ~16-27, a car-to-car hit up to ~78.
inline float fastenerLoad(Part p){
 switch(p){
  case PartGlass:return 8.5f;  case PartBonnet:return 15.f;
  case PartBoot:return 16.f;   case PartDoor:return 17.f;
  case PartQuarter:return 19.f;case PartWheel:return 31.f;
  case PartRoof:return 34.f;   default:return 20.f;
 }
}
inline float partToughness(Part p){return jointStrength(p)*panelMaterial(p);}
inline float detachDamage(Part p){return fastenerLoad(p)*panelMaterial(p);}
// Zone containing a car-local hit point. Local axes match Actors::Damage:
// x forward, y up from the ground, z right. baySize/belt come from
// Coach::bay06/belt06 so bus and van shells stay consistent.
inline int zoneForHit(float along,float up,float side,float baySize,float belt){
 int bay=floori(along/maxf(.1f,baySize)+2.5f);
 bay=bay<0?0:bay>4?4:bay;
 return bay*2+(side>=0?1:0)+(up>=belt?10:0);
}

// Progressive crumple: front, rear, left, right, each 0..1. Packed into one
// float (6 bits each, exact in fp32) for the coach instance stream.
inline float packCrumple(const float c[4]){
 int packed=0;
 for(int i=0;i<4;i++)packed|=int(clampf(c[i],0,1)*63.f+.5f)<<(6*i);
 return float(packed);
}
inline void unpackCrumple(float packed,float c[4]){
 int v=int(packed+.5f);
 for(int i=0;i<4;i++)c[i]=float((v>>(6*i))&63)/63.f;
}

struct HitResult {
 float wearAdd;        // added to Damage::wear
 float crumpleAdd[4];  // added to Damage::crumple (front,rear,left,right)
 float fuelAdd;        // added to Damage::fuel (leak severity 0..1)
 bool ignite;          // engine/fuel fire starts
 bool leakStarted;     // fuel leak crossed from none to some
};
// Assess one hit. damage is in tear06 units, toughness is the model's
// Actors::toughness06 value, wear/crumpleFront/fuel are the state before
// the hit. Pure: callers apply the result to their Damage record.
inline HitResult assessHit(float along,float up,float side,float damage,
                           float toughness,float wear,float crumpleFront,
                           float crumpleRear,float fuel){
 HitResult r{};r.wearAdd=damage/maxf(1.f,toughness);
 float sev=minf(.5f,r.wearAdd*1.55f);   // crumple grows faster than wear
 if(along>.85f)r.crumpleAdd[0]=sev*clampf((along-.85f)/1.35f,0,1);
 if(along<-.85f)r.crumpleAdd[1]=sev*clampf((-along-.85f)/1.35f,0,1);
 if(side<-.5f)r.crumpleAdd[2]=sev*clampf((-side-.5f)/.5f,0,1);
 if(side>.5f)r.crumpleAdd[3]=sev*clampf((side-.5f)/.5f,0,1);
 // Fuel lives at the back (tank) and along the rear quarters. A hard rear
 // hit or a generally wrecked car starts leaking; severity then feeds the
 // fire timer and the explosion decision.
 if(along<-1.15f&&damage>13.f)r.fuelAdd+=(damage-13.f)/95.f;
 if(along<-.4f&&absf(side)>.62f&&damage>19.f)r.fuelAdd+=(damage-19.f)/150.f;
 if(wear>.78f&&damage>11.f)r.fuelAdd+=.09f;
 r.fuelAdd=minf(r.fuelAdd,.62f);
 r.leakStarted=fuel<=.01f&&r.fuelAdd>.02f;
 float newWear=wear+r.wearAdd;
 float newFront=crumpleFront+r.crumpleAdd[0];
 float newRear=crumpleRear+r.crumpleAdd[1];
 // Engine fire: a hard frontal hit that has already folded the nose, or a
 // spark into a serious fuel leak, or a near-total wreck hit again.
 r.ignite=(along>1.05f&&damage>19.f&&(newFront>.34f||newWear>.55f))||
          (fuel+r.fuelAdd>.52f&&damage>15.f)||
          (newWear>.92f&&damage>17.f&&along>.2f);
 (void)up;(void)newRear;
 return r;
}

enum FireEvent { FireNone=0, FireExploded=1, FireBurnedOut=2 };
// Advance fuel/fire by dt seconds. fire is intensity 0..1 (0 = not burning,
// set to ~.12 on ignition). A burning car loses power as intensity passes
// .62 (caller sets disabled), then either explodes (fuel present) or burns
// out to a wreck. exploded is the terminal flag for both endings so a wreck
// never re-ignites or explodes twice. Returns the terminal event, if any.
inline int stepFire(float& fuel,float& fire,float& wear,bool& disabled,
                    bool& exploded,float dt){
 if(dt<=0)return FireNone;
 if(dt>.25f)dt=.25f;
 if(exploded){fire=maxf(0,fire-dt*.045f);return FireNone;}
 if(fire<=0){
  if(fuel>0)fuel=maxf(0,fuel-dt*.0035f);  // tank slowly drains away
  return FireNone;
 }
 fire+=dt*(.048f+.125f*fuel+.03f*wear);
 wear=minf(1,wear+dt*.014f*fire);
 if(fire>.62f)disabled=true;
 if(fire>=1.f){
  exploded=true;disabled=true;wear=1;
  if(fuel>.15f){fuel=0;fire=.85f;return FireExploded;}
  fire=.42f;return FireBurnedOut;
 }
 return FireNone;
}
// Ignition entry point shared by traffic and the player car.
inline void ignite(float& fire){if(fire<.12f)fire=.12f;}
} // namespace Cars06
