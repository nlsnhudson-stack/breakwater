R"GLSL(
// Original London pavement rows overlap at turns. Lay the flags in world
// metres so the ends of the source boxes never become artificial joints.
float pvJoint(float gap,float width,float aa){
 return (1.-smoothstep(max(.0,width-aa),width+aa,gap))*min(1.,1.54*width/aa);
}
void londonPaving(inout vec3 dye,inout vec3 n,inout float roughness,int material,float footprint,float dist){
 if(material!=0||world.y<-.012||world.y>.405||dist>176.||(code&0x0300fa00u)!=0u)return;
 uvec3 ink=uvec3(round(255.*colour));
 uint key=(ink.r<<16)|(ink.g<<8)|ink.b;
 bool top=normalV.y>.94&&sizing.w==1.;
 bool kerb=key==0xd2cbbbu||key==0xd0c8bbu||key==0xcfc9b9u||key==0xcac1aeu||key==0xd1c9b8u;
 if(!top&&(!kerb||abs(normalV.y)>.04))return;
 bool original=(code&1024u)!=0u;
 // Existing crossing blisters have their own geometry. The older amber
 // patches and their shallow raised bands receive inset dome normals.
 bool blister=key==0xd6a366u||key==0xe7b674u;
 bool tactile=blister||key==0xab5347u||key==0xe0c184u||key==0xb35b48u||
              key==0xdac098u||key==0xd8b780u;
 bool flags=key==0xbdb7a9u||key==0xbdb7aau||key==0xafa99au||key==0xb9b4a9u||
            key==0xb9b1a6u||key==0xbcb3a6u||key==0xb4ab9eu||key==0xb7b1a1u;
 bool pavers=key==0xb4a48fu||key==0xbdaa8bu||key==0xa89479u||key==0xbcae98u||
             key==0xb9ab98u||key==0xc1b5a2u||key==0xb8b1a3u;
 bool estate=key==0xbab0a3u||key==0xb3a596u||key==0xb5ac9cu||key==0xb5ad9eu||
             key==0xbcb9aeu||key==0xb8b4abu||key==0xb3aea2u||key==0xb8b5aeu||
             key==0xb6b0a8u||key==0xb0aaa0u||key==0xbab4a7u||key==0xaaa798u||
             key==0xb4ae9fu||key==0xb7ad9eu;
 if(!(kerb||tactile||flags||pavers||estate))return;
 // The pale court paints also occur on thick indoor foundation floors.
 if(estate&&!original&&world.y>.245&&sizing.z>.12)return;
 vec2 halfSize=sizing.yx;
 if(!top)halfSize=sizing.w==0.?sizing.zy:sizing.xz;
 if(!kerb&&!tactile&&(min(halfSize.x,halfSize.y)<.14||sizing.z<.015))return;
 // The lowered old strips under a new entrance are continuous concrete.
 if(original&&abs(world.y-.204)<.0015)return;
 float range=1.-smoothstep(72.,176.,dist);
 float aa=max(.0008,.55*footprint);
 float closeUp=(1.-smoothstep(.012,.063,footprint))*range;
 vec2 p=world.xz;
 bool longitudinal=kerb?halfSize.y>halfSize.x:key==0xafa99au||key==0xb5ad9eu||key==0xb4ab9eu;
 vec2 uv=longitudinal?p.yx:p;
 vec3 tangent=longitudinal?vec3(0,0,1):vec3(1,0,0);
 vec3 across=top?(longitudinal?vec3(1,0,0):vec3(0,0,1)):vec3(0,1,0);
 if(!top)uv.y=world.y;
 bool square=key==0xbdb7aau||key==0xb3a596u||key==0xbcb9aeu;
 vec2 pitch=kerb?vec2(.915,1.):tactile?vec2(.40):pavers?vec2(.215,.108):
            square?vec2(.60):estate?vec2(1.20,.80):vec2(.9144,.6096);
 vec2 unit=uv/pitch;
 if(!kerb&&!square&&!tactile)unit.x+=.5*mod(floor(unit.y),2.);
 if(kerb)unit.y=.5;
 vec2 tile=floor(unit),st=fract(unit)-.5;
 vec2 edge=(.5-abs(st))*pitch;
 float gap=min(edge.x,edge.y);
 float resolved=range*(1.-smoothstep(.12,.72,footprint/pitch.y));
 float seed=hash(tile+vec2(62.,37.))-.5;
 float warm=hash(tile+vec2(14.,97.))-.5;
 float bed=noise(p*.074+vec2(31.2,3.9));
 float stain=noise(p*.71+bed);
 float weather=smoothstep(.45,.84,bed*.49+stain*.51+.086*seed);
 float width=kerb?.0058:pavers?.0028:.0044;
 float joint=resolved*pvJoint(gap,width,aa);
 float lip=closeUp*(1.-smoothstep(.002,kerb?.021:.013,gap));
 float polish=resolved*(.5+seed);
 float grime=weather*(.6+.4*polish);
 float wet=weatherState.z*clamp(.17+.6*grime+.23*joint,0.,1.);
 float value=1.+range*((bed-.5)*.22+.13*(stain-.5)-.22*grime);
 value+=resolved*seed*(tactile?.095:pavers?.31:estate?.125:.23);
 dye*=vec3(value)+resolved*warm*vec3(.075,.012,-.081);
 if(pavers)dye*=vec3(1.035,.956,.889);
 if(kerb)dye*=vec3(.923,.956,1.);
 // Recessed joints carry darker grit, softened arrises and damp residue.
 dye*=1.-joint*(.49+.18*grime)+.092*lip-.19*wet;
 dye=mix(dye,vec3(.079,.101,.046),joint*weather*.42);
 roughness=mix(roughness,clamp(.786+.099*seed+.12*joint-.104*polish-.16*wet,.44,.965),range);
 vec2 bump=sign(st)*(1.-smoothstep(vec2(.0016),vec2(kerb?.021:.012),edge))*closeUp;
 bump*=kerb?.52:.34;
 if(top){
  // Coping has a rounded outer arris only along its length. The broad
  // flagstone faces stay level across the renderer's original box ends.
  n=normalV;
  if(kerb){
   float offset=dot(world-anchor,across);
   float rim=1.-smoothstep(.0,.022+aa,min(halfSize.x,halfSize.y)-abs(offset));
   bump.y+=sign(offset)*rim*.76*closeUp;
   dye*=1.-.089*rim*range;
  }
 }
 if(closeUp>.001){
  float sand=noise(uv*22.7+stain);
  float quartz=hash(floor(uv*vec2(124.,108.)));
  float grain=(sand-.5)*.228+(quartz-.5)*.264;
  float rock=kerb?1.34:.82;
  dye*=1.+grain*rock*closeUp;
  bump+=vec2(sand-.5,quartz-.5)*(.155*rock*closeUp);
  roughness=clamp(roughness+grain*.24*closeUp,.38,.98);
  if(blister){
   vec2 dome=(fract(uv/.067)-.5)*.067;
   float radius=length(dome);
   float ring=pvJoint(abs(radius-.0105),.004,aa)*closeUp;
   bump+=dome/max(.002,radius)*ring*.49;
   dye*=1.+(.112*pvJoint(radius,.011,aa)-.163*ring)*closeUp;
  }else if(!kerb&&!pavers&&!tactile&&seed>.34){
   float scar=st.x*.55+st.y+.076*(sand-.5)+.056*(stain-.5)+.14;
   float crack=pvJoint(abs(scar)*pitch.y,.0019,aa)*closeUp;
   dye*=1.-crack*.48;
   bump.y+=.103*sign(scar)*crack;
  }
 }
 n=normalize(n+tangent*bump.x+across*bump.y);
}
)GLSL"
