// The new map's whole mix, after every voice it uses has been declared.
namespace World3 {
static void mix(int16_t* target){
 if(!ready){ready=true;prepare();}++clockBlock;
 static float l[N],r[N],x[N],y[N],m[N],q[N];float* clean[]={l,r,x,y,m,q};for(auto* b:clean)memset(b,0,sizeof l);
 for(int& c:cooldown)if(c>0)--c;
 StreetImpact::step();receive();
 // What is struck.
 Rubble::run(l,r);StreetImpact::friction.fill(l,r);
 for(int k=0;k<6;k++)if(blastOn[k])blastOn[k]=blasts[k].fill(l,r,N);
 for(auto& k:knocks)if(k.on)k.fill(l,r);
 facades.add(l,r);
 hall.add(l,r,l,r,clamp(scene.size,.12f,1),mx(.12f,scene.decay),.55f,scene.wet,N);
 cabinWind.fill(l,r);
 // What goes on outside, behind whatever stands in between.
 for(int k=0;k<3;k++)callers[k].fill(scene.calls[k],x,y,m,q);echo.fill(x,y,scene.wet);
 for(int k=0;k<8;k++)cars[k].fill(scene.cars[k],x,y);for(int k=0;k<2;k++)trains[k].fill(scene.trains[k],x,y);
 for(int k=1;k<4;k++)jets[k].fill(scene.jets[k],x,y);
 const float indoors=clamp(scene.muffle,0,1);
 for(int k=0;k<4;k++){const bool gull=scene.gulls>scene.birds?k<3:k==3&&scene.gulls>.1f;singers[k].fill(x,y,.055f*(gull?scene.gulls:scene.birds),gull,scene.night>.5f,(gull?scene.gulls:scene.birds)*(scene.night>.5f?.2f:1)*(1-scene.rain*.8f));}
 {static float hl[N],hr[N],within;memset(hl,0,sizeof hl);memset(hr,0,sizeof hr);for(int k=0;k<7;k++)talkers[k].fill(hl,hr,.055f*scene.murmur,.28f*scene.panic,U(k+3));
  const float to=clamp((indoors-.3f)*8,0,1)*(1-clamp(scene.panic*3,0,1));for(int i=0;i<N;i++){hush(within,to,.0003f);x[i]+=(1-within)*hl[i];y[i]+=(1-within)*hr[i];m[i]+=within*hl[i];q[i]+=within*hr[i];}} // company indoors, or a crowd in the street
 air.fill(x,y,scene);
 for(int at=0;at<N;at+=32){hush(muffle,indoors,.03f);const float g=gOf(17000*(1-muffle)*(1-muffle)+620),v=1-.55f*muffle;for(int i=at;i<at+32;i++){muffL.run(x[i],g,1.41f);muffR.run(y[i],g,1.41f);m[i]+=v*muffL.lp;q[i]+=v*muffR.lp;}}
 // What the player is in.
 jets[0].fill(scene.jets[0],m,q);
 const bool on=road.life>0;memset(x,0,sizeof x);memset(y,0,sizeof y);drivetrain.fill(x,y);
 {const float mass=__builtin_sqrtf(mx(.5f,road.mass));own.fill(x,y,mx(620,drivetrain.note*30),drivetrain.load,on&&!road.state.disabled?.21f:0,clamp(210-70*mass,70,190),N);
  const float g=gOf(road.state.inside?1250.f:15000.f);for(int i=0;i<N;i++){ownL.run(x[i],g,1.3f);ownR.run(y[i],g,1.3f);const float k=road.state.inside?.2f:0;m[i]+=ownL.lp+k*(x[i]-ownL.lp);q[i]+=ownR.lp+k*(y[i]-ownR.lp);}}
 harbour.fill(m,q);
 // Nothing below what a small speaker can move.
 for(int i=0;i<N;i++){floorL.run(m[i],.0034f,1.41f);floorR.run(q[i],.0034f,1.41f);m[i]=floorL.hp;q[i]=floorR.hp;}
 // The ground itself, under a building coming down.
 const float shake=activity*nearby;nearby=nearby>1.e-6f?nearby*.987f:0;if(!quake.s)quake.s=0x2545f491u;
 for(int i=0;i<N;i++){hush(rumbleGain,shake,shake>rumbleGain?.0004f:.00005f);if(rumbleGain>.0005f){rumble.run(quake.pink(),.0052f,.9f);const float s=rumbleGain*1.5f*rumble.bp;m[i]+=s;q[i]+=s;}}
 for(int i=0;i<N;i++){
  const float e=mx(ab(l[i]),ab(r[i]));duck+=(e-duck)*(e>duck?.0042f:.00005f);const float k=1/(1+1.35f*mn(.85f,duck));hush(level,scene.volume,.0006f);
  l[i]=level*(l[i]+k*m[i]);r[i]=level*(r[i]+k*q[i]);
 }
 for(int at=0;at<N;at+=16)limiter.chunk(l+at,r+at);
 for(int i=0;i<N;i++){target[2*i]=int16_t(32000*clamp(l[i],-1,1));target[2*i+1]=int16_t(32000*clamp(r[i],-1,1));}
}
}
