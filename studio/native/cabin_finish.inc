R"AIR(
// What the inside of an aircraft is made of, and the pictures on its screens,
// signs and labels. A picture's face carries its place in red and green and
// which picture it is in blue: see PIC in studio/cabins.mjs.
float finePix;
float dab(vec2 p,vec2 c,vec2 h){vec2 q=abs(p-c)-h;return 1.-smoothstep(-.5*finePix,.5*finePix,max(q.x,q.y));}
float spot(vec2 p,vec2 c,float r){return 1.-smoothstep(r-.5*finePix,r+.5*finePix,length(p-c));}
float stroke(vec2 p,vec2 a,vec2 b,float r){vec2 d=b-a;return 1.-smoothstep(r-.5*finePix,r+.5*finePix,length(p-a-d*clamp(dot(p-a,d)/dot(d,d),0.,1.)));}
// Seven bars make a figure. The cell is one high and .6 wide.
float figure_(vec2 p,int n){
 if(p.x<0.||p.y<0.||p.x>.62||p.y>1.)return 0.;
 int m=n==0?63:n==1?6:n==2?91:n==3?79:n==4?102:n==5?109:n==6?125:n==7?7:n==8?127:n==9?111:n==10?119:n==11?124:n==12?57:n==13?94:n==14?121:n==15?113:64;
 float r=0.;
 if((m&1)!=0)r=max(r,dab(p,vec2(.3,.92),vec2(.2,.06)));if((m&2)!=0)r=max(r,dab(p,vec2(.52,.72),vec2(.06,.2)));
 if((m&4)!=0)r=max(r,dab(p,vec2(.52,.28),vec2(.06,.2)));if((m&8)!=0)r=max(r,dab(p,vec2(.3,.08),vec2(.2,.06)));
 if((m&16)!=0)r=max(r,dab(p,vec2(.08,.28),vec2(.06,.2)));if((m&32)!=0)r=max(r,dab(p,vec2(.08,.72),vec2(.06,.2)));
 if((m&64)!=0)r=max(r,dab(p,vec2(.3,.5),vec2(.2,.06)));return r;
}
// A whole number, its right end at p.x of 0, one high.
float number_(vec2 p,float value,int digits){
 int v=int(abs(value)+.5);float r=0.;
 for(int k=0;k<digits;k++){r=max(r,figure_(p+vec2(.8*float(k+1),0.),v%10));v/=10;}
 return r;
}
// Rows of words too small to read.
float words(vec2 p,float rows){
 vec2 c=vec2(p.x*rows*3.,p.y*rows);float row=floor(c.y),k=hash(vec2(row,3.7));
 float on=step(.2,fract(c.y))*step(fract(c.y),.68)*step(.26,hash(vec2(floor(c.x+k*9.),row)))*step(p.x,.55+.42*k);
 return mix(on,.38,clamp(finePix*rows*2.-.4,0.,1.));
}
vec3 pictureInk(int kind,vec2 u,out float lit){
 finePix=max(.0004,length(vec2(length(dFdx(u)),length(dFdy(u)))));
 lit=1.;vec3 c=vec3(.01,.014,.02);
 vec4 fly=pose[23][1],read=pose[23][2];
 if(kind==0){ // where are we
  vec2 q=u*vec2(3.4,2.1)+vec2(seconds*.004,0.);float land=smoothstep(.46,.5,noise(q+3.)*.62+noise(q*2.7)*.27+noise(q*7.)*.11);
  c=mix(vec3(.015,.075,.17),mix(vec3(.05,.13,.05),vec3(.17,.16,.07),noise(q*5.)),land);
  float path=.3+.34*sin(u.x*2.6+.2),there=.5;c=mix(c,vec3(.8,.75,.6),(1.-smoothstep(.006,.006+finePix*1.5,abs(u.y-path)))*(u.x<there?1.:step(.5,fract(u.x*22.))));
  vec2 p=u-vec2(there,.3+.34*sin(there*2.6+.2));c=mix(c,vec3(1.),max(stroke(p,vec2(-.055,-.02),vec2(.05,.012),.011),max(stroke(p,vec2(-.02,.075),vec2(.01,0.),.009),stroke(p,vec2(.005,-.08),vec2(.01,0.),.009))));
  c=mix(c,vec3(.008,.02,.05),step(.86,u.y));c=mix(c,vec3(.75,.85,.95),.9*words(vec2(u.x*1.1-.06,(u.y-.88)*6.),1.)*step(.88,u.y)*step(u.y,.97));
  c=mix(c,vec3(.01,.02,.04),dab(u,vec2(.84,.13),vec2(.13,.09)));c=mix(c,vec3(.9),max(number_((u-vec2(.95,.145))/vec2(.055,.055),read.x,3),number_((u-vec2(.95,.065))/vec2(.055,.055),read.y,4)));
 }else if(kind==1){ // a film: two people talk, and the picture cuts between them
  float cut=floor(seconds*.21+u.x*0.),k=hash(vec2(cut,2.)),t=fract(seconds*.21);vec2 p=(u-.5)*vec2(1.6,1.);
  vec3 sky=mix(mix(vec3(.32,.17,.09),vec3(.05,.12,.2),k),mix(vec3(.6,.42,.22),vec3(.25,.4,.5),k),u.y);c=sky*(.75+.3*noise(p*6.+cut));
  float hills=.12*noise(vec2(p.x*3.+cut*4.,1.))+.06*noise(vec2(p.x*11.,cut));c=mix(c,sky*.32,step(u.y,.34+hills));
  for(int i=0;i<2;i++){float s=i==0?-1.:1.,big=1.+.7*step(.5,fract(k*7.+float(i)*.5));vec2 o=p-vec2(s*(.3-.02*t),-.12*big+.006*sin(seconds*5.+s));
   float man=max(spot(o,vec2(0.,.12*big),.095*big),dab(o,vec2(0.,-.26*big),vec2(.15,.24)*big));c=mix(c,mix(vec3(.36,.2,.13),vec3(.12,.1,.16),step(o.y,.02))*(.7+.5*k),man);c=mix(c,vec3(.05,.03,.02),spot(o,vec2(0.,.17*big),.092*big)*step(.13*big,o.y));}
  c*=step(.09,u.y)*step(u.y,.91);c=mix(c,vec3(.8),.8*dab(u,vec2(.5,.05),vec2(.22,.012))*step(.2,fract(u.x*30.)));
 }else if(kind==2){ // choose something
  c=mix(vec3(.01,.03,.07),vec3(.02,.07,.14),u.y);vec2 g=(u-vec2(.06,.08))/vec2(.3,.36),f=fract(g),id=floor(g);
  if(g.x>0.&&g.x<3.&&g.y>0.&&g.y<2.){float k=hash(id+4.);vec3 t=mix(vec3(.6,.16,.08),vec3(.08,.35,.45),k)*(.5+.7*noise(f*3.+id*7.));float inside=step(.04,f.x)*step(f.x,.94)*step(.06,f.y)*step(f.y,.94);c=mix(c,t,inside);c=mix(c,vec3(.9),inside*spot(f,vec2(.5),.12)*.8);}
  c=mix(c,vec3(.85),.8*words(vec2(u.x*1.6-.1,(u.y-.86)*8.),1.)*step(.87,u.y)*step(u.y,.97)*step(u.x,.6));
 }else if(kind==4){ // into the oven
  lit=.55;c=vec3(.03,.02,.014)+vec3(.55,.2,.04)*exp(-5.*u.y)*(.7+.3*noise(u*9.));for(float k=.25;k<.9;k+=.22){c=mix(c,vec3(.32,.22,.14),dab(u,vec2(.5,k),vec2(.46,.012)));c=mix(c,vec3(.36,.33,.28)*(.6+.5*hash(vec2(floor(u.x*4.),k))),dab(vec2(fract(u.x*4.),u.y),vec2(.5,k+.055),vec2(.42,.04))*step(.05,u.x)*step(u.x,.95));}
  c+=vec3(.05,.055,.06)*smoothstep(.02,.0,abs(u.x-u.y*.5-.3)-.06);
 }else if(kind==5){ // the way out: somebody running through a door, and an arrow
  c=vec3(.0,.24,.075);vec2 p=(u-vec2(.3,.5))*vec2(2.64,1.);float w=.055;
  float man=spot(p,vec2(.07,.27),.075);man=max(man,stroke(p,vec2(.03,.15),vec2(-.04,-.08),.07));man=max(man,stroke(p,vec2(-.04,-.08),vec2(.1,-.17),w));man=max(man,stroke(p,vec2(.1,-.17),vec2(.06,-.34),w*.85));man=max(man,stroke(p,vec2(-.04,-.08),vec2(-.14,-.24),w));man=max(man,stroke(p,vec2(-.14,-.24),vec2(-.3,-.25),w*.8));man=max(man,stroke(p,vec2(.03,.15),vec2(.17,.03),w*.7));man=max(man,stroke(p,vec2(.0,.15),vec2(-.16,.05),w*.7));
  float door=dab(p,vec2(.42,0.),vec2(.15,.4));c=mix(c,vec3(.95),max(door*(1.-man),man*(1.-door)));
  vec2 a=(u-vec2(.76,.5))*vec2(2.64,1.);c=mix(c,vec3(.95),max(stroke(a,vec2(-.3,0.),vec2(.25,0.),.05),max(stroke(a,vec2(.27,0.),vec2(.07,.2),.05),stroke(a,vec2(.27,0.),vec2(.07,-.2),.05))));lit=1.2;
 }else if(kind==6){ // fasten your belt, and do not smoke
  lit=1.1;vec2 p=vec2(fract(u.x*2.)-.5,u.y-.5)*vec2(1.55,1.);vec3 amber=vec3(1.,.55,.09);float m;
  if(u.x<.5){m=max(spot(p,vec2(0.,.28),.1),dab(p,vec2(0.,-.02),vec2(.15,.15)));m*=1.-stroke(p,vec2(-.2,-.1),vec2(.2,-.06),.03);m=max(m,stroke(p,vec2(-.34,-.12),vec2(-.18,-.12),.035));m=max(m,stroke(p,vec2(.18,-.12),vec2(.34,-.12),.035));m=max(m,dab(p,vec2(0.,-.3),vec2(.24,.05)));}
  else{m=max(dab(p,vec2(-.04,-.02),vec2(.2,.045)),dab(p,vec2(.21,-.02),vec2(.03,.045)));float r=length(p);m=max(m,(1.-smoothstep(.05,.05+finePix,abs(r-.36)))*1.);m=max(m,stroke(p,vec2(-.25,.25),vec2(.25,-.25),.035));amber=vec3(1.,.12,.06);}
  c=mix(vec3(.02),amber,m);
 }else if(kind==8){ // which way is up, how fast and how high
  vec2 p=(u-vec2(.5,.53))*vec2(1.15,1.);float ca=cos(fly.y),sa=sin(fly.y);vec2 q=vec2(ca*p.x+sa*p.y,-sa*p.x+ca*p.y);float h=q.y+fly.x*.95;
  float in_=dab(p,vec2(0.),vec2(.3,.33));vec3 ball=h>0.?mix(vec3(.03,.28,.62),vec3(.02,.16,.45),clamp(h*2.,0.,1.)):mix(vec3(.36,.18,.05),vec3(.2,.1,.03),clamp(-h*2.,0.,1.));
  ball=mix(ball,vec3(.95),1.-smoothstep(.004,.004+finePix,abs(h)));for(int k=-3;k<=3;k++){if(k==0)continue;float v=float(k)*.083;ball=mix(ball,vec3(.9),dab(vec2(q.x,h),vec2(0.,v),vec2((k&1)==0?.1:.05,.003)));}
  c=mix(c,ball,in_);c=mix(c,vec3(1.,.8,.05),max(max(dab(p,vec2(-.16,0.),vec2(.07,.009)),dab(p,vec2(.16,0.),vec2(.07,.009))),dab(p,vec2(0.),vec2(.011,.011))));c=mix(c,vec3(1.,.8,.05),stroke(q,vec2(0.,.3),vec2(0.,.275),.008)*in_);
  vec2 l=u-vec2(.12,.53),r=u-vec2(.88,.53);c=mix(c,vec3(.07,.08,.1),max(dab(l,vec2(0.),vec2(.095,.33)),dab(r,vec2(0.),vec2(.1,.33))));
  float a=fract(l.y*9.+read.x*.1),b=fract(r.y*9.+read.y*.1);c=mix(c,vec3(.75),max(dab(l,vec2(.075,0.),vec2(.02,.33))*step(.9,a),dab(r,vec2(-.08,0.),vec2(.02,.33))*step(.9,b)));
  c=mix(c,vec3(.0),max(dab(l,vec2(-.005,0.),vec2(.085,.05)),dab(r,vec2(.005,0.),vec2(.092,.05))));c=mix(c,vec3(.95,1.,.95),max(number_((l-vec2(.075,-.032))/vec2(.062,.064),read.x,3),number_((r-vec2(.092,-.032))/vec2(.055,.064),read.y,4)));
  c=mix(c,vec3(.07,.08,.1),dab(u,vec2(.5,.08),vec2(.3,.05)));float turn=fract(u.x*8.+fly.z*.1);c=mix(c,vec3(.8),dab(u,vec2(.5,.105),vec2(.3,.02))*step(.92,turn));c=mix(c,vec3(1.),number_((u-vec2(.565,.04))/vec2(.05,.05),mod(fly.z+360.,360.),3));
  c=mix(c,vec3(.1,.9,.35),.9*max(dab(u,vec2(.32,.945),vec2(.06,.014)),max(dab(u,vec2(.5,.945),vec2(.06,.014)),dab(u,vec2(.68,.945),vec2(.06,.014)))));
 }else if(kind==9){ // the route ahead
  vec2 p=u-vec2(.5,.14);float r=length(p),a=atan(p.x,p.y);float ring=1.-smoothstep(.003,.003+finePix,abs(r-.62)),half_=1.-smoothstep(.002,.002+finePix,abs(r-.31))*1.;
  c+=vec3(.7)*ring*step(abs(a),1.1)+vec3(.35)*half_*step(abs(a),1.1)*step(.5,fract(a*8.));float mark=fract((a*57.3+fly.z)*.1);c=mix(c,vec3(.8),step(.93,mark)*step(.62,r)*step(r,.66)*step(abs(a),1.1));
  float bend=.13*sin((p.y+fly.z*.02)*4.);c=mix(c,vec3(.85,.2,.8),(1.-smoothstep(.005,.005+finePix,abs(p.x-bend*p.y*2.)))*step(0.,p.y)*step(r,.62));for(float k=.2;k<.6;k+=.16){float x=.13*sin((k+fly.z*.02)*4.)*k*2.;c=mix(c,vec3(.95),stroke(p,vec2(x-.014,k),vec2(x+.014,k),.007));}
  float storm=smoothstep(.62,.7,noise(p*7.+vec2(fly.z*.03,seconds*.02)))*step(r,.6)*step(.12,r);c=mix(c,mix(vec3(.02,.4,.08),vec3(.6,.5,.03),smoothstep(.7,.8,noise(p*7.+vec2(fly.z*.03,seconds*.02)))),storm*.7);
  c=mix(c,vec3(1.,.85,.1),max(stroke(p,vec2(0.,-.045),vec2(0.,.03),.006),stroke(p,vec2(-.035,0.),vec2(.035,0.),.006)));c=mix(c,vec3(.03,.75,.3),number_((u-vec2(.6,.88))/vec2(.07,.075),mod(fly.z+360.,360.),3));c=mix(c,vec3(.6,.8,.9),.8*words(vec2(u.x*2.4-.02,(u.y-.8)*5.),3.)*step(.82,u.y)*step(u.x,.3));
 }else if(kind==10){ // two dials a row: how hard the engines work
  float power=clamp(fly.w,0.,1.);for(int k=0;k<4;k++){vec2 at=vec2((k&1)==0?.28:.72,k<2?.74:.4);vec2 p=(u-at)*vec2(1.12,1.);float r=length(p),a=atan(p.x,-p.y)/6.2831853+.5,v=(k<2?.12+.7*power:.3+.45*power)+.004*sin(seconds*7.+float(k));
   float arc=1.-smoothstep(.006,.006+finePix,abs(r-.13));c=mix(c,a<.62?vec3(.8):vec3(.85,.1,.05),arc*step(.08,a)*step(a,.74));float t=mix(.08,.62,v)*6.2831853;vec2 dir=vec2(sin(t-3.14159),-cos(t-3.14159));c=mix(c,vec3(.1,.9,.35),stroke(p,vec2(0.),dir*vec2(1.,1.)*.12,.007));c=mix(c,vec3(.1,.9,.35),number_((p-vec2(.115,-.11))/vec2(.05,.052),v*100.,3));}
  c=mix(c,vec3(.6,.8,.9),.8*words(vec2(u.x*1.1-.06,u.y*4.),4.)*step(.03,u.y)*step(u.y,.2));
 }else if(kind==11){lit=0.;c=mix(vec3(.72,.73,.71),vec3(.09,.1,.12),.85*words((u-vec2(.08,.12))/vec2(.86,.8),5.)*step(.08,u.x)*step(.12,u.y)*step(u.y,.9));c=mix(c,vec3(.55,.05,.04),dab(u,vec2(.5,.92),vec2(.5,.07)));
 }else if(kind==12||kind==13){bool busy=kind==13;c=busy?vec3(.5,.03,.03):vec3(.02,.38,.12);lit=.8;vec2 p=(u-.5)*vec2(2.,1.);float m=busy?max(stroke(p,vec2(-.25,-.25),vec2(.25,.25),.07),stroke(p,vec2(-.25,.25),vec2(.25,-.25),.07)):max(stroke(p,vec2(-.28,.0),vec2(-.08,-.22),.07),stroke(p,vec2(-.08,-.22),vec2(.3,.26),.07));c=mix(c,vec3(.95),m);
 }else if(kind==16){ // buttons and a small display
  lit=.5;c=vec3(.03,.034,.04);vec2 g=vec2(u.x*6.,u.y*2.),f=fract(g),id=floor(g);float b=dab(f,vec2(.5),vec2(.32,.26));float k=hash(id+2.);c=mix(c,k>.75?vec3(.1,.7,.3):k>.62?vec3(.8,.4,.06):vec3(.16,.18,.2),b);c=mix(c,vec3(.0,.02,.03),dab(u,vec2(.25,.72),vec2(.22,.2)));c=mix(c,vec3(.3,.95,.8),number_((u-vec2(.44,.58))/vec2(.11,.29),180.+floor(mod(seconds*.5,20.)),3));
 }else if(kind==17){lit=0.;c=vec3(.03,.09,.2);for(int k=0;k<2;k++){vec2 p=u-vec2(k==0?.28:.72,.5);float m=spot(p,vec2(0.,.3),.075);if(k==0)m=max(m,max(dab(p,vec2(0.,.03),vec2(.1,.17)),max(dab(p,vec2(-.05,-.27),vec2(.04,.15)),dab(p,vec2(.05,-.27),vec2(.04,.15)))));else m=max(m,max(step(abs(p.x),.05+.32*(.2-p.y)*.5)*step(-.16,p.y)*step(p.y,.2),max(dab(p,vec2(-.04,-.3),vec2(.028,.13)),dab(p,vec2(.04,-.3),vec2(.028,.13)))));c=mix(c,vec3(.93),m);}c=mix(c,vec3(.93),dab(u,vec2(.5),vec2(.008,.4)));
 }else if(kind==18){lit=0.;c=vec3(.8,.8,.77);vec2 g=u*vec2(4.,2.),f=fract(g),id=floor(g);float k=hash(id+9.);vec3 t=k<.35?vec3(.75,.32,.06):k<.7?vec3(.08,.3,.5):vec3(.12,.42,.2);c=mix(c,mix(t,vec3(.9),spot(f,vec2(.5,.62),.14)+dab(f,vec2(.5,.3),vec2(.2,.16))),dab(f,vec2(.5),vec2(.42)));c=mix(c,vec3(.7,.04,.03),step(.93,u.y));
 }else if(kind==19){ // radios: numbers and knobs
  lit=.8;vec2 g=vec2(fract(u.x*3.),u.y),id=vec2(floor(u.x*3.),0.);c=vec3(.025,.028,.032);c=mix(c,vec3(0.),dab(g,vec2(.5,.62),vec2(.42,.24)));c=mix(c,vec3(1.,.62,.15),number_((g-vec2(.9,.45))/vec2(.23,.34),id.x<.5?read.x:id.x<1.5?mod(fly.z+360.,360.):read.y,id.x<1.5?3:4));c=mix(c,vec3(.12,.13,.14),spot((g-vec2(.5,.17))*vec2(2.,1.),vec2(0.),.12));
 }else if(kind>=20&&kind<28){ // a magazine
  lit=0.;float k=float(kind);vec3 a=.5+.45*cos(vec3(0.,2.1,4.2)+k*2.4);c=mix(a,a.zxy*.4,u.y)*(.6+.5*noise(u*4.+k));c=mix(c,vec3(.12,.08,.07),spot((u-vec2(.5,.42))*vec2(.8,1.),vec2(0.),.17));c=mix(c,a.yzx*.7,step(u.y,.27)*step(abs(u.x-.5),.34-.5*max(0.,u.y-.12)));c=mix(c,vec3(.95),dab(u,vec2(.5,.88),vec2(.4,.055))*step(.18,fract(u.x*7.+k*.3)));c=mix(c,vec3(.95),.8*words((u-vec2(.6,.5))/vec2(.4,.25),3.)*step(.6,u.x)*step(.5,u.y)*step(u.y,.75));
 }else if(kind==28){ // a painting: hills over water
  lit=0.;float far=.52+.13*noise(vec2(u.x*3.,2.)),near=.32+.16*noise(vec2(u.x*4.,7.));c=mix(vec3(.75,.55,.32),vec3(.2,.36,.5),smoothstep(.45,1.,u.y));c=mix(c,vec3(.95,.8,.5),spot(u,vec2(.68,.7),.06));if(u.y<far)c=vec3(.22,.3,.36);if(u.y<near)c=vec3(.1,.18,.12);if(u.y<.22)c=mix(vec3(.12,.22,.28),vec3(.6,.5,.35),.5*step(.6,noise(u*vec2(5.,60.))));c*=.8+.35*noise(u*vec2(40.,24.));
 }else if(kind==29){ // fuel, doors and wheels
  vec2 p=u-vec2(.5,.52);float body=max(dab(p,vec2(0.),vec2(.05,.4)),max(stroke(p,vec2(0.,.05),vec2(.36,-.12),.03),stroke(p,vec2(0.,.05),vec2(-.36,-.12),.03)));float edge=body-max(dab(p,vec2(0.),vec2(.04,.39)),max(stroke(p,vec2(0.,.05),vec2(.36,-.12),.022),stroke(p,vec2(0.,.05),vec2(-.36,-.12),.022)));c=mix(c,vec3(.7),clamp(edge,0.,1.));
  for(int k=0;k<3;k++){vec2 w=vec2(k==0?0.:k==1?-.2:.2,k==0?.28:-.05);c=mix(c,read.z>.6?vec3(.1,.9,.3):vec3(.45),dab(p,w,vec2(.03,.035)));}c=mix(c,vec3(.3,.85,.95),max(number_((u-vec2(.3,.06))/vec2(.07,.08),6240.,4),number_((u-vec2(.94,.06))/vec2(.07,.08),6235.,4)));c=mix(c,vec3(.6,.8,.9),.8*words(vec2(u.x*1.2-.05,(u.y-.9)*7.),1.)*step(.91,u.y)*step(u.y,.985));
 }else if(kind==30){ // overhead: blocks of lit switches with lines round them
  lit=.45;c=vec3(.05,.058,.066);vec2 g=u*vec2(3.,4.),f=fract(g),id=floor(g);float in_=dab(f,vec2(.5),vec2(.46,.45))-dab(f,vec2(.5),vec2(.445,.43));c=mix(c,vec3(.4),clamp(in_,0.,1.));vec2 h=f*vec2(4.,3.),b=fract(h);vec2 bi=floor(h)+id*11.;float k=hash(bi+1.);c=mix(c,vec3(.015),dab(b,vec2(.5),vec2(.3,.3))*step(.35,k));c=mix(c,k>.9?vec3(1.,.55,.1):k>.8?vec3(.15,.9,.4):vec3(.5,.55,.6),dab(b,vec2(.5,.56),vec2(.2,.06))*step(.5,k));
 }else if(kind>=64){ // the number of a row, and its letters
  lit=0.;c=vec3(.75,.76,.74);float r=float(kind-64);c=mix(c,vec3(.06,.07,.09),number_((u-vec2(.4,.18))/vec2(.2,.64),r,r>9.5?2:1));vec2 q=(u-vec2(.5,.26))/vec2(.15,.48);for(int k=0;k<3;k++)c=mix(c,vec3(.06,.07,.09),figure_(q-vec2(float(k),0.),10+k));
 }
 return c*c*.35+c*.65;
}
void cabinFinish(uint surface,vec3 p,vec3 across,inout vec3 base,inout float rough,inout float metal,inout vec3 glow,inout float clearcoat){
 vec3 w=abs(across);
 if(surface==15u){ // polished veneer: the grain runs up a wall and along a table
  vec2 q=w.y>.7?p.xz:w.x>w.z?p.zy:p.xy;q+=.02*noise(q*3.);float n=noise(vec2(q.x*9.,q.y*.9)),ring=.5+.5*sin((q.x*46.+n*13.));float pore=noise(vec2(q.x*420.,q.y*16.)),fade=1.-smoothstep(.0012,.006,length(fwidth(q)));
  base*=.66+.34*ring+.26*n+fade*.22*(pore-.5);base=mix(base,base*vec3(1.16,.98,.82),n);rough=.26;metal=0.;clearcoat=.42;
 }else if(surface==16u){ // leather: fine creases, worn a little on top
  vec2 q=(w.y>.7?p.xz:w.x>w.z?p.zy:p.xy);float a=noise(q*230.),b=noise(q*96.+7.),fade=1.-smoothstep(.0015,.008,length(fwidth(q)));base*=.93+.1*noise(q*9.)+fade*.24*(a*b-.25);rough=.47-.1*noise(q*5.);metal=0.;clearcoat=.1;
 }else if(surface==17u){ // brushed steel
  vec2 q=w.y>.7?p.zx:w.x>w.z?p.zy:p.xy;float fade=1.-smoothstep(.002,.012,length(fwidth(q)));base*=.9+.08*noise(q*vec2(2.,3.))+fade*.16*(noise(vec2(q.x*5.,q.y*620.))-.5);rough=.36;metal=.55;clearcoat=.05;
 }else if(surface==18u){ // slats with the dark between them
  float q=w.y>.5?p.x:p.y;float f=fract(q*62.),far=smoothstep(.004,.02,fwidth(q));base*=mix(.18+.95*smoothstep(.34,.52,f)*smoothstep(1.,.86,f),.62,far);rough=.6;metal=.2;
 }else if(surface==19u){
  vec3 ink=base;float lit;base=pictureInk(int(ink.b*255.+.5),ink.rg,lit);glow+=base*lit*.95;base*=max(.0,1.-lit*.8);rough=lit>.6?.16:.5;metal=0.;clearcoat=lit>.6?.12:.02;
 }else if(surface==20u){ // the lining: a fine pebbled plastic, a little grubby low down
  vec2 q=w.x>w.y?p.zy:p.xz;float fade=1.-smoothstep(.0015,.007,length(fwidth(q)));base*=.965+.05*noise(q*1.7)+fade*.07*(noise(q*340.)-.5);rough=.62;metal=0.;clearcoat=.012;
 }
}
)AIR"
