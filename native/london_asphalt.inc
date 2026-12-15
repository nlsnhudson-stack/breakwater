R"GLSL(
// Value and analytic slopes in the same sample. No screen-space normal
// differences across the individual triangles of the London road mesh.
vec3 rdStone(vec2 p){
 vec2 cell=floor(p),q=fract(p);
 vec2 u=q*q*(3.-2.*q),s=6.*q*(1.-q);
 float a=hash(cell),b=hash(cell+vec2(1.,0.));
 float c=hash(cell+vec2(0.,1.)),d=hash(cell+1.);
 float lo=mix(a,b,u.x),hi=mix(c,d,u.x);
 return vec3(mix(lo,hi,u.y),s*vec2(mix(b-a,d-c,u.y),hi-lo));
}

// For the upwards face plane.yx is local XZ before the road shear.
// On short skew strips the *short* dimension is along the route. The
// lateral coordinate remains continuous across successive strips.
vec2 rdLane(float px,float drift){
 // Most sheared carriageways are short slices. Bridge and approach
 // slabs use two heavier profiles. Use the interpolated face coordinate for
 // each track. Inferring the angle from screen derivatives of kilometre-
 // scale world coordinates makes the paths shimmer at street level.
 bool strip=min(sizing.x,sizing.y)<2.13&&
     (abs(sizing.z-.061)<.0006||abs(sizing.z-.055)<.0006);
 strip=strip||abs(sizing.z-.07)<.0006||abs(sizing.z-.084)<.0006;
 bool alongX=strip?sizing.x>sizing.y:sizing.y>sizing.x;
 float breadth=alongX?sizing.x:sizing.y;
 float offset=abs(alongX?plane.x:plane.y);
 float confidence=smoothstep(1.92,2.55,breadth)*(1.-smoothstep(10.,15.,breadth));
 if(!strip)confidence*=smoothstep(.08,.51,abs(sizing.x-sizing.y)/max(sizing.x,sizing.y));
 float lane=breadth>6.05?breadth*.5:breadth;
 float centre=(offset>lane&&breadth>6.05?1.5:.5)*lane;
 float track=abs(abs(offset-centre+drift)-min(.78,lane*.29));
 float polished=1.-smoothstep(.08,.47+px,track);
 float tyre=1.-smoothstep(.035,.136+px,track);
 return confidence*vec2(polished,tyre);
}

void londonAsphalt(inout vec3 dye,inout vec3 n,inout float roughness,int material,float footprint,float dist){
 // The original asphalt ID also carries centre dashes, yellow paint,
 // crossing backgrounds and thin repair decals. Preserve these authored
 // colours and silhouettes. Only stationary wearing courses get wear.
 if(material!=2||normalV.y<.94||sizing.z<.016||max(colour.r,max(colour.g,colour.b))>.59||
    abs(colour.r-colour.b)>.155||(code&0x03000000u)==0x01000000u)return;
 vec2 p=world.xz;
 float px=max(.0001,footprint);
 float closeUp=1.-smoothstep(.022,.126,px);
 float grain=1.-smoothstep(.005,.029,px);
 float middle=1.-smoothstep(.09,.48,px);
 float detail=(1.-smoothstep(92.,236.,dist))*middle;
 // Broad oxidation and scattered limestone fines. Use world coordinates
 // for every scale so the pattern never starts over on a new road row.
 const mat2 rdRot=mat2(.8,.6,-.6,.8);
 vec2 q=rdRot*p;
 float age=noise(q*.094);
 float binder=noise(p*.38+age);
 float dust=smoothstep(.30,.86,age*.72+binder*.28);
 dye*=mix(vec3(.911,.887,.886),vec3(1.238,1.151,1.071),dust);
 roughness=.745+.124*dust;
 vec2 wear=rdLane(px,(age-.5)*.26+(binder-.5)*.072);
 if(detail<.002)return;
 float mottling=noise(q*2.48+vec2(7.4,15.8));
 float worn=wear.x*(.36+.64*binder)*detail;
 float rubber=wear.y*smoothstep(.42,.77,binder*.56+mottling*.27+age*.17)*detail;
 dye*=1.+detail*(.149*(binder-.5)+.126*(mottling-.5))-.115*worn-.093*rubber;
 roughness-=.114*worn+.052*rubber;

 // Occasional small, saw-cut utility repairs. An inset around each
 // random centre leaves no connecting lines or visible tiling boundaries.
 vec2 area=(p+vec2(3.14,9.64))*vec2(.093,.081);
 vec2 id=floor(area);
 float chance=hash(id+vec2(53.,84.));
 float seal=0.;
 if(chance>.48){
  vec2 local=(fract(area)-.5)*vec2(10.7527,12.3457);
  local-=vec2(hash(id+4.7),hash(id+8.3))*4.-2.;
  if(chance>.766)local=local.yx;
  vec2 radius=vec2(.46+.93*hash(id+22.),.99+1.59*hash(id+31.));
  vec2 edge=abs(local)-radius;
  float edgeDist=max(edge.x,edge.y)+(.035+.046*closeUp)*(mottling-.5);
  float aa=.017+px*.65;
  float infill=(1.-smoothstep(-aa,aa,edgeDist))*detail;
  seal=(1.-smoothstep(.006,.028+px,abs(edgeDist)))*closeUp;
  dye*=1.+infill*(.06-.32*hash(id+51.))-.285*seal;
  roughness-=infill*.046+seal*.176;
 }
 // Faint irregular residues in the wheel paths. Rain pools in the less
 // porous areas first, before the renderer's sheltered wet-film pass.
 float oil=smoothstep(.67,.885,binder*.42+mottling*.38+age*.20)*(.37+.63*wear.x)*detail;
 float damp=weatherState.z*detail*smoothstep(.18,.82,.62*(1.-binder)+.38*age);
 dye*=vec3(1.)-oil*vec3(.24,.22,.194)-damp*.094;
 roughness-=oil*.197+damp*.148;

 if(closeUp>.001){
  vec3 stone=rdStone(q*10.64+vec2(6.81,2.7));
  vec2 slope=transpose(rdRot)*stone.yz*(.068*closeUp);
  float grit=stone.x-.5;
  dye*=1.+.298*grit*closeUp;
  roughness+=.111*grit*closeUp;
  if(grain>.001){
   vec3 chips=rdStone(p*42.2+vec2(19.67,4.31));
   float fleck=smoothstep(.59,.94,chips.x);
   float pore=1.-smoothstep(.06,.36,chips.x);
   dye*=1.+grain*(.32*(chips.x-.5)+.30*fleck-.238*pore);
   dye+=vec3(.0085,.0074,.0065)*fleck*grain;
   roughness+=grain*(.085*pore-.062*fleck);
   slope+=chips.yz*(.154*grain);
  }
  n=normalize(n+vec3(slope.x,0.,slope.y)*(1.-.64*damp-.30*seal-.28*worn));
 }
 roughness=clamp(roughness,.235,.96);
}
)GLSL"
