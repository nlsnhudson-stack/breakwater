R"GLSL(
// Finishes carried by the blocks themselves, in three spare paint bits.
// They need no palette file, so a building keeps them in any map.
// 1 fabric, 2 carpet, 3 glazed tile, 4 plaster, 5 painted timber,
// 6 leather, 7 enamel. One function serves Studio, Bell Street and London.
vec3 skStone(vec2 p){
 vec2 c=floor(p),f=fract(p),u=f*f*(3.-2.*f),s=6.*f*(1.-f);
 float a=hash(c),b=hash(c+vec2(1,0)),d=hash(c+vec2(0,1)),e=hash(c+1.);
 float lo=mix(a,b,u.x),hi=mix(d,e,u.x);
 return vec3(mix(lo,hi,u.y),s*vec2(mix(b-a,e-d,u.y),hi-lo));
}
void surfaceSkin(int skin,vec2 q,vec2 local,vec2 halfFace,vec3 U_,vec3 V_,vec3 view,float px,float detail,
                 inout vec3 dye,inout vec3 n,inout float rough,inout float metal){
 float close=1.-smoothstep(.0012,.0052,px),mid=(1.-smoothstep(.006,.034,px))*detail;
 vec2 gap=halfFace-abs(local);
 if(skin==1){
  // Woven cloth: over and under threads, slow creases, a soft edge sheen.
  vec2 t=q*210.;float over=mod(floor(t.x)+floor(t.y),2.);
  vec2 f=fract(t)-.5;
  float thread=over>.5?1.-4.*f.y*f.y:1.-4.*f.x*f.x;
  vec3 crease=skStone(q*vec2(5.1,3.7)+3.1*noise(q*2.3));
  vec3 slub=skStone(q*vec2(61.,17.));
  dye*=1.+mid*.16*(slub.x-.5)+close*.34*(thread-.62)+detail*.20*(crease.x-.5);
  n=normalize(n-detail*(U_*crease.y+V_*crease.z)*.10
               -close*.34*(over>.5?V_*f.y:U_*f.x)-mid*.05*(U_*slub.y+V_*slub.z));
  float seam=(1.-smoothstep(.0015,.004+px,abs(min(gap.x,gap.y)-.017)))*step(.11,min(halfFace.x,halfFace.y));
  dye*=1.-.24*seam*mid;
  float rim=fifth(1.-clamp(dot(view,n),0.,1.));
  dye+=(dye*.55+.012)*rim;rough=.95;
 }else if(skin==2){
  // Cut pile with tufts and brushed directions.
  vec3 tuft=skStone(q*173.),clump=skStone(q*39.);
  float swept=smoothstep(.34,.66,noise(q*vec2(1.7,.9)));
  dye*=.86+.23*swept*detail+.14*(1.-detail);
  dye*=1.+close*.78*(tuft.x-.5)+mid*.36*(clump.x-.5);
  n=normalize(n-close*.26*(U_*tuft.y+V_*tuft.z)-mid*.09*(U_*clump.y+V_*clump.z));
  float hem=1.-smoothstep(.016,.021+px,min(gap.x,gap.y));
  dye*=1.-.26*hem*step(.4,min(halfFace.x,halfFace.y));
  rough=.98;
 }else if(skin==3){
  vec2 size=vec2(.2,.1);
  vec2 g=q/size;g.x+=.5*mod(floor(g.y),2.);
  vec2 cell=floor(g),e=(.5-abs(fract(g)-.5))*size;
  float line=min(e.x,e.y),joint=1.-smoothstep(.0011,.0026+.55*px,line);
  joint*=min(1.,.0062/px);
  vec2 lip=sign(fract(g)-.5)*(1.-smoothstep(vec2(.002),vec2(.0075),e));
  float key=hash(cell)-.5;
  dye*=1.+.10*key*detail;
  n=normalize(n+mid*(.52*(U_*lip.x+V_*lip.y)+.018*(U_*(hash(cell+3.7)-.5)+V_*(hash(cell+8.1)-.5))));
  dye=mix(dye,vec3(.36,.345,.31),joint*.72*detail);
  rough=mix(.13,.9,joint);
 }else if(skin==4){
  // Rolled emulsion over hand-floated plaster.
  vec3 stipple=skStone(q*137.),nap=skStone(q*53.),trowel=skStone(q*vec2(1.9,1.3));
  dye*=1.+detail*.075*(trowel.x-.5)+mid*.05*(nap.x-.5)+close*.07*(stipple.x-.5);
  n=normalize(n-detail*.026*(U_*trowel.y+V_*trowel.z)-mid*.055*(U_*nap.y+V_*nap.z)
               -close*.085*(U_*stipple.y+V_*stipple.z));
  float web=abs(noise(q*1.35+.22*noise(q*9.))-.5);
  float crack=(1.-smoothstep(.0008,.0022+.9*px,web))*smoothstep(.66,.86,noise(q*.71+4.7));
  dye*=1.-.32*crack*mid;rough=.92;
 }else if(skin==5){
  // Satin gloss: brush marks along the board, worn arrises, old knocks.
  bool tall=halfFace.y>halfFace.x;
  vec2 b=tall?q.yx:q;vec3 along_=tall?V_:U_,over_=tall?U_:V_;
  vec3 brush=skStone(b*vec2(3.1,310.)),flow=skStone(b*vec2(1.3,23.));
  dye*=1.+mid*.055*(flow.x-.5)+close*.05*(brush.x-.5);
  n=normalize(n-close*.10*over_*brush.z-mid*.03*over_*flow.z);
  float knock=noise(q*31.+7.)*noise(q*6.3);
  float worn=smoothstep(.40,.60,knock)*(1.-smoothstep(.003,.013,min(gap.x,gap.y)));
  dye=mix(dye,vec3(.31,.215,.13),worn*mid*.7);
  rough=.36+.22*flow.x*detail+.3*worn;
 }else if(skin==6){
  vec3 grain=skStone(q*119.),fold=skStone(q*vec2(6.1,4.3)+noise(q*3.));
  dye*=1.+close*.3*(grain.x-.5)+detail*.22*(fold.x-.5);
  n=normalize(n-close*.30*(U_*grain.y+V_*grain.z)-detail*.11*(U_*fold.y+V_*fold.z));
  rough=.47+.17*grain.x*close;
 }else{
  // Vitreous enamel and glazed sanitary ware.
  vec3 wave=skStone(q*2.7);
  n=normalize(n-detail*.011*(U_*wave.y+V_*wave.z));
  dye*=1.+.03*(wave.x-.5);rough=.12;
 }
}
)GLSL"
