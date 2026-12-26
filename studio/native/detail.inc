namespace Terrain {struct LeafRow {int row,at;};bool overlap(V,V);void streetLeaves(int,Draw&);void streetLeaves(const LeafRow*,int);}
// Torn-off boughs, by their place in the list of things shown: they keep their leaves.
namespace Phys {static int boughs[600],boughRow[600],boughN;}
// Leaves for every hedge, bush and tree crown near the eye.
namespace Details {
void draw(){
 if(!mapMode){
  nearStatics06([](int row,int i){if(row>=streetFirst&&i<MAX_DRAW&&(boxes[row].flags&255)==8)Terrain::streetLeaves(row,visible[i]);},[](int row){return (boxes[row].flags&255)==8;});
  return;
 }
 for(int i=0;i<Phys::boughN;i++)Terrain::streetLeaves(Phys::boughRow[i],visible[Phys::boughs[i]]);
 static Terrain::LeafRow* leafy;if(!leafy)leafy=make<Terrain::LeafRow>(MAX_DRAW);
 const int n=leafRows06(leafy,MAX_DRAW);if(n)Terrain::streetLeaves(leafy,n);
}
}
