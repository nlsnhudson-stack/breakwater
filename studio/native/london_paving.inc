R"GLSL(
// London paving. The original footway pieces overlap and are clipped at
// turns. Lay whole courses in world metres, not per piece of geometry.
float pvJoint(float gap,float width,float aa){
 float feather=max(.0006,aa);
 // Convolution of a narrow groove with a pixel footprint. Retain its
 // coverage at grazing angles without producing thick distant gridlines.
 float cover=clamp((width+feather-gap)/max(.0001,2.*feather),0.,1.);
 return min(cover,min(1.,width/feather));
}
bool pvTint(ivec3 c,ivec3 base){
 ivec3 d=c-base;
 return d.x>=-5&&d.x<=4&&d.y==d.x&&d.z==d.x;
}
// Continuous aggregate and its slopes. Do not difference neighbouring
// pixels across a kerb, shadow or another box to estimate relief.
vec3 pvMineral(vec2 p){
 vec2 cell=floor(p),q=fract(p),u=q*q*(3.-2.*q);
 float a=hash(cell),b=hash(cell+vec2(1,0));
 float c=hash(cell+vec2(0,1)),d=hash(cell+1.);
 float lo=mix(a,b,u.x),hi=mix(c,d,u.x);
 return vec3(mix(lo,hi,u.y),6.*q*(1.-q)*vec2(mix(b-a,d-c,u.y),hi-lo));
}
void londonPaving(inout vec3 dye,inout vec3 n,inout float roughness,int material,float footprint,float dist){
 if(fixtureGrid.w<.5||world.y<-.012||world.y>.405||dist>176.||(code&0x0300fa00u)!=0u)return;
 if(material!=0&&material!=2&&material!=3&&material!=7)return;
 uvec3 ink=uvec3(round(255.*colour));
 uint key=(ink.r<<16)|(ink.g<<8)|ink.b;
 bool top=normalV.y>.94&&sizing.w==1.;
 bool kerb=material==0&&(key==0xd2cbbbu||key==0xd0c8bbu||key==0xcfc9b9u||key==0xcac1aeu||key==0xd1c9b8u);
 if(!top&&(!kerb||abs(normalV.y)>.04))return;
 vec2 halfSize=sizing.yx;
 if(!top)halfSize=sizing.w==0.?sizing.zy:sizing.xz;
 float narrow=min(halfSize.x,halfSize.y),span=max(halfSize.x,halfSize.y);
 // Courts::parking is a plain material-7 wearing course, laid one bay
 // at a time. Its white lines and the painted ends are separate rows.
 bool bay=material==7&&key==0x505655u&&abs(narrow-1.3575)<.015&&abs(span-3.115)<.02;
 bool strip=material==0&&key==0xb8afa1u&&abs(narrow-.27)<.009&&span>1.37;
 bool drive=material==3&&(key==0x9b7660u||key==0x898478u||key==0x8f8270u)
         &&(abs(halfSize.x-1.659)<.02||abs(halfSize.y-1.659)<.02)&&sizing.z<.034;
 bool turn=material==2&&key==0x5b6160u&&abs(narrow-2.5605)<.02;
 bool stand=material==2&&key==0x929b9cu&&abs(sizing.z-.0225)<.002&&narrow>3.;
 if(material!=0&&!bay&&!drive&&!turn&&!stand)return;
 bool quay=material==0&&abs(sizing.z-.055)<.001&&abs(halfSize.x-2.)<.01&&
  (pvTint(ivec3(ink),ivec3(163,151,129))||pvTint(ivec3(ink),ivec3(131,134,135))||
   pvTint(ivec3(ink),ivec3(180,173,159)));
 bool blister=key==0xd6a366u||key==0xe7b674u;
 bool tactile=blister||key==0xab5347u||key==0xe0c184u||key==0xb35b48u||
              key==0xdac098u||key==0xd8b780u;
 bool flags=key==0xbdb7a9u||key==0xbdb7aau||key==0xafa99au||key==0xb9b4a9u||
            key==0xb9b1a6u||key==0xbcb3a6u||key==0xb4ab9eu||key==0xb7b1a1u||
            key==0xbabab0u||key==0xaea99fu||key==0xb5aca2u;
 bool pavers=drive||key==0xb4a48fu||key==0xbdaa8bu||key==0xa89479u||key==0xbcae98u||
             key==0xb9ab98u||key==0xc1b5a2u||key==0xb8b1a3u;
 bool yard=quay||stand||key==0xb8b4abu||key==0xb8afa3u||key==0xb3aea2u||
           key==0xb8b5aeu||key==0xb6b0a8u;
 bool estate=key==0xbab0a3u||key==0xb3a596u||key==0xb5ac9cu||key==0xb5ad9eu||
             key==0xbcb9aeu||key==0xb0aaa0u||key==0xbab4a7u||key==0xaaa798u||
             key==0xb4ae9fu||key==0xb7ad9eu;
 if(!(kerb||tactile||flags||pavers||estate||yard||bay||strip||turn))return;
 // Shared palette: exclude house slabs and the thick internal stone floors.
 if((estate||yard)&&world.y>.245&&sizing.z>.12)return;
 if(!kerb&&!tactile&&!strip&&((narrow<.14&&key!=0xbdb7a9u)||sizing.z<.012))return;
 if((code&1024u)!=0u&&abs(world.y-.204)<.0015)return;
 float range=1.-smoothstep(76.,176.,dist);
 float px=max(.00065,footprint);
 float aa=.47*px;
 float nearGrain=range*(1.-smoothstep(.009,.038,px));
 float middle=range*(1.-smoothstep(.047,.216,px));
 vec2 p=world.xz;
 bool longitudinal=kerb?halfSize.y>halfSize.x:key==0xafa99au||key==0xb5ad9eu||key==0xb4ab9eu;
 vec2 uv=longitudinal?p.yx:p;
 vec3 tangent=longitudinal?vec3(0,0,1):vec3(1,0,0);
 vec3 across=top?(longitudinal?vec3(1,0,0):vec3(0,0,1)):vec3(0,1,0);
 if(!top)uv.y=world.y;
 bool square=key==0xbdb7aau||key==0xb3a596u||key==0xbcb9aeu;
 bool tar=bay||turn;
 vec2 pitch=kerb?vec2(.915,1.):tactile?vec2(.4):pavers?vec2(.225,.1125):
            yard?vec2(4.,3.65):square?vec2(.6):estate?vec2(1.13,.762):vec2(.9144,.6096);
 vec2 unit=uv/pitch;
 if(!kerb&&!square&&!tactile&&!yard)unit.x+=.5*mod(floor(unit.y),2.);
 if(kerb)unit.y=.5;
 if(quay)unit=(world.xz-anchor.xz)/(2.*halfSize)+.5;
 vec2 tile=floor(unit),st=fract(unit)-.5;
 if(quay){tile=floor(anchor.xz);pitch=2.*halfSize;}
 vec2 edge=(.5-abs(st))*pitch;
 float gap=min(edge.x,edge.y);
 float resolved=tar?0.:range*(1.-smoothstep(.13,.72,px/min(pitch.x,pitch.y)));
 float seed=hash(tile+vec2(62.,37.))-.5;
 float warm=hash(tile+vec2(14.,97.))-.5;
 const mat2 rot=mat2(.8,.6,-.6,.8);
 vec2 s=rot*uv;
 float bed=noise(s*.138+vec2(31.2,3.9));
 float stain=noise(s*.83+bed);
 float fleck=noise(s*4.37+vec2(14.6,3.22));
 float grime=smoothstep(.39,.803,.47*bed+.36*stain+.17*fleck+.095*seed*resolved);
 // On worn flags the mortar has opened up unevenly. The dark recess,
 // chalky rolled edge and discoloured margin are separate bands.
 float width=kerb?.009:pavers?.0044:yard?.011:.0076;
 width*=.83+.5*fleck+.21*grime;
 float groove=resolved*pvJoint(gap,width,aa);
 float bevel=kerb?.032:pavers?.011:yard?.043:.021;
 float lip=resolved*pvJoint(abs(gap-width-.36*bevel),.45*bevel,aa);
 float dirt=resolved*(1.-smoothstep(width,.018+bevel+aa,gap));
 float wet=weatherState.z*clamp(.12+.63*grime+.25*dirt,0.,1.);
 float value=1.+range*((bed-.5)*.296+.17*(stain-.5)-.255*grime-.069);
 value+=middle*(fleck-.5)*.145;
 value+=resolved*seed*(tactile?.127:pavers?.48:yard?.19:.36);
 dye*=vec3(value)+resolved*warm*vec3(.108,.023,-.105);
 if(pavers&&!drive)dye*=vec3(1.024,.932,.838);
 if(kerb)dye*=vec3(.854,.89,.962);
 dye*=1.-.65*groove+.147*lip-.225*dirt*(.46+grime)-.19*wet;
 dye=mix(dye,vec3(.045,.057,.024),.48*dirt*smoothstep(.57,.94,grime)*stain);
 vec2 bump=sign(st)*(1.-smoothstep(vec2(width*.36),vec2(width+bevel+aa),edge));
 bump*=resolved*(kerb?.76:.54)*min(1.,bevel/max(.001,aa));
 float sheen=0.;
 if(top){
  n=normalV;
  if(kerb){
   float offset=dot(world-anchor,across);
   float rim=1.-smoothstep(.0,.038+aa,narrow-abs(offset));
   bump.y+=sign(offset)*rim*.91*middle;
   dye*=1.-.138*rim*range;
  }
 }else{
  float salt=1.-smoothstep(.0,.187,world.y-.12);
  dye*=1.-range*(.153+salt*(.23+.31*stain));
 }
 if(tar||yard||strip||drive){
  // Only the real parking rows have a meaningful per-bay origin. On
  // larger yards, sweep paired tracks across multiple expansion slabs.
  vec2 track=halfSize.x<halfSize.y?plane.yx:plane.xy;
  if(turn)track=plane.xy;
  if(yard){
   track=rot*p;
   track.x=mod(track.x+1.73+.92*bed,7.31)-3.655;
  }
  float curve=(stain-.5)*.094+(bed-.5)*.108;
  float lane=strip?abs(track.x+curve):abs(abs(track.x+curve)-.782);
  float mark=1.-smoothstep(.063,.174+aa,lane);
  float path=1.-smoothstep(.092,.383+aa,lane);
  float traffic=smoothstep(.16,.71,.53*stain+.27*bed+.2*fleck);
  sheen=middle*path*(.33+.67*traffic);
  float rubber=(.153*path+.38*mark)*(.353+.647*traffic);
  if(yard||turn)rubber*=smoothstep(.31,.635,bed);
  if(drive)rubber*=.38;
  float oil=0.;
  if(bay){
   float shift=hash(floor(anchor.xz))-.5;
   vec2 drips=track-vec2(shift*.58,1.235+shift);
   oil=(1.-smoothstep(.166,.432+aa,length(drips*vec2(.85,1.16))+.237*(fleck-.5)));
   oil*=.19+.79*stain;
  }
  if(yard)oil=.69*smoothstep(.679,.9,stain*.67+fleck*.33);
  dye*=1.-middle*(rubber+.444*oil);
  sheen+=oil*middle;
  if(strip)dye*=vec3(.901,.886,.855);
 }
 float grain=0.;
 if(middle>.002){
  vec3 grit=pvMineral(s*12.67+13.77);
  float gritMask=range*(1.-smoothstep(.034,.136,px));
  float rock=kerb?1.42:tar?1.18:pavers?.79:.96;
  grain=(grit.x-.5)*.344*rock*gritMask;
  bump+=transpose(rot)*grit.yz*(.106*rock*gritMask);
  if(nearGrain>.002){
   vec3 quartz=pvMineral(uv*46.27+21.1);
   float mica=smoothstep(.737,.93,quartz.x);
   float pores=1.-smoothstep(.064,.236,quartz.x);
   grain+=((quartz.x-.5)*.273+.236*mica-.318*pores)*rock*nearGrain;
   bump+=quartz.yz*(.128*rock*nearGrain);
  }
  if(blister){
   vec2 dome=(fract(uv/.067)-.5)*.067;
   float radius=length(dome);
   float ring=pvJoint(abs(radius-.0105),.004,aa)*nearGrain;
   bump+=dome/max(.002,radius)*ring*.49;
   dye*=1.+.112*pvJoint(radius,.011,aa)*nearGrain-.163*ring;
  }else if(!kerb&&!pavers&&!tactile&&!tar&&!strip&&abs(seed)>.407){
   // A broken corner, with an irregular edge trailing into the bed.
   vec2 corner=(.5-st*vec2(sign(warm),sign(seed)))*pitch;
   float fault=corner.x*(.61+.51*stain)+corner.y-.206-.287*abs(warm)
             +.053*(grit.x-.5)+.078*(fleck-.5);
   float scar=pvJoint(abs(fault),.0038,aa)*middle*resolved;
   dye*=1.-.605*scar;
   bump+=sign(fault)*vec2(.196,.163)*scar;
  }
 }
 dye*=max(.41,1.+grain);
 float finish=.79+.125*seed*resolved+.13*dirt+.215*grain-.193*wet-.19*sheen;
 roughness=mix(roughness,clamp(finish,.345,.978),range);
 n=normalize(n+tangent*bump.x+across*bump.y);
}
)GLSL"
