R"GLSL(
// All coordinates are in world metres. Use the same pattern across spans
// created by a wheel cutting the surface or a track changing elevation.
float grBand(float width,float pixelSpan){
 return 1.-smoothstep(width*.29,width*.72,pixelSpan);
}
float grPaint(vec3 c){
 vec3 d=abs(colour*255.-c);
 return 1.-step(.58,max(max(d.r,d.g),d.b));
}
// Centred height, and its two analytic slopes, with a single set of taps.
// Unlike screen derivatives the slopes stay fixed under camera motion.
vec3 grRelief(vec2 p){
 vec2 i=floor(p),f=fract(p),v=f*f*(3.-2.*f);
 float a=hash(i),b=hash(i+vec2(1,0)),c=hash(i+vec2(0,1)),d=hash(i+1.);
 float k=a-b-c+d;
 return vec3(a-.5+dot(v,vec2(b-a,c-a))+k*v.x*v.y,
             6.*f*(1.-f)*(vec2(b-a,c-a)+k*v.yx));
}
// The two nearest displaced field centres give a continuous measure of
// distance to a boundary. Warping before subdivision bends the hedgelines.
// Keep this search off the streets, gardens and authored crop ribbons.
vec3 grPasture(vec2 p,float span,float wash,float loam,float clumps,vec3 turf){
 vec2 q=vec2(p.x+.23*p.y,p.y-.16*p.x)/vec2(153.,102.);
 q+=vec2(wash-.5,loam-.5)*vec2(.26,.12);
 vec2 cell=floor(q),uv=fract(q)-.5;
 float a=8.,b=8.,seed=0.;
 for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){
  vec2 offset=vec2(i,j);
  float h=hash(cell+offset);
  vec2 r=offset-uv+(fract(h*vec2(15.83,61.34))-.5)*.53;
  float ds=dot(r,r);
  b=min(b,max(a,ds));
  if(ds<a){a=ds;seed=h;}
 }
 float edge=(sqrt(b)-sqrt(a))*58.;
 float turn=fract(seed*19.7);
 vec2 dir=normalize(vec2(1.,.82*(turn-.5)));
 if(seed<.46)dir=vec2(-dir.y,dir.x);
 float run=dot(p,dir)+wash*.83;
 float cut=sin(run*(.74+.24*turn))*grBand(6.6,span);
 float tram=abs(abs(fract(run/21.)-.5)*21.-.96);
 float track=(1.-smoothstep(.12,.31+span*.47,tram))*grBand(1.15,span);
 // Pasture, standing corn, silage and a few sections of tilled soil.
 vec3 base=mix(vec3(.024,.072,.026),vec3(.098,.147,.042),seed*1.61);
 if(seed>.62)base=mix(vec3(.127,.105,.044),vec3(.224,.162,.059),(seed-.62)*3.25);
 if(seed>.91)base=vec3(.083,.052,.029);
 float wild=1.-smoothstep(.11,.26,seed);
 base=mix(base,turf*.68,wild);
 base*=1.+(.145*cut-.28*track)*(1.-wild)*smoothstep(.9,5.6,edge);
 base*=1.+.38*(loam-.5)+.18*(wash-.5);
 float width=1.2+1.24*loam+clumps*.83;
 float rim=1.-smoothstep(.18,width+min(2.,span*.74),edge);
 vec3 hedge=mix(vec3(.012,.031,.012),vec3(.045,.073,.019),loam+clumps*.35);
 return mix(base,hedge,rim*.94*grBand(15.,span));
}
// Scattered cut leaves over a finer thatch. Jitter the centre by the
// space left after picking length, so the tapered tips stay intact.
float grLeaf(vec2 q,float span,float density){
 float u=hash(floor(q)),v=hash(floor(q)+vec2(51.7,19.6));
 vec4 dice=fract(u*vec4(17.34,38.92,61.71,85.16));
 float reach=.104+.181*v;
 vec2 d=fract(q)-.5+(dice.xy-.5)*(.92-2.*reach);
 vec2 axis=normalize(dice.zw-.5+vec2(.013,-.072));
 float s=dot(d,axis)/reach;
 float bend=(fract(v*23.71)-.5)*.09;
 float across=dot(d,vec2(-axis.y,axis.x))+bend*(1.-s*s);
 float width=(.026+.032*fract(v*15.3))*max(0.,1.-s*s);
 float blade=1.-smoothstep(max(0.,width-span),width+span,abs(across));
 return blade*min(1.,width/span)*smoothstep(.47,.81,u+.38*density);
}
void londonEarth(inout vec3 dye,inout vec3 n,inout float roughness,int material,float footprint,float dist){
 if(material!=1&&material!=8)return;
 if(normalV.y<.83||world.y< -2.)return;
 vec2 p=world.xz;
 float rural=smoothstep(1760.,3040.,max(abs(p.x),abs(p.y)));
 float longest=max(sizing.x,sizing.y);
 // LondonFields uses foliage for the low green and straw crop ribbons.
 bool crop=material==8;
 if(crop&&(rural<.1||longest<2.8||min(sizing.x,sizing.y)>1.34||
           sizing.z>.28||world.y>10.))return;
 float nativeTurf=grPaint(vec3(122,148,81));
 float lane=grPaint(vec3(161,141,112));
 float tread=grPaint(vec3(180,161,130))+grPaint(vec3(153,132,97));
 float gravel=lane+tread+grPaint(vec3(155,141,115));
 float median=grPaint(vec3(128,129,76));
 // Farm soils and cut stubble have small paint variations along each strip.
 vec3 rgb8=colour*255.;
 bool bed=!crop&&rural>.12&&world.y<10.&&sizing.z<.079&&min(sizing.x,sizing.y)<1.49&&
          gravel<.5&&nativeTurf<.5&&rgb8.r>132.&&rgb8.g>106.&&rgb8.b<102.;
 float land=1.;
 if(nativeTurf>.5)land=textureLod(landMask,p/8192.+.5,clamp(log2(footprint*.5),0.,6.)).r;
 float lawn=smoothstep(.027,.044,land);
 float grass=max(step(colour.r*1.01,colour.g),median)*lawn;
 float damp=clamp(weatherState.z*.64+weatherState.x*.36,0.,1.);
 vec3 paint=linearPaint(colour);
 n=normalize(mix(n,normalV,(nativeTurf+lane)*.96));
 // Oblique spans are elongated. Keep across-view detail for the middle
 // distance, and retire fine blade and grit layers before their silhouettes alias.
 float span=min(footprint,dist*.0031+.002);
 vec2 slant=vec2(.856*p.x+.517*p.y,.856*p.y-.517*p.x);
 float wash=noise(slant*.0131);
 float loam=noise(p*.102+vec2(wash*1.83,-wash));
 float ridges=grBand(1.76,span);
 vec3 mound=vec3(0.);
 if(ridges>.001)mound=grRelief(slant*vec2(.72,1.18)+vec2(wash,loam)*.87)*ridges;
 float clumps=mound.x;
 float dry=smoothstep(.27,.8,.31*wash+.69*loam+clumps*.38);
 vec2 slope=mound.yz*.119;
 if(crop||bed){
  vec2 rows=sizing.x>sizing.y?p:p.yx;
  float ripple=sin(rows.x*19.23+loam*.63)*grBand(.325,span);
  float row=sin(rows.x*4.23+.51*wash)*grBand(1.48,span);
  float pair=abs(abs(fract((rows.x+.17*loam)/19.2)-.5)*19.2-.93);
  float trail=(1.-smoothstep(.14,.35+.48*span,pair))*grBand(1.52,span);
  float stripe=sin(.741*rows.x+wash*.35)*grBand(8.,span);
  vec3 base=paint*(crop?.58:.49);
  if(colour.g>colour.r)base=mix(base,vec3(.043,.111,.028),.62);
  dye=base*max(.28,1.+.115*row+.15*ripple+.43*clumps+.43*(dry-.5)+.125*stripe-.3*trail);
  slope+=sizing.x>sizing.y?vec2(ripple*.17,0.):vec2(0.,ripple*.17);
 }else if(grass>.001){
  // The mask is still 255 on village greens such as Mill Square. Level
  // settlement ground should read as clipped turf even near the map edge.
  float field=nativeTurf*rural*smoothstep(.08,.57,world.y)*smoothstep(.1,.5,land);
  float mow=sin(p.x*1.81+p.y*.49+.39*loam)*grBand(3.34,span);
  vec3 turf=mix(vec3(.028,.077,.028),vec3(.084,.136,.046),dry);
  turf*=1.+.185*mow+.054*mow*mow+.28*(wash-.5);
  if(field>.001)turf=mix(turf,grPasture(p,span,wash,loam,clumps,turf),field);
  vec2 margin=sizing.xy-abs(plane);
  float fray=(1.-smoothstep(.035,.38+loam*.26,min(margin.x,margin.y)))*(1.-nativeTurf);
  float verge=(1.-smoothstep(.05,.18,land))*nativeTurf;
  float wear=smoothstep(.38,.79,.57*loam+.43*(clumps+.5))*
             (.71*verge+.63*fray+.5*median+.19*dry);
  turf=mix(turf,vec3(.171,.111,.048),min(.86,wear));
  dye=mix(vec3(.158,.139,.113),turf,grass)*(1.+mix(.39,.59,field)*clumps);
 }else{
  // Crushed limestone, packed earth and the dark soil inside wheel ruts.
  vec3 base=mix(paint*.64,vec3(.158,.139,.113),nativeTurf);
  base=mix(base,base*vec3(.86,.93,1.06),gravel);
  dye=base*(1.+(.51-.17*gravel)*clumps+.38*(loam-.5)+.21*(wash-.5)-tread*(.13+.15*damp));
 }
 float leaf=max(grass,crop?1.:0.);
 float close=grBand(.216,span);
 float fine=grBand(.048,max(span,footprint*.63));
 float grain=0.;
 if(close>.001){
  vec3 first=grRelief(p*(vec2(4.76,6.61)+gravel*vec2(5.1,5.27))+vec2(loam,clumps)*.81);
  vec3 second=grRelief(slant*mix(vec2(13.9,16.1)+gravel*9.,vec2(19.1,9.4),leaf)+first.x*.44);
  float medium=grBand(.105-.042*gravel,span);
  grain=(first.x*(.83-.26*gravel-.13*leaf)+second.x*medium)*close;
  float pocket=1.-smoothstep(.015,.12,abs(second.x+.24*first.x));
  dye*=max(.36,1.+(.64-.12*leaf)*grain-.125*pocket*medium*(1.-leaf));
  vec2 facets=vec2(.856*second.y-.517*second.z,.517*second.y+.856*second.z);
  slope+=close*(first.yz*(.2-.07*gravel)+facets*medium*(.32-.034*leaf));
  if(fine>.001){
   if(leaf>.2){
    vec2 warp=vec2(first.x,second.x);
    vec3 fibre=grRelief(p*vec2(49.,19.3)+warp*.89);
    float blade=grLeaf(slant*13.7+warp*.36,min(.118,footprint*6.+.018),grain);
    float strands=fine*grBand(.029,span);
    dye*=1.+strands*.42*fibre.x;
    dye+=fine*blade*(dye*.24+vec3(.006,.011,.005));
    slope+=strands*fibre.yz*vec2(.18,.094);
   }else{
    vec2 q=slant*(11.3+9.8*gravel)+vec2(first.x,second.x)*.29+vec2(clumps,loam)*.81;
    float seed=hash(floor(q));
    vec4 dice=fract(seed*vec4(19.71,73.13,117.63,223.57));
    float size=.095+.196*dice.z*dice.z;
    vec2 local=fract(q)-.5+(dice.xy-.5)*(.81-1.84*size);
    vec2 facet=vec2(local.x+(.86*dice.w-.43)*local.y,local.y*(.81+.66*seed));
    float rim=mix(length(facet),max(abs(facet.x),abs(facet.y)),.42*dice.x);
    float aa=.029+min(.094,footprint*6.7);
    float stone=(1.-smoothstep(size-aa,size+aa,rim))*fine;
    stone*=smoothstep(.23,.47,dice.w+.31*clumps-.09*tread);
    dye=mix(dye,paint*mix(.22,1.08,seed),stone*(.56+.28*gravel));
    slope+=local*stone*1.32;
   }
  }
 }
 n=normalize(n-vec3(slope.x,0.,slope.y));
 float dampPatch=clamp(.66+.34*loam-.42*grain,.28,1.);
 dye*=1.-damp*dampPatch*mix(.31,.17,leaf);
 roughness=clamp(.837+.19*grain+leaf*.067-damp*dampPatch*(.344-.176*leaf),.36,.985);
}
)GLSL"
