// Included in BellQA. Feed the shipping snapshot queue and stereo bus at
// 60 Hz, offline. No gameplay state changes or audio device are required.
static void streetSoundChecks(){
 using namespace Audio;
 check(isTest&&opt("--test"),"offline street sound demo requires test mode");
 start();
 struct Example {const char* name;float normal,slide,mass;U flags;};
 constexpr Example cases[]={
  {"nudge",2.6f,.31f,1.24f,259u},{"masonry",26.f,.31f,1.24f,259u},
  {"post",13.2f,.18f,1.01f,1028u},{"glass",15.7f,.83f,1.24f,5u},
  {"timber",14.2f,.16f,.82f,1030u},{"car",22.f,3.8f,1.45f,65540u},
  {"scrape",.81f,17.7f,1.2f,259u},{"heavy",27.f,4.8f,5.21f,4096u}
 };
 constexpr int count=sizeof(cases)/sizeof(*cases),step=87,driveTicks=205;
 constexpr int frames=Mixer::RATE/60;
 auto cam=view({-10,1.56f,1},{-10,1.56f,-3});
 auto sample=[&](){reelTick(cam,nullptr,0);};
 check(beginReel(count*step+driveTicks),"open offline sound reel");
 float amplitudes[count]={},detail[count]={};
 bool ok=true;
 for(int j=0;j<count;j++){
  auto c=cases[j];
  V p=cam.eye+cam.dir*4.f+cam.right*(j&1?1.8f:-1.8f);
  int start=Mixer::at;
  for(int i=0;i<step;i++){
   // Simulate persistent contact including three further adjacent cells.
   if(i>=8&&i<(j==6?48:12))streetCarImpact(p,c.normal,c.slide,c.flags,c.mass);
   sample();
  }
  int peak=0;double energy=0,high=0,tail=0,l=0,r=0;
  const int16_t* wave=Mixer::reel+2*(start+8*frames);
  for(int i=0;i<60*frames;i++){
   for(int k=0;k<2;k++){
    int x=wave[2*i+k],amp=x<0?-x:x;if(amp>peak)peak=amp;
    if(i<12*frames){
     double d=x-wave[2*i+k-2];high+=d*d;energy+=double(x)*x;
     (k?r:l)+=double(x)*x;
    }else if(i>21*frames)tail+=double(x)*x;
   }
  }
  amplitudes[j]=__builtin_sqrtf(float(energy/(24*frames)));
  detail[j]=__builtin_sqrtf(float(high/(energy+1)));
  logline("BELL SOUND name=%s peak=%d onset=%.1f spectral_change=%.3f tail=%.1f stereo=%s",c.name,
   peak,amplitudes[j],detail[j],__builtin_sqrtf(float(tail/(78*frames))),l>r?"left":"right");
  ok&=peak>800&&peak<27200&&amplitudes[j]>90&&((j&1)?r>l:l>r);
 }
 for(int i=0;i<driveTicks;i++){
  float speed=clamp(i*.28f,0,34)-clamp((i-142)*.68f,0,34);
  float slip=clamp(6.7f-.15f*ab(float(i-128)),0,6.7f);
  streetTyres(speed,slip,i<123?1:0,i>=141&&i<192?1:0,1.28f);
  sample();
 }
 ok&=amplitudes[1]>amplitudes[0]*1.5f&&detail[3]>1.32f*detail[1]&&
  Mixer::accepted[StreetContact]==count-1&&Mixer::StreetImpact::acceptedSlides==1&&
  Mixer::StreetImpact::friction.blocks>60&&
  Mixer::StreetImpact::acceptedGlass==1&&Mixer::StreetImpact::suppressed>20&&Mixer::tyreBlocks>18;
 bool file=endReel("Bell-contacts.wav");
 check(ok&&file,"mixer material response, stereo balance and repeated contact suppression");
 logline("BELL SOUND PASS Bell-contacts.wav car contact and drivetrain");
}
