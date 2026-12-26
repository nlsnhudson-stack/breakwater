// GLSL. What is behind a window that stands too far off for its real room to be
// lit and shown: a room with depth, seen along the line of sight. It keeps its
// place behind the wall as one walks past, unlike a painted pane.
R"LONDON(
#ifdef ROOF_AT
vec3 roomLight(float cell,float home){
 float c=hash(vec2(cell,41.7));
 return home>.99?vec3(.70,.86,1.):c<.66?vec3(1.,.58,.25):c<.92?vec3(1.,.72,.42):vec3(.84,.90,1.);
}
// s: metres along the wall. up: metres above the room's own floor. d: into it.
vec3 drawnRoom(float s,float up,float storey,vec3 d,vec2 size,float home,float night,float footprint){
 bool office=size.y>.95||home>.99;
 float wide=office?7.4:3.7,deep=office?6.4:3.7,tall=2.7;
 float cell=floor(s/wide);vec2 key=vec2(cell,storey);
 float a=hash(key+.31),b=hash(key.yx+7.7),c=hash(key+19.3);
 vec3 paper=a<.3?vec3(.66,.57,.43):a<.5?vec3(.42,.50,.40):a<.68?vec3(.40,.50,.60):a<.8?vec3(.62,.36,.27):vec3(.70,.67,.62);
 if(office)paper=mix(paper,vec3(.62,.64,.66),.75);
 vec3 tint=roomLight(cell+storey*7.,home);
 float lit=step(.01,home)*(.95+.75*home)*night;
 // Too far off to make anything out: only how light it is.
 vec3 mean=paper*(tint*lit*.34+skyLight()*.035);
 if(footprint>.36)return mean;
 vec3 p=vec3(s-cell*wide,clamp(up,.03,tall-.03),0.);
 d=vec3(abs(d.x)<.001?.001:d.x,abs(d.y)<.001?.001:d.y,max(d.z,.05));
 vec3 reach=(vec3(d.x>0.?wide:0.,d.y>0.?tall:0.,deep)-p)/d;
 float t=min(reach.x,min(reach.y,reach.z));vec3 q=p+d*t;
 vec3 dye=paper;float glow=0.;
 vec3 bulb=vec3(wide*.5,tall-.42,deep*.46);
 if(t==reach.y){
  if(d.y>0.){dye=vec3(.74);if(office){vec2 g=abs(fract(q.xz/vec2(1.85,1.6))-.5);glow=smoothstep(.36,.32,g.x)*smoothstep(.17,.13,g.y)*2.2;}}
  else dye=office?vec3(.16,.18,.21):b<.5?vec3(.33,.20,.11):vec3(.36,.30,.25);
 }else if(t==reach.z){
  float x=q.x/wide;
  // A door or a picture on the far wall.
  if(!office&&abs(x-.2-.6*c)<.115&&q.y<2.05)dye=vec3(.55,.50,.42);
  else if(!office&&abs(x-fract(.7+c)*.6-.2)<.13&&abs(q.y-1.6)<.27)dye=vec3(b,.35+.3*a,.8-.6*b)*.45;
 }else if(b>.4&&q.z>deep*.35&&q.y<1.95){
  // Shelves along a side wall.
  dye=mix(vec3(.26,.15,.08),vec3(hash(vec2(floor(q.z*14.),floor(q.y*3.)+a*9.)),.32,.28)*.6,step(.16,fract(q.y*2.9)));
 }
 // Furniture standing in the room, back to front.
 for(int i=0;i<2;i++){
  float z=i==0?deep*.80:deep*.42,at=(z-p.z)/d.z;if(at>t)continue;vec3 w=p+d*at;
  if(office){
   float desk=abs(fract(w.x/2.3+c+.37*float(i))-.5);
   if(w.y<.74&&desk<.40||w.y<1.2&&w.y>.80&&desk<.13){t=at;q=w;dye=w.y>.76?vec3(.05,.06,.08):vec3(.42,.36,.29);glow=w.y>.84&&desk<.115&&hash(key+float(i)+floor(w.x/2.3))>.5?.35:0.;}
  }else{
   float mid=wide*(i==0?.25+.5*b:.2+.6*a),half1=i==0?.55+.45*c:.35+.3*b,high=i==0?(c>.55?1.85:.85):.72;
   if(abs(w.x-mid)<half1&&w.y<high){t=at;q=w;dye=i==0?mix(vec3(.28,.17,.09),vec3(.22,.30,.34),step(.5,a)):vec3(.40,.24,.13);}
  }
 }
 vec3 r=q-bulb;float lamp=office?.62:1.05/(1.+.62*dot(r,r))+.10;
 lamp*=.72+.28*smoothstep(0.,.5,min(min(q.x,wide-q.x),min(q.y,tall-q.y)));
 // The shade of the lamp itself.
 if(!office){vec3 m=bulb-p;float along2=clamp(dot(m,d),0.,t);glow+=2.4*smoothstep(.20,.15,length(m-d*along2));}
 vec3 seen=tint*(dye*lamp*1.05+glow)*lit;
 // By day the window itself lights the room, less the deeper one looks.
 seen+=dye*skyLight()*vec3(.17,.185,.20)*.42/(1.+.55*q.z*q.z);
 // Curtains hang at the sides, and some are drawn; a few blinds are half down.
 if(!office){
  float pull=c<.17?1.:c<.62?.23:0.,edge2=abs(p.x/wide-.5)*2.;vec3 cloth=mix(vec3(.62,.50,.36),mix(vec3(.50,.20,.17),vec3(.26,.36,.44),step(.5,b)),step(.45,a));
  float hung=max(step(1.-pull,edge2),b>.83?step(1.75-.6*a,p.y):0.);
  float fold=.80+.20*sin(s*46.)*smoothstep(.05,.015,footprint);
  seen=mix(seen,cloth*fold*(tint*lit*.42+skyLight()*.075),hung*.96);
 }
 return mix(seen,mean,smoothstep(.08,.34,footprint));
}
#endif
)LONDON"
