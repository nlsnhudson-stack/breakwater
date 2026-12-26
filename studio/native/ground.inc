R"GLSL(
#ifdef ROOF_AT
// The land itself: turf made of separate blades, broken soil, loose stones.
// Every layer fades to its own average before it gets smaller than a pixel.
float gHold(float size,float px){return 1.-smoothstep(size*.22,size*.95,px);}
// One layer of short blades. Returns how brightly this blade catches the light
// and how high it stands, with its lean.
vec4 gBlades(vec2 p,float angle,float scale){
 float s=sin(angle),c=cos(angle);p=mat2(c,s,-s,c)*p*vec2(scale,scale*.31);
 float column=floor(p.x);p.y+=hash(vec2(column,scale))*7.;
 vec2 id=vec2(column,floor(p.y)),f=fract(p)-.5;
 float a=hash(id+3.1),b=hash(id+17.7);
 float bend=(a-.5)*1.1*(f.y+.5)*(f.y+.5)+(b-.5)*.42;
 float width=mix(.34,.07,f.y+.5);
 float blade=1.-smoothstep(width*.55,width+.10,abs(f.x-bend*.5));
 float lean=(f.x-bend*.5)*2.2;
 return vec4(blade*(.55+.45*a),blade*(.35+.65*(f.y+.5)),vec2(c,s)*lean*blade);
}
void gTurf(vec2 p,float px,float dist,vec3 soil,inout vec3 dye,inout vec3 n,inout float roughness){
 float mown=1.-smoothstep(.003,.012,abs(soil.g-soil.r-.121)); // playing fields keep even
 float wide=noise(p*.011+3.7),broad=noise(p*.047),patchy=noise(p*.21+broad*1.7),clump=noise(p*.93+patchy);
 float tuft=mix(.5,noise(p*3.7+clump*1.3),gHold(.30,px));
 // Dry, lush, clover and mossy ground run into each other.
 float dry=smoothstep(.42,.86,.50*broad+.32*wide+.24*patchy);
 float lush=smoothstep(.50,.82,.55*noise(p*.083+21.)+.45*patchy);
 vec3 grass=mix(vec3(.118,.196,.046),vec3(.235,.285,.092),dry);
 grass=mix(grass,vec3(.080,.170,.040),.62*lush*(1.-dry));
 grass*=.80+.22*clump+.24*tuft;
 grass*=mix(vec3(1.),vec3(1.07,1.03,.86),patchy*.6);
 // Trodden and bare places show the earth.
 float bare=smoothstep(.735,.86,.55*noise(p*.36+41.)+.30*clump+.18*tuft)*(1.-.8*lush);
 float near=gHold(.034,px),hidden=1.-near;
 vec2 slope=vec2(0.);float high=.5,shine=.5;
 if(near>.01){
  float warp=.9*(patchy+clump);
  vec4 a=gBlades(p,.35+warp,29.),b=gBlades(p+vec2(.41,.17),1.63-warp,36.),c=gBlades(p+vec2(.13,.71),2.71+.5*warp,43.);
  vec4 top=a;if(b.y>top.y)top=b;if(c.y>top.y)top=c;
  high=mix(.5,top.y,near);shine=mix(.5,top.x,near);slope=top.zw*near;
  float under=1.-smoothstep(.0,.26,top.y);
  grass*=mix(1.,.44+.86*shine+.20*high,near);
  grass=mix(grass,vec3(.075,.072,.036),near*under*.62);
  // The odd yellowed blade, daisy and clover leaf.
  float straw=step(.88,hash(floor(p*21.)+5.))*near;grass=mix(grass,vec3(.33,.30,.135)*(.6+.6*shine),straw*.55);
  if(px<.012){
   vec2 cell=floor(p*2.3),at=(fract(p*2.3)-.5-.7*(vec2(hash(cell+1.),hash(cell+2.))-.5))/2.3;
   float r=length(at),turn=atan(at.y,at.x),pick=hash(cell+9.);
   if(pick>.80-.20*lush&&dry<.7){float petal=.0125*(.80+.20*cos(turn*11.));
    float flower=1.-smoothstep(petal-px*.4,petal+px*.4+.001,r),eye0=1.-smoothstep(.0035,.0052,r);bool gold=pick>.965;
    grass=mix(grass,gold?vec3(.80,.56,.03):vec3(.78,.77,.72),flower);if(!gold)grass=mix(grass,vec3(.72,.47,.04),eye0);}
  }
 }
 if(bare>.001){vec3 clod=rdFacet(p*8.7+clump);vec3 earth=mix(vec3(.152,.112,.072),vec3(.215,.168,.112),clump)*(.78+.44*mix(.5,clod.x,gHold(.11,px)));
  float cover=bare*mix(.52,.72*(1.-.55*high)+.25,near);grass=mix(grass,earth,cover);slope=mix(slope,clod.yz*.35*gHold(.11,px),cover);}
 // Two passes of the mower.
 if(mown>.5)grass*=1.+.10*sin(p.x*.63)*gHold(3.,px)*smoothstep(-.2,.2,sin(p.x*.63+.4));
 // Seen from afar, turf shows more of its thatch and less of its green.
 grass=mix(grass,vec3(dot(grass,vec3(.3,.6,.1)))*vec3(1.08,1.02,.74),.30*hidden)*mix(1.,.80,hidden);
 grass*=1.+hidden*(.34*(noise(p*.026+11.)-.5)+.22*(patchy-.5));
 dye=grass;
 vec3 swell=rdStone(p*1.7);slope+=swell.yz*.055*gHold(.6,px);
 n=normalize(n+vec3(slope.x,0.,slope.y)*.52);
 roughness=mix(.90,.62+.20*(1.-shine),near);
}
// Ploughed and sown land, and any bare earth.
void gSoil(vec2 p,float px,vec3 soil,inout vec3 dye,inout vec3 n,inout float roughness){
 float wide=noise(p*.013+9.1),broad=noise(p*.061),wash=noise(p*.44+broad);
 vec3 lump=rdFacet(p*3.3+wash*1.4),clod=rdFacet(p*8.9+lump.x),crumb=rdFacet(p*27.+clod.x);
 float a=gHold(.30,px),b=gHold(.11,px),c=gHold(.037,px);
 float h=.5+(.42*(lump.x-.5)*a+.38*(clod.x-.5)*b+.30*(crumb.x-.5)*c);
 // Damp hollows, chalky rises.
 dye*=mix(vec3(.74,.70,.66),vec3(1.24,1.20,1.13),smoothstep(.22,.80,.45*wide+.40*broad+.22*wash));
 dye*=.44+1.12*smoothstep(.12,.86,h);
 float stone=step(.93,hash(floor(p*11.)+4.))*b;vec2 f=(fract(p*11.)-.5)*vec2(1.,1.35);
 dye=mix(dye,vec3(.42,.39,.33)*(.7+.5*crumb.x),stone*(1.-smoothstep(.17,.27,length(f))));
 vec2 q=mat2(.8,.6,-.6,.8)*p*vec2(6.,37.);float wisp=step(.955,hash(floor(q)+8.))*(1.-smoothstep(.2,.42,abs(fract(q.y)-.5)))*c;
 dye=mix(dye,vec3(.50,.41,.22),wisp*.8);
 vec2 slope=lump.yz*.30*a+clod.yz*.30*b+crumb.yz*.22*c;
 n=normalize(n+vec3(slope.x,0.,slope.y));roughness=.94-.10*(1.-wash);
}
// Chippings rolled into tar or clay: the stone (a chance number), how far into the
// gap beside it, and which way its face leans.
vec4 gChips(vec2 q){
 vec2 i=floor(q),f=fract(q);float near=9.,second=9.;vec2 way=vec2(0.),id=i;
 for(int y=-1;y<2;y++)for(int x=-1;x<2;x++){vec2 g=vec2(x,y),o=vec2(hash(i+g),hash(i+g+31.7)),d=g+o-f;float r=dot(d,d);if(r<near){second=near;near=r;way=d;id=i+g;}else if(r<second)second=r;}
 return vec4(hash(id+2.),1.-smoothstep(.03,.30,sqrt(second)-sqrt(near)),way);
}
// Loose stone: every pebble has its own colour and catches its own light.
void gGravel(vec2 p,float px,inout vec3 dye,inout vec3 n,inout float roughness){
 float broad=noise(p*.17),tracks=noise(p*.9+broad);dye*=.84+.20*broad+.14*tracks;
 vec2 slope=vec2(0.);
 for(int k=0;k<2;k++){
  float scale=k==0?21.:47.,hold=gHold(1./scale,px);if(hold<.01)continue;
  vec2 q=p*scale+float(k)*7.3,i=floor(q),f=fract(q);float near=9.,second=9.;vec2 way=vec2(0.),id=i;
  for(int y=-1;y<2;y++)for(int x=-1;x<2;x++){vec2 g=vec2(x,y),o=vec2(hash(i+g),hash(i+g+31.7)),d=g+o-f;float r=dot(d,d);if(r<near){second=near;near=r;way=d;id=i+g;}else if(r<second)second=r;}
  float gap=smoothstep(.02,.22,sqrt(second)-sqrt(near)),tone=hash(id+2.);
  vec3 stone=mix(vec3(.80,.76,.70),tone>.6?vec3(1.22,1.13,.97):vec3(.96,.99,1.05),hash(id+11.));
  dye*=mix(vec3(1.),stone*(.38+.70*gap)*(.86+.28*tone),hold*(k==0?1.:.6));
  slope-=way*gap*.9*hold;
 }
 n=normalize(n+vec3(slope.x,0.,slope.y));roughness=.86;
}
// Furrows run the way the plough went: along the field's longest side.
void gFurrows(vec2 p,float px,int way,inout vec3 dye,inout vec3 n){
 float t=float(way)*.09817477,c=cos(t),s=sin(t);vec2 over=vec2(-s,c);
 float across=dot(p,over),down=dot(p,vec2(c,s));
 across+=.05*(noise(vec2(down*.7,floor(across/.76)))-.5);
 float hold=gHold(.76,px),w=6.2831853/.76,wave=sin(across*w);
 // Eight furrows to a pass, then a deeper one.
 float pass=1.-smoothstep(.0,.5,abs(fract(across/6.08)-.5)*6.08);
 dye*=1.+hold*(.34*wave-.20*pass)+.05*(hash(vec2(floor(across/6.08),7.))-.5);
 dye=mix(dye,dye*vec3(1.16,1.11,1.02),hold*smoothstep(.5,1.,wave)*.5);
 float slope=-cos(across*w)*.62*hold;n=normalize(n+vec3(over.x*slope,0.,over.y*slope));
}
// Footways. Old York stone, concrete flags, small brick blocks or plain
// tarmac, depending on whose part of town it is and when it was last dug up.
void gPaving(vec2 p,float px,float dist,vec3 paint,inout vec3 dye,inout vec3 n,inout float roughness){
 bool yard=paint.b<.56,path=!yard&&paint.b<.61; // concrete yards; paths across the grass
 float district=noise(p*.0061+2.3),broad=noise(p*.07),trodden=noise(p*.31)*.6+noise(p*1.7)*.4;
 float grit=mix(.5,noise(p*61.),gHold(.017,px)),sand=mix(.5,noise(p*17.),gHold(.06,px));
 vec3 base=dye*vec3(.70,.675,.635);vec2 slope=vec2(0.);float seam=0.,tone=.5,moss=0.;vec3 tint=vec3(1.);
 int kind=yard?3:path?4:district<.36?0:district<.60?1:district<.72?2:1;
 vec2 size=vec2(.9,.6),q=p,cell,local;bool slabs=true;
 if(kind==0){ // York stone: courses of one depth, stones of any length
  size.y=.56;float row=floor(p.y/size.y);size.x=.62+.62*hash(vec2(row,3.));q.x+=hash(vec2(row,9.))*3.;
 }else if(kind==1){size=vec2(.9,.6);q.x+=.45*mod(floor(p.y/size.y),2.);}
 else if(kind==2){size=vec2(.21,.105);q.x+=.105*mod(floor(p.y/size.y),2.);}
 else if(kind==3){size=vec2(4.1,4.1);}
 else slabs=false;
 if(slabs){
  cell=floor(q/size);local=(fract(q/size)-.5)*size;vec2 edge=size*.5-abs(local);
  float gap=kind==0?.007:kind==2?.0022:kind==3?.008:.0045,near=min(edge.x,edge.y),aa=max(.0012,px*.55),hold=gHold(min(size.x,size.y),px);
  tone=hash(cell+13.);float other=hash(cell+29.);
  seam=(1.-smoothstep(gap-aa,gap+aa,near))*min(1.,gap*2.2/aa)*hold;
  if(kind==0)tint=mix(mix(vec3(1.05,.95,.80),vec3(.93,.91,.88),other),vec3(.84,.74,.62),step(.86,other))*(.84+.34*tone);
  else if(kind==1)tint=vec3(1.02,1.,.965)*(.90+.20*tone)*mix(1.,.80,step(.93,other))*mix(1.,1.17,step(.95,tone));
  else if(kind==2)tint=mix(vec3(.93,.58,.44),vec3(.62,.50,.46),smoothstep(.35,.9,other))*(.80+.36*tone);
  else tint=vec3(1.,.985,.95)*(.94+.12*tone);
  tint=mix(vec3(1.),tint,kind==2?1.:hold);if(kind==2)tint=mix(vec3(.80,.57,.47),tint,hold);
  // Worn arrises, slabs that rock a little, corners knocked off.
  vec2 lip=sign(local)*(1.-smoothstep(vec2(gap),vec2(gap+.014),edge));slope+=lip*.42*hold*gHold(.05,px);
  slope+=(vec2(tone,other)-.5)*(kind==3?0.:.055)*hold;
  if(kind<2){
   vec2 corner=size*.5-local*vec2(other>.5?1.:-1.,tone>.5?1.:-1.);float chip=step(.90,hash(cell+41.))*(1.-smoothstep(.07,.075+px,corner.x+corner.y+.02*sand));
   float crack=step(.88,hash(cell+53.))*(1.-smoothstep(.0015,.004+px*.5,abs(local.x+(other-.5)*.6*local.y-.12*(tone-.5)+.035*(sand-.5)-.03*sin(local.y*9.+tone*6.))))*gHold(.05,px);
   seam=max(seam,.72*crack);tint*=1.-.42*chip;
  }
  moss=smoothstep(.52,.80,.6*noise(p*.23+7.)+.4*broad)*(kind==3?.35:1.);
 }
 // Where the gas main went in: tarmac let into the slabs.
 vec2 dug=p/vec2(17.3,13.1);vec2 di=floor(dug);float lot=hash(di+61.);
 float patchy=0.;if(!path&&lot>.72){vec2 d=(fract(dug)-.5)*vec2(17.3,13.1)-(vec2(hash(di+5.),hash(di+6.))-.5)*vec2(9.,7.);vec2 s=vec2(.55+1.5*hash(di+7.),.38+.5*hash(di+8.));if(lot>.86)d=d.yx;float e=max(abs(d.x)-s.x,abs(d.y)-s.y);patchy=1.-smoothstep(-.01-px,.01+px,e);seam=mix(seam,(1.-smoothstep(.01,.03+px,abs(e)))*.7,step(-.04-px,e)*step(e,.04+px));}
 if(path||patchy>0.){float amount=path?1.:patchy;float scale=path?46.:85.,hold=gHold(1./scale,px);vec4 chip=hold>.01?gChips(p*scale):vec4(.5,.35,0.,0.);
  vec3 black=(path?vec3(.255,.235,.20):vec3(.082,.083,.086))*(1.+hold*(path?.62:.5)*(chip.x-.5)-hold*(.36*chip.y-.12))*(path?mix(vec3(1.06,.99,.90),vec3(.95,.99,1.04),chip.x):vec3(1.))*(.90+.20*sand)*(.90+.20*broad);
  base=mix(base,black,amount);tint=mix(tint,vec3(1.),amount);seam*=1.-.8*(path?1.:patchy*.6);moss*=1.-amount;slope=mix(slope,-chip.zw*.34*hold,amount);}
 dye=base*tint*(.80+.40*trodden)*(.90+.12*grit+.09*sand);
 // Dirt settles in the joints, moss where nobody walks.
 dye*=1.-.60*seam;
 float green=moss*(.72*seam+.20*smoothstep(.62,.80,sand*.5+trodden*.5));dye=mix(dye,vec3(.085,.105,.036),green*.85);
 // Old gum, drips and spills.
 if(!path&&px<.05){vec2 gi=floor(p*2.6),gf=(fract(p*2.6)-.5-.75*(vec2(hash(gi+71.),hash(gi+72.))-.5))/2.6;float g=hash(gi+73.),r=.011+.013*hash(gi+74.);
  float spot=(1.-smoothstep(r-.003-px*.3,r+.002+px*.5,length(gf*vec2(1.,.85+.4*g))))*step(yard?.93:.70,g)*(1.-smoothstep(.012,.05,px));dye=mix(dye,dye*(g>.90?1.45:.52)+.006,spot*.8);}
 float spill=smoothstep(.70,.80,.62*noise(p*.83+31.)+.38*noise(p*3.1+5.));dye*=1.-(yard?.42:.24)*spill;
 slope+=(vec2(grit,sand)-.5)*.09*gHold(.017,px);
 n=normalize(n+vec3(slope.x,0.,slope.y));
 roughness=.86-.16*spill-.08*(kind==0?tone:0.)-.10*patchy;
}
// What a road gathers over the years, on top of its stone and tar.
void gRoad(vec2 p,float px,float dist,inout vec3 dye,inout vec3 n,inout float roughness){
 // Each length was laid in a different year, by a different gang.
 vec2 block=floor(p/vec2(46.,46.)+.35*noise(p*.03));float laid=hash(block+91.);
 dye*=mix(vec3(.86,.88,.92),vec3(1.20,1.13,1.03),laid);
 float broad=noise(p*.052+5.),mid=noise(p*.33+broad*2.);
 dye*=.86+.17*broad+.13*mid;
 // Sealed cracks: glossy black snakes of bitumen.
 float hold=gHold(.35,px);if(hold>.01&&laid>.34){vec2 w=p+.9*vec2(noise(p*.41),noise(p*.41+9.));vec3 plate=rdFacet(w*.33+40.);float line=(plate.x-.5)/max(.12,.33*length(plate.yz));
  float tar=(1.-smoothstep(.020,.034+px*.7,abs(line)))*smoothstep(.40,.62,noise(p*.13+14.))*hold;dye=mix(dye,vec3(.020,.021,.024),.78*tar);roughness=mix(roughness,.36,tar);}
 // The stone in it: grey, brown and a little pale flint, worn flush.
 for(int k=0;k<2;k++){float scale=k==0?58.:118.,keep=gHold(1./scale,px)*(k==0?1.:.7);if(keep<.01)continue;
  vec4 chip=gChips(p*scale+float(k)*5.7);float pale=smoothstep(.80,.97,chip.x);
  dye*=1.+keep*(.55*(chip.x-.5)-.62*chip.y+.20);dye+=vec3(.052,.049,.044)*pale*keep*(1.-chip.y);
  vec2 lean=-chip.zw*keep*.30;n=normalize(n+vec3(lean.x,0.,lean.y));}
 // Drips of oil where cars wait.
 float oil=smoothstep(.76,.86,.55*noise(p*.61+77.)+.45*noise(p*2.3));dye*=1.-.36*oil;roughness-=.16*oil;
}
#endif
)GLSL"
