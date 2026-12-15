R"GLSL(
// Earth follows world metres, including the individual spans of a cut rut.
// Layer widths fade against the pixel footprint before they can shimmer.
float grBand(float width,float pixelSpan){
 return 1.-smoothstep(width*.29,width*.72,pixelSpan);
}
float grPaint(vec3 c){
 vec3 d=abs(colour*255.-c);
 return 1.-step(.58,max(max(d.r,d.g),d.b));
}
// A tuft has a dark root and three tapered highlights. Staggered centres
// and lean break the grid without moving the pattern with the eye.
vec2 grTuft(vec2 p,float span){
 vec2 cell=floor(p);
 float u=hash(cell),v=hash(cell+vec2(51.7,19.6));
 vec2 d=fract(p)-.5+(vec2(u,v)-.5)*.23;
 d.x+=d.y*(u-.5)*.53;
 float h=clamp(d.y+.35,0.,.72);
 float w=.063-.057*h;
 float edge=abs(abs(d.x)-h*(.18+.18*v));
 edge=min(edge,abs(d.x+.026*h));
 float stem=(1.-smoothstep(w,w+span,edge))*smoothstep(-.39,-.28,d.y)
            *(1.-smoothstep(.12+.16*u,.37,d.y));
 return vec2(stem*(.42+v*.58),max(0.,1.-dot(d,d)*7.));
}
void londonEarth(inout vec3 dye,inout vec3 n,inout float roughness,int material,float footprint,float dist){
 if(material!=1&&material!=8)return;
 if(normalV.y<.83||world.y< -2.)return;
 vec2 p=world.xz;
 float farEdge=max(abs(p.x),abs(p.y));
 float rural=smoothstep(1760.,3040.,farEdge);
 float longest=max(sizing.x,sizing.y);
 // LondonFields emits long low green and straw-coloured crop ribbons
 // using the foliage material. Never treat ordinary tree crowns as turf.
 bool crop=material==8;
 if(crop&&(rural<.1||longest<2.8||min(sizing.x,sizing.y)>1.34||
           sizing.z>.28||world.y>10.))return;
 float nativeTurf=grPaint(vec3(122,148,81));
 float grass=step(colour.r*1.01,colour.g);
 float lane=grPaint(vec3(161,141,112));
 float tread=grPaint(vec3(180,161,130))+grPaint(vec3(153,132,97));
 float gravel=lane+tread+grPaint(vec3(155,141,115));
 float median=grPaint(vec3(128,129,76));
 grass=max(grass,median);
 // Retain the same shoulder position as Terrain::lawn. This atlas is
 // distance from hard surfaces, not a map of individual trees.
 float land=1.;
 if(nativeTurf>.5)land=textureLod(landMask,p/8192.+.5,clamp(log2(footprint*.5),0.,6.)).r;
 float lawn=smoothstep(.027,.044,land);
 grass*=lawn;
 float damp=clamp(weatherState.z*.64+weatherState.x*.36,0.,1.);
 float sweep=noise(vec2(p.x+.43*p.y,p.y-.43*p.x)*.0091);
 float patchiness=noise(p*.042+vec2(sweep*1.37,-sweep));
 float dry=smoothstep(.29,.79,.54*sweep+.46*patchiness);
 float resolving=grBand(.93,footprint);
 float flecks=.5;
 if(resolving>.001)flecks=noise(p*.86+vec2(patchiness,1.31*sweep));
 float scuff=(flecks-.5)*resolving;
 float grove=0.;
 vec3 paint=linearPaint(colour);
 // Flatten the bevel where adjoining ground plates and the one metre
 // graded pieces of a farm track touch. Physical contact is unchanged.
 n=normalize(mix(n,normalV,(nativeTurf+lane)*.94));
 if(grass>.001&&!crop){
  float roughField=nativeTurf*rural;
  float verge=(1.-smoothstep(.05,.18,land))*nativeTurf;
  grove=roughField*smoothstep(.49,.76,.62*noise(p*.0149+37.)+
                          .38*(1.-patchiness)+scuff*.18);
  // Broad irregular paddocks use alternate cutting directions. Rounded
  // headlands soften their edges, leaving distant shapes legible in flight.
  vec2 local=(p+vec2(11.,-7.)*(sweep-.5))/vec2(126.,94.);
  vec2 plot=floor(local);
  vec2 uv=fract(local)-.5;
  float seed=hash(plot);
  float edge=1.-smoothstep(.43,.5,max(abs(uv.x),abs(uv.y)));
  float managed=roughField*edge*(1.-grove)*smoothstep(.04,.41,seed);
  float field=managed*(seed-.47);
  float phase=mix(p.x,p.y,step(.5,seed))+sweep*2.;
  float cut=sin(phase*.7854)*managed*grBand(8.,footprint);
  float mow=sin(p.x*1.346+p.y*.296+patchiness*.43)*(1.-roughField)*grBand(4.66,footprint);
  vec3 turf=mix(vec3(.064,.146,.039),vec3(.215,.268,.078),dry);
  turf=mix(turf,paint,.26+.14*(1.-nativeTurf));
  turf+=vec3(.109,.059,.012)*field;
  turf*=1.+.094*cut+.057*mow+.225*scuff+.122*(patchiness-.5);
  vec3 understory=mix(vec3(.047,.099,.032),vec3(.124,.133,.053),dry);
  turf=mix(turf,understory*(1.+.41*scuff),grove*.86);
  float wear=smoothstep(.48,.79,patchiness*.68+.32*flecks)*(.58*verge+.19*dry+.46*median);
  turf=mix(turf,vec3(.244,.179,.086),wear);
  dye=mix(dye,turf,grass*.87);
 }else if(!crop){
  // Keep wheel furrows darker than compacted limestone and preserve the
  // actual source browns exposed by Terrain::indent06.
  float spread=1.+.38*scuff+.16*(patchiness-.5)+.14*(dry-.5);
  dye=mix(dye,paint*spread,.6);
  dye*=1.-tread*(.055+.12*damp);
 }
 // Crop direction follows each actual strip, both axes. Stubble and
 // ridges are narrower than the metre-wide planted geometry.
 bool bed=longest>3.&&rural>.12&&world.y<10.&&min(sizing.x,sizing.y)<1.49&&gravel<.5&&
          nativeTurf<.5&&sizing.z<.079&&colour.r>.49&&colour.b<.42;
 if(crop||bed){
  vec2 rows=sizing.x>sizing.y?p:p.yx;
  float ripple=sin(rows.x*19.23+patchiness*.63)*grBand(.325,footprint);
  float row=sin(rows.x*4.23+.51*sweep)*grBand(1.48,footprint);
  vec3 straw=paint*(1.+.12*row+.2*ripple+.42*scuff+.38*(dry-.5));
  dye=mix(dye,straw,crop?.89:.74);
  n=normalize(n+(sizing.x>sizing.y?vec3(ripple,0,0):vec3(0,0,ripple))*.118);
 }
 float close=grBand(.142,footprint)*(1.-smoothstep(56.,138.,dist));
 float fine=grBand(.032,footprint);
 float granules=.5;
 if(close>.001){
  vec2 tilted=vec2(.856*p.x+.517*p.y,.856*p.y-.517*p.x);
  float a=noise(tilted*vec2(8.87,4.19)+flecks);
  float b=noise(p*vec2(4.77,12.15)-a*.33);
  granules=mix(.5,a,close);
  vec2 bump=vec2(a,b)-.5;
  dye*=1.+close*dot(bump,vec2(.245,.178));
  if(fine>.001){
   if(grass>.2||crop){
    vec2 tuft=grTuft(tilted*vec2(9.6,7.7),min(.088,footprint*4.5+.013));
    float shade=tuft.x-.42*tuft.y;
    vec3 tip=mix(vec3(.166,.222,.056),vec3(.35,.231,.057),max(grove,dry*.64));
    dye=mix(dye,tip,fine*tuft.x*.47);
    dye*=1.+fine*.35*shade;
    bump+=vec2(shade,-shade*.63)*fine;
   }else{
    // Warp the bed with the same low-frequency grain used for relief.
    // Smaller fragments can stray farther from the centre of a cell.
    vec2 q=tilted*(11.3+2.4*gravel)+vec2(a,b)*.53+vec2(flecks,patchiness)*.81;
    vec2 cell=floor(q);
    float seed=hash(cell);
    vec4 dice=fract(seed*vec4(19.71,73.13,117.63,223.57));
    float size=.065+.172*dice.z*dice.z;
    vec2 local=fract(q)-.5+(dice.xy-.5)*(.81-1.84*size);
    vec2 facet=vec2(local.x+(.86*dice.w-.43)*local.y,local.y*(.81+.66*seed));
    float rim=mix(length(facet),max(abs(facet.x),abs(facet.y)),.42*dice.x);
    float aa=.029+min(.094,footprint*6.7);
    float stone=(1.-smoothstep(size-aa,size+aa,rim))*fine;
    stone*=smoothstep(.27,.51,dice.w+.31*scuff-.09*tread);
    // Muted mineral variation, leaving the substrate and wetness legible.
    dye=mix(dye,paint*mix(.63,1.28,seed),stone*(.38+.21*gravel));
    bump+=local*stone*1.65;
   }
  }
  n=normalize(n+vec3(bump.x,0.,bump.y)*close*(.324+gravel*.13));
 }
 float dampPatch=clamp(.66+.27*patchiness-.3*(granules-.5),.28,1.);
 dye*=1.-damp*dampPatch*mix(.29,.17,grass);
 roughness=clamp(.856+.14*(granules-.5)+grass*.054-damp*dampPatch*(.302-.139*grass),.38,.985);
}
)GLSL"
