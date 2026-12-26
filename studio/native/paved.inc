namespace Terrain {
// The continuous support stays a height field. A grate, bench or wall
// above the slab still belongs to the normal material cutter.
static bool paved06(const Box& b){
 // On a Studio map every road, kerb and footway is marked as ground, at any height.
 if(mapMode)return !b.group&&(b.flags&4096)&&!(b.flags>>16)&&(b.flags&255)<=2&&b.s.y<1.2f;
 if(b.group||b.flags&(256|512|2048|4096|8192|16384))return false;
 U mat=b.flags&255;
 if(b.p.y<-.07f||b.p.y>.34f||b.s.y>.35f)return false;
 if(mat==2)return true;
 if(mat!=0)return false;
 return b.p.y+b.s.y*.5f<=.34f&&(b.s.x*b.s.z>.68f||mx(b.s.x,b.s.z)>1.25f||b.s.y<.034f);
}
static void reindex06();
static void landing06(int row,V point,float energy);
}
