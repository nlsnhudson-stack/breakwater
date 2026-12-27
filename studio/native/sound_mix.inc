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
 response.add(l,r);
 facades.add(l,r);
 hall.add(l,r,l,r,clamp(scene.size,.12f,1),mx(.12f,scene.decay),.43f+.18f*scene.muffle,scene.wet,N);
 cabinWind.fill(l,r);
 // What goes on outside, behind whatever stands in between.
 if(npcVoices){
  for(int k=0;k<3;k++)callers[k].fill(scene.calls[k],x,y,m,q);
  echo.fill(x,y,scene.wet);
 }
 for(int k=0;k<8;k++)cars[k].fill(scene.cars[k],x,y);for(int k=0;k<2;k++)trains[k].fill(scene.trains[k],x,y);
 for(int k=1;k<4;k++)jets[k].fill(scene.jets[k],x,y);
 const float indoors=clamp(scene.muffle,0,1);
 for(int k=0;k<4;k++){const bool gull=scene.gulls>scene.birds?k<3:k==3&&scene.gulls>.1f;singers[k].fill(x,y,.006f*(gull?scene.gulls:scene.birds),gull,scene.night>.5f,(gull?scene.gulls:scene.birds)*(scene.night>.5f?.2f:1)*(1-scene.rain*.8f));}
 air.fill(x,y,scene);
 // Blend towards the transmitted sound as the enclosure closes.
 // Keep filter history warm so stepping into a car never clicks.
 for(int at=0;at<N;at+=32){
  hush(muffle,indoors,.03f);
  float open=1-muffle,g=gOf(1300+15600*open*open);
  float dry=open*open,through=1-.51f*muffle-dry;
  for(int i=at;i<at+32;i++){
   muffL.run(x[i],g,1.41f);muffR.run(y[i],g,1.41f);
   m[i]+=dry*x[i]+through*muffL.lp;
   q[i]+=dry*y[i]+through*muffR.lp;
  }
 }
 air.interior(m,q,scene);
 // What the player is in.
 jets[0].fill(scene.jets[0],m,q);
 drivetrain.fill(m,q);
 harbour.fill(m,q);
 // Nothing below what a small speaker can move.
 for(int i=0;i<N;i++){floorL.run(m[i],.0034f,1.41f);floorR.run(q[i],.0034f,1.41f);m[i]=floorL.hp;q[i]=floorR.hp;}
 // The ground itself, under a building coming down.
 const float shake=activity*nearby;nearby=nearby>1.e-6f?nearby*.987f:0;if(!quake.s)quake.s=0x2545f491u;
 for(int i=0;i<N;i++){hush(rumbleGain,shake,shake>rumbleGain?.0004f:.00005f);if(rumbleGain>.0005f){rumble.run(quake.pink(),.0052f,.9f);const float s=rumbleGain*1.5f*rumble.bp;m[i]+=s;q[i]+=s;}}
 for(int i=0;i<N;i++){
  const float e=mx(ab(l[i]),ab(r[i]));// Keep the release smooth between individual fragments.
  duck+=(e-duck)*(e>duck?.013f:.000071f);
  const float k=1/(1+2.35f*clamp(duck-.062f,0,.78f));hush(level,scene.volume,.0006f);
  l[i]=level*eqL.process(l[i]+k*m[i]);r[i]=level*eqR.process(r[i]+k*q[i]);
 }
 for(int at=0;at<N;at+=16)limiter.chunk(l+at,r+at);
 for(int i=0;i<N;i++){target[2*i]=int16_t(32000*clamp(l[i],-1,1));target[2*i+1]=int16_t(32000*clamp(r[i],-1,1));}
}
}
