// Indices 0..39, 40..54 and 55..82 mirror catalogue.json. Locations are
// registered while emitting the real plot, so moving a plot moves its entry.
constexpr const char* districts[]={
 "Cottage","2-bed terrace","3-bed terrace","Townhouse","Semi-detached","Detached",
 "Bungalow","Farmhouse","Manor house","Council flats","Del Boy tower","Modern flats","Warehouse flats",
 "Corner shop","Greggs","Tesco","Currys","Shell","The Fox","Costa","The Net Loft","Fish and chips",
 "Oxfam","Peel Estates","Quayside MOT","Low office","Office tower","Skyscraper","Hotel","Hospital",
 "School","Police station","Fire station","Warehouse","Factory","Barn","Church","Railway station",
 "Airport terminal","Pier arcade",
 "Redcliff Castle","Jubilee Bridge","St Cuthbert's","Airport","Crown Docks","Alexandra Pier","West Point light",
 "Kingshaven Central","Exchange clock","Rovers Ground","Observatory","Buttermarket","Empire Theatre","Maritime Museum","Kingshaven Wheel"
};
static_assert(sizeof(districts)/sizeof(*districts)==55);
constexpr const char* extras[]={"Runway jet","Tube platform","Tube entrance","Elmwick village","Dirt track","Promenade","Inner suburbs","Motorway","High Street","Exchange Quarter","Station Quarter","Buttermarket","Crown Dockyard","Dunley","Langsett","Barford Market","Marlbridge","Ashbury"};
constexpr const char* yorkStops[]={"High Street","Canal Street","Skipton Castle","Railway station","Holy Trinity","Canal Basin"};

constexpr int firstOf[]={0,40,55,83,101,107},sizeOf[]={40,15,28,18,6,8};
constexpr const char* groups[]={"Buildings","Landmarks","Vehicles","Districts","Skipton","Boats"};
static const char* entryLabel(int k){
 return k<55?districts[k]:k<83?merseyCarName(k-55):k<101?extras[k-83]:k<107?yorkStops[k-101]:Marine::names[k-107];
}
static void directory(int x,int y,int w){
 int width=w/6;
 for(int g=0;g<6;g++)button(TABGROUP+g,x+g*width,y+127,width-6,44,groups[g],g==category,false,18);
 int n=sizeOf[category];int start=firstOf[category];
 for(int j=0;j<18&&firstItem+j<n;j++){
  int k=firstItem+start+j;
  button(DEST+k,x+(j%3)*251,y+190+(j/3)*68,241,56,entryLabel(k),false,false,19);
 }
 if(n>18){
  button(LESSPAGE,x,y+643,143,48,"Previous");
  button(MOREPAGE,x+149,y+643,143,48,"Next");
  char s[40];sprintf(s,"%d / %d",1+firstItem/18,(n+17)/18);
  text(x+328,y+674,s,17,pale,MONO);
 }
 if(category==5){
  text(x,y+454,"Board a moving vessel",26,paper,COND);
  text(x,y+494,"WASD  Steer and reverse     Space  Brake     C  View     V  Leave",17,pale,MONO,0,w);
  text(x,y+529,"On the liner and cargo ship, press G to explore each deck.",18,peach,BODY,0,w);
  text(x,y+566,"You can also aim at a passing boat and press V.",18,pale,BODY,0,w);
 }
 if(category==4)text(x,y+588,"Map data  (c) OpenStreetMap contributors  /  OS 2026",16,pale,MONO);
}
