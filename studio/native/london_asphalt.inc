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

// Piecewise planar stone faces and their local gradients. Folding the
// unit square around the diagonal keeps adjacent triangles continuous.
vec3 rdFacet(vec2 p){
 vec2 i=floor(p),f=fract(p);
 bool flip=f.x+f.y>1.;
 if(flip){i+=1.;f=1.-f;}
 float s=flip?-1.:1.;
 float a=hash(i);
 vec2 g=vec2(hash(i+vec2(s,0.)),hash(i+vec2(0.,s)))-a;
 return vec3(a+dot(f,g),s*g);
}
// Integrated coverage of a ribbon, including widths below one pixel.
float rdBand(float gap,float radius,float aa){
 return (1.-smoothstep(max(0.,radius-aa),radius+aa,abs(gap)))*min(1.,1.55*radius/aa);
}

void londonAsphalt(inout vec3 dye,inout vec3 n,inout float roughness,int material,float footprint,float dist){
 // Leave authored road paint, crossing overlays and detached pieces alone.
 if(material!=2||normalV.y<.94||sizing.z<.016||max(colour.r,max(colour.g,colour.b))>.59||
    abs(colour.r-colour.b)>.155||(code&0x03000000u)==0x01000000u)return;
 vec2 p=world.xz;
 const mat2 turn=mat2(.8,.6,-.6,.8);
 vec2 q=turn*p;
 float px=max(.0001,footprint);
 float nearStone=1.-smoothstep(.012,.075,px);
 float chips=1.-smoothstep(.004,.024,px);
 float coarse=1.-smoothstep(.045,.253,px);
 float repairRange=(1.-smoothstep(.32,1.85,px))*(1.-smoothstep(79.,175.,dist));
 float rain=clamp(weatherState.z,0.,1.);
 float age=mix(noise(q*.107),.5,smoothstep(1.65,6.8,px));
 float binder=mix(noise(p*.43+age),.5,smoothstep(.46,1.91,px));
 float chalk=smoothstep(.21,.82,.65*age+.35*binder);
 // Oxidised fines give old blue-grey roads a warmer, paler high surface.
 dye*=mix(vec3(.804,.798,.813),vec3(1.245,1.159,1.056),chalk);
 roughness=.712+.15*chalk;
 if(dist>252.)return;

 // On skew strips the short dimension follows the route. On long
 // slabs the short dimension spans it. Derive the lateral coordinate
 // before shear, so wear follows both carriageways through bends.
 bool strip=min(sizing.x,sizing.y)<2.13&&
     (abs(sizing.z-.061)<.0006||abs(sizing.z-.055)<.0006||abs(sizing.z-.096)<.0006);
 strip=strip||abs(sizing.z-.07)<.0006||abs(sizing.z-.084)<.0006;
 bool alongX=strip?sizing.x>sizing.y:sizing.y>sizing.x;
 float breadth=alongX?sizing.x:sizing.y;
 float across=alongX?plane.x:plane.y;
 float confidence=smoothstep(1.88,2.51,breadth)*(1.-smoothstep(10.,15.,breadth));
 if(!strip)confidence*=smoothstep(.06,.44,abs(sizing.x-sizing.y)/max(sizing.x,sizing.y));
 // At a grazing angle one pixel may span metres down the street but
 // only centimetres across it. Keep longitudinal detail independently.
 vec3 sight=eye-world;
 float skew=abs(alongX?sight.z:sight.x)/max(.45,abs(sight.y));
 float lateral=min(px,.00145*dist*sqrt(1.+skew*skew));
 float aa=.004+.59*lateral;
 float pathFade=confidence*(1.-smoothstep(.13,.71,lateral))*(1.-smoothstep(92.,252.,dist));
 float lane=breadth>6.05?breadth*.5:breadth;
 float offset=abs(across);
 float centre=(offset>lane&&breadth>6.05?1.5:.5)*lane;
 float drift=(age-.5)*.265+(binder-.5)*.063;
 float track=abs(offset-centre+drift)-min(.795,lane*.283);
 float shoulder=breadth-offset;
 float verge=pathFade*rdBand(shoulder,.32,aa+.21);
 float rolled=pathFade*rdBand(track,.314,aa+.214);
 float rubber=pathFade*rdBand(track+.035,.095,aa+.043);
 float joint=pathFade*rdBand(offset-lane,.028,aa+.016);
 // A shallow cold joint follows the edge of the paving machine pass.
 // Leave a narrow pale stone lip beside the dark bituminous seam.
 float lip=pathFade*rdBand(offset-lane-.061,.022,aa+.011);
 float abrasion=rolled*(.59+.41*binder);
 float streak=noise(vec2(across*5.3,dot(p,vec2(.21,.167))));
 float tread=(1.-smoothstep(.035,.151,lateral))*(1.-smoothstep(.63,2.12,px));
 rubber*=.29+.71*smoothstep(.24,.78,mix(binder,streak,tread));
 dye*=1.+.085*lip-.205*abrasion-.198*rubber-.25*joint;
 dye=mix(dye,dye*vec3(1.31,1.16,.976)+vec3(.008,.005,.002),verge*(.52+.48*age));
 roughness-=.164*abrasion+.098*rubber+.128*joint;
 roughness+=.069*verge;
 if(repairRange<.001)return;

 vec2 weathering=vec2(binder,noise(q*1.38+vec2(6.81,2.7)));
 vec3 stones=rdFacet(q*4.47+weathering*1.27);
 float tooth=(stones.x-.5)*coarse;
 vec2 slope=transpose(turn)*stones.yz*((ON_MAP?.02:.078)*coarse);
 float eroded=smoothstep(.24,.81,binder+.34*tooth);
 // Stagger service cuts by row. Each excavation owns its ragged edge,
 // binder seal, chipped rim and a sometimes narrower second trench.
 vec2 field=(p+vec2(2.176,4.93))/vec2(7.95,9.61);
 field.x+=hash(vec2(floor(field.y),57.));
 vec2 id=floor(field);
 float lottery=hash(id+vec2(53.,84.));
 float infill=0.,seal=0.,rim=0.,fresh=0.;
 if(lottery>.265){
  vec2 local=(fract(field)-.5)*vec2(7.95,9.61);
  local-=vec2(hash(id+4.7)-.5,hash(id+8.3)-.5)*vec2(2.52,3.64);
  bool swapAxes=lottery>.724;
  if(swapAxes)local=local.yx;
  vec2 size=vec2(.45+.91*hash(id+22.),.91+1.37*hash(id+31.));
  vec2 edge=abs(local)-size;
  if(lottery<.49||lottery>.892){
   vec2 stepEdge=abs(local-vec2(size.x*.71,size.y*.43))-vec2(.48*size.x,.43*size.y);
   if(max(stepEdge.x,stepEdge.y)<max(edge.x,edge.y))edge=stepEdge;
  }
  float border=max(edge.x,edge.y)+.071*tooth+.034*(eroded-.5);
  float blur=.008+.54*px;
  infill=(1.-smoothstep(-blur,blur,border))*repairRange;
  seal=rdBand(border,.028+.022*eroded,blur)*repairRange;
  rim=rdBand(border-.076,.026,blur)*repairRange;
  fresh=hash(id+51.);
  vec3 mixColour=mix(vec3(1.29,1.21,1.095),vec3(.473,.493,.527),smoothstep(.04,.89,fresh));
  dye*=mix(vec3(1.),mixColour,infill)*(1.-.475*seal+.205*rim);
  roughness+=infill*(.038-.181*fresh)-.242*seal+.087*rim;
  vec2 edgeNormal=(edge.x>edge.y?vec2(sign(local.x),0.):vec2(0.,sign(local.y)));
  slope+=(swapAxes?edgeNormal.yx:edgeNormal)*(.117*rim-.091*seal);
 }

 // Tensile cracks turn at grain boundaries. Break the main fracture
 // into short runs and let finer branches open only near the main one.
 float fracture=0.,ravelling=0.;
 float fatigued=smoothstep(.43,.77,binder*.58+age*.29+.18*rolled+.21*verge);
 float crackFade=1.-smoothstep(.103,.356,px);
 if(crackFade>.001&&fatigued>.002){
  vec2 displaced=p+vec2(.133,-.108)*tooth;
  vec3 plate=rdFacet(displaced*.735+vec2(19.46,7.91));
  float fault=(plate.x-.484)/max(.28,.735*length(plate.yz));
  float blur=.004+.53*px;
  float open=rdBand(fault,.009+.011*eroded,blur);
  float shoulderChip=rdBand(fault,.049,blur);
  float fan=1.-smoothstep(.036,.42,abs(fault));
  vec3 splinter=rdFacet(turn*displaced*2.38+vec2(.56,14.29));
  float hair=(splinter.x-.52)/max(.52,2.38*length(splinter.yz));
  float branch=rdBand(hair,.009,blur)*fan;
  float worn=fatigued*crackFade*(1.-infill)*(1.-seal);
  fracture=max(open,.82*branch)*worn;
  ravelling=shoulderChip*worn*(.36+.64*eroded);
  dye*=1.-.69*fracture-.186*ravelling+.196*rdBand(abs(fault)-.067,.021,blur)*worn;
  slope+=.22*sign(fault)*plate.yz*ravelling;
 }

 // Embed angular stone in the binder. Increase exposed aggregate on
 // broken edges and suppress it under fresh infill and smooth tar.
 float exposed=(1.+.45*verge+.58*rim+.75*ravelling)*(1.-.48*infill*fresh)*(1.-.64*seal);
 dye*=1.+tooth*((ON_MAP?.13:.393)*exposed);
 if(!ON_MAP&&nearStone>.001){
  vec3 rock=rdStone(p*12.4+vec2(14.2,37.9));
  vec3 flint=rdFacet(q*16.65+vec2(rock.x,stones.x)*.59);
  float height=.41*rock.x+.59*flint.x;
  float pale=smoothstep(.615,.867,height);
  float pit=1.-smoothstep(.11,.375,height);
  float amount=nearStone*exposed;
  dye*=max(.33,1.+amount*(.404*(height-.5)-.225*pit));
  dye+=vec3(.047,.043,.037)*pale*amount;
  slope+=(rock.yz*.107+transpose(turn)*flint.yz*.167)*amount;
  roughness+=nearStone*(.118*pit-.095*pale);
  if(chips>.001){
   vec3 grit=rdFacet(p*47.3+vec2(rock.x,flint.x)*.66);
   float quartz=smoothstep(.668,.89,grit.x);
   float pore=1.-smoothstep(.09,.338,grit.x);
   dye*=max(.38,1.+chips*exposed*(.53*(grit.x-.5)-.26*pore));
   dye+=vec3(.077,.073,.068)*quartz*chips*exposed;
   slope+=grit.yz*(.204*chips);
  }
 }
 // Wet depressions darken first. The renderer adds sheltered rain,
 // ripples and reflections after the mineral and tar response.
 float low=smoothstep(.36,.76,.56*(1.-binder)+.27*age+.24*rolled+.21*verge);
 float damp=rain*repairRange*clamp(.12+.73*low+.44*seal+.41*fracture,0.,1.);
 dye*=1.-damp*.247;
 roughness=clamp(roughness+.087*ravelling-.213*damp,.192,.956);
 slope*=1.-.61*damp-.21*abrasion;
 n=normalize(n+vec3(slope.x,0.,slope.y));
}
)GLSL"
