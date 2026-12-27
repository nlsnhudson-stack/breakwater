// The aircraft of a Studio map come from a file of their own, drawn by
// planes.mjs. Each takes over one of the eight places, together with its size,
// weight, cabin and seats. Places it leaves empty are not offered anywhere.
static bool fitted[count]={true,true,true,true,true,true,true,true};
static bool single[count];
static float ownSeam[count];
static const char* kindText[count];
struct Traits {
 char title[24],kind[24],blurb[96];
 float span,length,speed,mass,response,taper,cabinEnd,entry,wingR,root,rake,tyre,cabin[6];
 U budget,seats,paint,single;
 float door[8]; // see Doorway
};
static_assert(sizeof(Traits)==264);
static Traits traits[count];
bool offered(int i){return U(i)<U(count)&&fitted[i];}
// An older map or saved game may name a type that is no longer flown.
int inService(int i){
 if(offered(i))return i;
 constexpr int instead[count]={1,1,2,7,2,5,6,7};return U(i)<U(count)?instead[i]:2;
}
int nextOffered(int i,int step){do i=(i+count+step)%count;while(!offered(i));return i;}
const char* kind(int i,const char* old){return kindText[i]?kindText[i]:old;}
const char* blurb(int i){return traits[i].blurb;}
static void adoptDoor(int i,const Traits& t);
static void adopt(int i,const Traits& t){
 names[i]=t.title;kindText[i]=t.kind;spans[i]=t.span;lengths[i]=t.length;speeds[i]=t.speed;
 dryMass[i]=t.mass;patchBudget[i]=int(t.budget);response[i]=t.response;taper[i]=t.taper;cabinEnd[i]=t.cabinEnd;entryZ[i]=t.entry;
 wingRadius[i]=t.wingR;wingRoot[i]=t.root;wingRake[i]=t.rake;tyreSize[i]=t.tyre;seatCap[i]=t.single?int(t.seats):fittingRoom;wingPaint[i]=t.paint;
 cabin[i]={t.cabin[0],t.cabin[1],t.cabin[2],t.cabin[3],t.cabin[4],t.cabin[5]};single[i]=t.single!=0;
 ownSeam[i]=t.single?4.1f*grown:0;adoptDoor(i,t);if(i==7&&ab(t.cabin[0]-lowDeck)>.01f)fail("new-planes.bin is of another size: node tools/make-planes.mjs");
}
