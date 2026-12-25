// Inside MarineKit. Ships designed in Studio. Each design is one block of
// data, held in the map file, and takes a hull class of its own after the nine
// built in. Coordinates are the vessel's: X forward, Y up from the design
// waterline, Z to starboard. Heights of decks are the top of the floor.
namespace Own {
constexpr int most=8,firstType=9,ribs=32,rows=7,wallsMost=7,cellsMost=2*(wallsMost+1),hatchMost=16;
struct Plate {V p,h;U rgb,mat,tags;}; // tags: 1-2 bulkhead, 4 shell, 8 inside
struct Chunk {V lo,hi;U first,count,inside;};
struct Solid {V p,h;};
struct Space {V lo,hi;};
// Doors between the compartments below the main deck come after the others. Their
// `room` and `other` are compartments, and 256 in the style means across the ship.
struct Door {int room,other;V sill;float height,width;U style;};
struct Leaf {V sill;float width,height;U style;}; // style: low byte the look, 256 across the ship
struct Well {V lip;float width,length;};
struct Flight {V foot,head;float width;};
struct Post {V p;U code;}; // turn, job from bit 4, 256 seated, 512 a room of their own
struct Stop {char name[24];V foot;float yaw,pitch;};
struct Head {
 U magic,version,bytes,plates,chunks,solids,rooms,storeys,doors,leaves,wells,spare;
 char name[24];
 // Bulkheads divide the hull along its length, and a wall down the middle divides
 // each part again. Compartment 2n is the port side of part n, 2n+1 the starboard.
 U walls,gates,hatches,machinery; // machinery: a bit for each compartment with engines in it
 float spec[7],half,beam,height,bob,deck,centre,hold[6],volume,wall[wallsMost];
 V eye,wheel;
 struct {V lip;float width;} hatch[hatchMost];
 U basins;struct Basin {V lo,hi;} basin[4]; // swimming pools, by the insides of their tanks
 float level[rows],breadth[rows][ribs];
 Stop stop[6];
};
constexpr U magic=0x50494853;
struct Design {
 const Head* head;const Plate* plates;const Chunk* chunks;const Solid* solids;
 const Space* rooms;const Space* storeys;const Door* doors;const Leaf* leaves;const Well* wells;const Flight* flight;const Post* post;U flights,posts;
 // Half the width of the hull here, at a height between keel and deck.
 float breadth(float x,float y)const{
  auto& h=*head;float u=clamp((x/h.half+1)*.5f*(ribs-1),0,ribs-1.001f);int i=int(u);u-=i;
  auto row=[&](int k){return h.breadth[k][i]+(h.breadth[k][i+1]-h.breadth[k][i])*u;};
  int k=0;while(k<rows-2&&y>h.level[k+1])++k;float t=clamp((y-h.level[k])/mx(.01f,h.level[k+1]-h.level[k]),0,1);
  return row(k)+(row(k+1)-row(k))*t;
 }
};
static Design designs[most];static int count;
static Design read(const B* data,U size){
 const Head& h=*(const Head*)data;
 if(size<sizeof(Head)||h.magic!=magic||h.version!=4||h.bytes!=size||(size&3))fail("Ship design");
 const B* at=data+sizeof(Head);
 auto take=[&](U n,U each){const B* p=at;if(Q(at-data)+Q(n)*each>size)fail("Ship design tables");at+=Q(n)*each;return p;};
 Design d;d.head=&h;
 d.plates=(const Plate*)take(h.plates,sizeof(Plate));d.chunks=(const Chunk*)take(h.chunks,sizeof(Chunk));d.solids=(const Solid*)take(h.solids,sizeof(Solid));
 d.rooms=(const Space*)take(h.rooms,sizeof(Space));d.storeys=(const Space*)take(h.storeys,sizeof(Space));d.doors=(const Door*)take(h.doors+h.gates,sizeof(Door));
 d.leaves=(const Leaf*)take(h.leaves,sizeof(Leaf));d.wells=(const Well*)take(h.wells,sizeof(Well));
 d.flights=h.spare&4095;d.posts=h.spare>>12;if(d.flights>120||d.posts>6000)fail("Ship design posts");
 d.flight=(const Flight*)take(d.flights,sizeof(Flight));d.post=(const Post*)take(d.posts,sizeof(Post));
 for(U i=0;i<d.posts;i++)if((d.post[i].code>>4&15)>7||d.post[i].code>1023)fail("Ship design post");
 if(at!=data+size)fail("Ship design length");
 if(h.walls<1||h.walls>U(wallsMost)||h.hatches>U(hatchMost)||h.gates>200||h.doors+h.gates>1400||h.machinery>>2*(h.walls+1))fail("Ship design holds");
 if(h.basins>4)fail("Ship design pools");for(U i=0;i<h.basins;i++){V s=h.basin[i].hi-h.basin[i].lo;if(!(s.x>.3f&&s.y>.1f&&s.z>.3f&&s.x<80&&s.y<8&&s.z<40))fail("Ship design pools");}
 if(!h.plates||h.plates>400000||h.solids>4000||h.rooms>1000||h.storeys>16||h.doors>1400||h.leaves>1500||h.wells>40||h.storeys<1||!h.rooms||h.name[23])fail("Ship design limits");
 auto good=[](float v,float a,float b){return v>=a&&v<=b;};
 if(!good(h.half,2,126)||!good(h.beam,.6f,30)||!good(h.height,1,62)||!good(h.deck,.2f,30)||!good(h.volume,1,400000)||
    !(h.wall[0]>h.hold[0]&&h.hold[1]>h.wall[h.walls-1]&&h.hold[3]>h.hold[2]&&h.hold[5]>.2f)||!good(h.spec[0],.5f,400000)||!good(h.spec[6],.1f,14))fail("Ship design sizes");
 U next=0;for(U i=0;i<h.chunks;i++){auto& c=d.chunks[i];if(c.first!=next||c.inside>1)fail("Ship design pieces");next+=c.count;}
 if(next!=h.plates)fail("Ship design pieces");
 for(U i=1;i<h.rooms;i++)if(d.rooms[i].lo.y<d.rooms[i-1].lo.y)fail("Ship design deck order");
 for(U i=0;i<h.doors;i++)if(U(d.doors[i].room)>=h.rooms||d.doors[i].other>=int(h.rooms))fail("Ship design door");
 for(U i=1;i<h.walls;i++)if(!(h.wall[i]>h.wall[i-1]+1))fail("Ship design bulkheads");
 for(U i=0;i<h.gates;i++){auto& q=d.doors[h.doors+i];if(U(q.room)>=2*(h.walls+1)||U(q.other)>=2*(h.walls+1))fail("Ship design watertight door");}
 for(auto& s:h.stop)if(s.name[23])fail("Ship design landing");
 return d;
}
}
static bool own(int v){return v>=first+4&&v<first+4+Own::count;}
static const Own::Design& design(int v){if(!own(v))fail("Ship design number");return Own::designs[v-first-4];}
static const Own::Design& designOf(U type){return Own::designs[type-Own::firstType];}
