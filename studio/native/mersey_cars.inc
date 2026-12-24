// Included inside Coach::Street after Bell's eight Plans. Type and position
// belong to the actor, while identical production models share their design.
namespace MerseyCars {
using namespace Cars06;
struct Tune {
 const char* name;
 Plan shape; // kind here selects a Bell coachbuilder, never the actor ID
 float mass, strength, toughness, power, grip, limit;
 int handling;
};
constexpr Tune range[]={
 // Paint, envelope, axles, seat and glass in metres, followed by handling.
 {"Hatchback",{11,0xffb331,1.91f,.899f,1.46f,.91f,1.19f,1.22f,.80f,.307f,.17f,1.02f,.46f,-1.27f,-1.63f},.74f,.91f,135,21,1.61f,57,5},
 {"Saloon",{0,0x92304c,2.34f,.936f,1.47f,.95f,1.39f,1.46f,.84f,.327f,.13f,1.07f,.46f,-.84f,-1.62f},1.04f,1,190,23,1.52f,65,4},
 {"Estate",{10,0x1b775e,2.46f,.956f,1.60f,.994f,1.47f,1.52f,.86f,.342f,.19f,1.15f,.54f,-1.94f,-2.21f},1.21f,1.06f,215,21,1.49f,62,2},
 {"SUV",{10,0x38649b,2.40f,1.019f,1.84f,1.12f,1.48f,1.47f,.92f,.397f,.3f,1.22f,.76f,-1.66f,-2.09f},1.58f,1.22f,300,22,1.42f,57,3},
 {"Pickup",{8,0xc35125,2.69f,1.066f,1.96f,1.18f,1.56f,1.60f,.95f,.424f,.35f,1.34f,.92f,-.62f,-.76f},1.78f,1.32f,350,21,1.40f,52,3},
 {"Van",{0,0xdcd9c8,2.56f,1.015f,2.18f,1.19f,1.50f,1.64f,.913f,.374f,1.07f,2.05f,1.65f,-2.42f,-2.49f},1.92f,1.19f,361,17,1.35f,47,6},
 {"Minibus",{0,0x1b849b,3.18f,1.042f,2.49f,1.21f,1.96f,2.08f,.94f,.389f,1.68f,2.67f,2.21f,-3.02f,-3.09f},2.53f,1.28f,456,15,1.33f,44,6},
 {"London taxi",{2,0x171c24,2.40f,1.01f,1.91f,1.11f,1.46f,1.54f,.912f,.369f,.39f,1.16f,.89f,-1.72f,-1.99f},1.21f,1.06f,238,19,1.44f,54,1},
 {"Double decker bus",{1,0xc81537,5.24f,1.22f,4.18f,1.08f,3.05f,3.33f,1.10f,.442f,4.15f,5.16f,5.04f,-5.06f,-5.14f},6.7f,1.72f,850,12,1.15f,39,8},
 {"Single decker bus",{0,0x057b82,5.12f,1.206f,2.96f,1.09f,3.01f,3.18f,1.08f,.446f,4.11f,5.02f,4.86f,-4.93f,-5.04f},5.67f,1.58f,740,13,1.2f,41,8},
 {"Coach",{0,0xf3e8cb,5.91f,1.232f,3.51f,1.41f,3.69f,3.85f,1.108f,.474f,4.92f,5.84f,5.48f,-5.61f,-5.82f},6.14f,1.67f,810,14,1.21f,44,8},
 {"Police car",{9,0xf2f6fb,2.49f,.984f,1.619f,1.03f,1.51f,1.56f,.891f,.36f,.22f,1.20f,.61f,-1.74f,-2.12f},1.23f,1.12f,260,27,1.73f,71,7},
 {"Ambulance",{0,0xe4e852,3.25f,1.104f,2.76f,1.21f,2.09f,2.02f,.989f,.40f,1.84f,2.79f,2.41f,-3.09f,-3.16f},2.89f,1.31f,460,19,1.37f,51,6},
 {"Fire engine",{0,0xd92d27,3.95f,1.21f,2.94f,1.345f,2.46f,2.33f,1.09f,.463f,2.94f,3.85f,3.64f,-3.80f,-3.88f},5.72f,1.63f,784,15,1.21f,44,8},
 {"Sports car",{7,0x0a9eaa,2.22f,.996f,1.32f,.827f,1.43f,1.37f,.903f,.332f,.086f,1.19f,.32f,-.69f,-1.64f},.87f,.98f,177,31,1.83f,77,0},
 {"Supercar",{7,0xfce234,2.43f,1.068f,1.24f,.778f,1.61f,1.52f,.973f,.337f,.02f,1.36f,.23f,-.66f,-1.57f},.95f,1.03f,190,38,1.93f,92,0},
 {"Classic car",{2,0x5e8f8d,2.29f,.92f,1.49f,.95f,1.34f,1.44f,.818f,.345f,-.07f,.87f,.63f,-.91f,-1.32f},.99f,.97f,176,17,1.33f,48,4},
 {"Convertible",{0,0xd94036,2.16f,.944f,1.31f,.862f,1.34f,1.37f,.843f,.318f,.057f,1.07f,.50f,-.58f,-.70f},.82f,.94f,164,25,1.66f,68,0},
 {"4x4",{8,0x496643,2.27f,1.037f,2.01f,1.204f,1.40f,1.42f,.917f,.44f,.16f,1.10f,.93f,-1.73f,-1.87f},1.72f,1.34f,374,19,1.38f,47,3},
 {"Lorry / HGV",{0,0x284692,4.77f,1.236f,3.72f,1.56f,3.04f,3.09f,1.10f,.484f,3.79f,4.66f,4.47f,-4.64f,-4.70f},6.33f,1.73f,825,13,1.18f,40,8},
 {"Tractor",{0,0x419749,2.12f,1.124f,2.69f,1.42f,1.35f,1.09f,.918f,.493f,-.48f,.60f,.47f,-1.32f,-1.48f},3.44f,1.55f,548,11,1.34f,23,3},
 {"Caravan",{0,0xf5efda,2.87f,1.116f,2.57f,1.15f,1.02f,.98f,.977f,.34f,1.85f,2.21f,2.016f,-2.58f,-2.74f},.99f,.77f,127,8,1.12f,22,6},
 {"Motorhome",{0,0xedebe0,3.58f,1.113f,2.94f,1.26f,2.32f,2.11f,.988f,.397f,2.04f,3.047f,2.61f,-3.43f,-3.51f},3.19f,1.32f,476,14,1.29f,41,6},
 {"Ice cream van",{0,0xffdedf,2.91f,1.059f,2.54f,1.13f,1.81f,1.78f,.95f,.369f,1.57f,2.54f,2.20f,-2.76f,-2.81f},2.27f,1.19f,395,15,1.34f,42,6},
 {"Delivery van",{0,0xf69d25,3.16f,1.071f,2.69f,1.21f,1.94f,2.05f,.94f,.388f,1.73f,2.67f,2.18f,-3.03f,-3.09f},2.34f,1.25f,430,17,1.32f,49,6},
 {"Motorbike",{0,0xb82337,1.104f,.396f,1.281f,.861f,.732f,.736f,.103f,.323f,-.199f,.628f,.416f,-.528f,-.656f},.27f,.69f,85,28,1.79f,70,0},
 {"Scooter",{0,0x8cced0,.976f,.367f,1.197f,.80f,.636f,.649f,.097f,.258f,-.206f,.52f,.39f,-.511f,-.67f},.19f,.60f,67,14,1.45f,32,5},
 {"Bicycle",{0,0xe27a26,.972f,.336f,1.127f,.803f,.57f,.57f,.072f,.352f,-.126f,.476f,.309f,-.489f,-.63f},.08f,.41f,39,4.5f,1.27f,13,5}
};
static_assert(sizeof(range)/sizeof(*range)==merseyModels);
struct Fleet {
 Plan cars[merseySlots];
 constexpr Fleet():cars{}{
  constexpr U paints[]={0x7d213b,0x00868f,0x405375,0xdfddd5,0xaebac8,0x313945,0xdf6930,0x507060};
  for(int i=0;i<merseySlots;i++){
   int k=i+merseyFirst,d=stock(k);auto& m=cars[i];m=range[d].shape;m.kind=k;
   if(i>=merseyModels&&(d<=Pickup||d==Van||d==Classic||d==Sports||d==FourByFour))
    m.colour=paints[((i*31)>>2)%8];
  }
 }
};
static Fleet city;
static Tune tunes[merseyModels+maxMade];
}
static const MerseyCars::Tune& merseyTune(U kind){return Cars06::drawn?MerseyCars::tunes[Cars06::model(kind)]:MerseyCars::range[Cars06::stock(kind)];}
static U styleKind(U kind){return Cars06::mersey(kind)?merseyTune(kind).shape.kind:kind;}
static float tyreRadius(const Plan& t,int i){
 int m=Cars06::drawn?Cars06::model(t.kind):-1;if(i>=2&&m>=0&&Cars06::rearWheel[m]>0)return Cars06::rearWheel[m];
 return Cars06::design(t.kind)==Cars06::Tractor&&i>=2?.731f:t.radius;}
