// The six kinds of small working boat: their hulls, plate by plate, and how
// they float. boats.bin holds one entry for each of the 66 boats ever built.
namespace Passage {
struct Craft {U lane,type,first,count;};
struct Part {V p,size;U rgb,mat;};
static_assert(sizeof(Craft)==16&&sizeof(Part)==32);
Craft* boats;
Part* panels;
constexpr int nShips=66;
const float beam[]={1.46f,1.47f,4.35f,3.75f,3.53f,5.3f};
const float length[]={4.8f,5.f,16.7f,14.65f,9.5f,22.f};
const float height[]={1.72f,2.03f,5.77f,6.44f,6.71f,7.13f};
const float mass[]={.68f,.76f,1.52f,1.91f,2.1f,3.1f};
const float pace[]={1.13f,1.2f,1.14f,.92f,.86f,.72f};
#include "rivercraft.inc"
void init(){
 H file=openf("boats.bin");U h[3];
 if(!valid(file)||!get(file,h,sizeof h)||h[0]!=0x54414f42||h[1]!=nShips||h[2]>20000)fail("Missing or incompatible boats.bin");
 boats=make<Craft>(nShips);panels=make<Part>(h[2]);
 if(!get(file,boats,sizeof(Craft)*nShips)||!get(file,panels,sizeof(Part)*h[2]))fail("Boats");closef(file);
 for(int j=0;j<nShips;j++){Craft& c=boats[j];if(c.type>=6||Q(c.first)+c.count>h[2]||!c.count)fail("Invalid vessel");}
 Rivercraft::refit();
}
}
