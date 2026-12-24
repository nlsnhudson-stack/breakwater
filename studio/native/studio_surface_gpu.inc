static void uploadSurfaces(){
 using namespace StudioSurface;
 static U buffer;
 constexpr U storage=0x90d2;
 if(!buffer)GenBuffers(1,&buffer);
 BindBuffer(storage,buffer);
 BufferData(storage,(count?count:1)*sizeof(Entry),rows,STREAM);
 BindBufferBase(storage,5,buffer);
 glazing=false;
 for(U i=0;i<count;i++)if(rows[i].kind==5)glazing=true;
}
// std430 layout mirrors surface-pack.mjs. The empty palette is one zero row.
constexpr char workshopFS[]=R"WORK(
struct Coating {vec4 tint;vec4 detail;vec4 joint;};
layout(std430,binding=5) readonly buffer StudioCoatings {Coating finishes[];};
int coatingIndex(uint ink){
 uint id=(ink&0xffffffu)-0x01f000u;
 if(id>=uint(finishes.length()))return -1;
 return finishes[id].tint.w>0.?int(id):-1;
}
int coatingIndex(vec3 tint){
 uvec3 c=uvec3(tint*255.+.5);
 return coatingIndex((c.x<<16)|(c.y<<8)|c.z);
}
float studioLine(float gap,float halfWidth,float pixel){
 return (1.-smoothstep(max(0.,halfWidth-.5*pixel),halfWidth+.5*pixel,gap))
       *min(1.,(2.*halfWidth)/pixel);
}
void studioFinish(int index,vec3 p,vec3 normalAxis,inout vec3 n,inout vec3 dye,inout float rough,
                  inout float metal,inout float alpha,inout float gloss){
 Coating coat=finishes[index];
 int kind=int(coat.tint.w);
 vec4 a=coat.detail;
 dye=linearPaint(coat.tint.rgb);
 metal=0.;rough=.78;
 if(kind==5){
  rough=.08+.3*(1.-a.y);alpha=1.-a.x;gloss=a.y;
  return;
 }
 vec3 face=abs(normalAxis);
 vec2 q=face.y>max(face.x,face.z)?p.xz:(face.x>face.z?p.zy:p.xy);
 float pixel=max(.00015,max(fwidth(q.x),fwidth(q.y)));
 float fine=1.-smoothstep(.004,.045,pixel);
 float fleck=noise(q*113.)-.5;
 float patchy=.54*noise(q*1.6)+.31*noise(q*6.2)+.15*noise(q*23.);
 float runs=noise(q*vec2(15.,1.8));
 if(kind==1){
  vec2 pitch=a.yz+a.x;
  vec2 tile=q/pitch;
  tile.x+=.5*mod(floor(tile.y),2.);
  vec2 gap=(.5-abs(fract(tile)-.5))*pitch;
  float joint=studioLine(min(gap.x,gap.y)+fleck*.002*fine,a.x*.5,pixel);
  float band=1.-smoothstep(pitch.y*.32,pitch.y,pixel);
  joint=mix(1.-a.y*a.z/(pitch.x*pitch.y),joint,band);
  float seed=hash(floor(tile)),fired=hash(floor(tile)+71.7);
  float grit=noise(q*vec2(27.,49.))-.5;
  // Rounded clay edges catch the same moving sun as native street masonry.
  vec2 lip=sign(fract(tile)-.5)*(1.-smoothstep(vec2(a.x*.5),vec2(a.x*.5+.008),gap));
  vec3 horizontal=face.x>max(face.y,face.z)?vec3(0,0,1):vec3(1,0,0);
  vec3 vertical=face.y>max(face.x,face.z)?vec3(0,0,1):vec3(0,1,0);
  float slope=band*fine*(1.-joint)*.46;
  n=normalize(n+slope*(horizontal*(lip.x+.11*fleck)+vertical*(lip.y+.27*grit)));
  float burnt=smoothstep(.89,.99,fired)*(.17+.35*a.w);
  dye*=1.+((seed-.5)*.47-burnt)*band+.22*fleck*fine;
  dye*=1.+vec3(.18,.04,-.12)*(fired-.5)*band;
  dye*=1.+fine*(.24*grit+.22*lip.y-.08*abs(lip.x));
  dye=mix(dye,linearPaint(coat.joint.rgb)*(.63+.23*grit*fine+.10*seed),joint);
  float damp=1.-smoothstep(.04,.52+.48*runs,p.y-coat.joint.w);
  dye*=1.-a.w*(.12+.48*smoothstep(.36,.79,patchy*.75+runs*.25)+.28*damp);
  dye+=vec3(.13,.112,.094)*a.w*smoothstep(.55,.85,runs)*patchy;
  rough=.8+.13*joint+.10*(seed-.5);
 }else if(kind==2){
  float pores=smoothstep(.72,.88,fleck+.5)*fine;
  dye*=1.+a.z*((patchy-.5)*.82+fleck*.54*fine-.5*pores);
  dye*=1.-a.x*(.12+.65*smoothstep(.41,.78,patchy*.7+runs*.3));
  vec2 warped=q*1.8+vec2(.28*noise(q*3.7),.27*noise(q*5.2))+fleck*.035;
  float crack=abs(noise(warped)-.52);
  float edge=studioLine(crack,.001+.009*a.y,pixel*2.);
  dye*=1.-edge*smoothstep(.0,.18,a.y)*smoothstep(.75-.68*a.y,.94-.68*a.y,patchy)*.91;
  rough=.91;
 }else if(kind==4){
  float board=floor(q.y/a.y);
  float seam=studioLine((.5-abs(fract(q.y/a.y)-.5))*a.y,.0018,pixel);
  float seed=hash(vec2(board,23.));
  float flow=q.y+.016*noise(q*vec2(1.7,5.))+.015*seed;
  float fibre=noise(vec2(q.x*2.7,flow*112.));
  float ring=sin(380.*flow+3.*fibre);
  dye*=.86+.26*seed+a.x*((fibre-.5)*.85+.14*ring)*fine;
  dye=mix(dye,vec3(dot(dye,vec3(.3,.59,.11)))*.79+.07,a.z*(.61+.38*runs));
  dye*=1.-.72*seam;
  rough=.46+.41*a.z;
 }else{
  bool hull=kind==6;
  float rust=hull?a.y:a.x;
  if(hull){
   vec2 panel=q/vec2(3.6,1.25);
   panel.x+=.5*mod(floor(panel.y),2.);
   vec2 dist=(.5-abs(fract(panel)-.5))*vec2(3.6,1.25);
   float gap=min(dist.x,dist.y);
   float line=studioLine(gap,.014,pixel);
   float bead=studioLine(gap,.005,pixel);
   dye*=1.+a.x*(bead*.92-line*.54);
   dye+=vec3(.09)*bead*a.x;
   patchy+=.23*a.x*exp(-12.*gap);
   float water=abs(p.y-coat.joint.w-a.w+.095*(runs-.5));
   float stain=a.z*exp(-water*2.8)*(.67+.33*runs);
   dye=mix(dye,vec3(.058,.074,.039),stain*.92);
   dye+=vec3(.14,.119,.079)*stain*exp(-water*16.);
   metal=.26;rough=.48;
  }else{
   vec3 steel=vec3(.33,.36,.38)*(.90+.2*runs);
   dye=mix(steel,dye,a.z);
   float scratch=noise(vec2(q.x*3.,(q.y+q.x*.19)*235.));
   float mark=a.y*smoothstep(.60,.86,scratch)*fine;
   dye=mix(dye,vec3(.62,.63,.62),mark);
   metal=mix(.88,.09,a.z)*(1.-.4*mark);rough=.85-.69*a.w;
  }
  float bloom=(.78*patchy+.22*runs+.12*fleck*fine);
  float oxide=smoothstep(.87-.66*rust,1.01-.66*rust,bloom)*smoothstep(0.,.15,rust);
  dye=mix(dye,mix(vec3(.095,.021,.008),vec3(.49,.139,.033),runs),oxide);
  metal*=1.-oxide;rough=mix(rough,.93,oxide);
 }
}
)WORK";
