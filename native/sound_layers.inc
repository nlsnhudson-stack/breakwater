 // The immediate attack and the reflected low end do not share a pitch.
 // Tiny irregularities in the pressure front keep successive impulses
 // from reinforcing a single note on a long run of impacts.
 void impulse(float when,float base,float seconds,float level){
  int start=int(RATE*when),n=int(seconds*RATE);
  float p=0,jitter=0,tail=1;
  for(int i=0;i<n&&start+i<size;i++){
   float t=float(i)/n;
   jitter+=.012f*(white()-jitter);
   float k=base*(.61f+.84f*tail+.13f*jitter);
   p+=k*TAU/RATE;
   data[start+i]+=level*mn(1,t*511)*tail*(1-t)*(sinf(p)+.26f*tail*sinf(2.17f*p));
   tail*=1-4.f/n;
  }
 }
 void effects(Sound type){
  switch(type){
   case AirframeFold:{
    // Stiffeners fold in sequence. Each rivet line opens faster until
    // the skin pulls free, leaving a few high, hollow panel rebounds.
    float span=range(.16f,.34f),base=range(146,216);
    packet(0,.00032f,.024f,290,3600,1.24f);
    panel(.001f,base,.036f,.164f,5.1f,.29f);
    for(int k=0;k<17;k++){
     float u=(k+random01())/17.f,t=span*(1.6f*u-.6f*u*u);
     float level=range(.62f,1.18f)*(.57f+.51f*u);
     packet(t,.00019f,.006f,720,range(3300,9100),level,.37f);
     resonances(t,base*range(2.6f,4.7f),.68f*level,.018f,5);
     if(k%4==0)panel(t,base*(2.5f-u),.019f,.079f,2.4f,.32f);
    }
    impulse(span,base*.49f,.29f,1.25f);
    packet(span,.002f,.095f,95,1370,1.46f,.63f);
    panel(span,base*1.87f,.052f,.235f,3.3f,.39f);
    for(int i=0;i<5;i++){
     float t=span+range(.07f,.79f);
     panel(t,range(378,1260),.014f,.087f,1.15f,.17f);
     chip(Metal,t,range(1.3f,3.8f),.36f);
    }
    break;}
   case Afterfall:{
    // A ragged, decelerating rain of fines after the pressure front.
    // Give each small fall a second, lower-energy series of bounces.
    packet(0,.16f,.61f,39,243,1.2f,.62f);
    packet(.09f,.23f,.48f,261,2340,.51f,.79f);
    for(int j=0;j<13;j++){
     float u=(j+random01())/13.f,t=.023f+2.58f*u*u;
     float size=range(.54f,1.06f),energy=range(.68f,1.19f)*(1-.71f*u);
     body(t,size,energy*.54f);
     bits(j%3==0?Stone:Brick,6,t,.27f,.77f*energy,1.4f/size);
     for(float hop=range(.09f,.18f);hop>.027f;hop*=.61f){
      t+=hop;energy*=.62f;chip(Stone,t,1.3f/size,energy);
     }
    }
    break;}
   case Plating:
    // The brief slap, a broad, damped shell response and finally the
    // clatter of fittings. Heavy hulls also play this at a lower rate.
    packet(0,.00024f,.018f,220,4600,1.38f);
    impulse(.001f,79,.324f,1.84f);
    resonances(.0014f,131,1.68f,.186f,8,1.77f);
    buckle(.65f,1.16f,6.5f);
    packet(.018f,.008f,.14f,72,581,1.53f,.71f);
    for(int i=0;i<9;i++){
     float t=range(.027f,.396f);
     chip(Metal,t,range(.71f,2.41f),range(.15f,.49f));
    }
    break;
   case BreakingSea:
    // Displaced water lifts first. Aerated spray comes back falling in
    // individual sheets, with a softer wash continuing underneath.
    packet(.003f,.034f,.22f,36,159,1.8f,.21f);
    packet(.034f,.058f,.39f,93,697,1.63f,.46f);
    packet(.083f,.079f,.24f,735,5160,.86f,.39f);
    for(int i=0;i<32;i++){
     float t=range(.066f,.861f);
     float amount=range(.096f,.516f)*(1-t*.73f);
     packet(t,.006f,range(.011f,.058f),268,range(1220,9510),amount,.66f);
     if(i%3==1)resonances(t,range(310,789),amount*.41f,.012f,3,1.4f);
    }
    break;
   case Keel:
    // Stress builds before the two large, offset failures. Rivet lines
    // open progressively. Each end continues ringing after separation.
    buckle(1.36f,.76f,7.33f);
    bend(.79f,.57f,.68f);
    for(int i=0;i<23;i++){
     float u=i/23.f;
     chip(Metal,.031f+.51f*u*u,range(.71f,1.58f),.23f+.41f*u);
    }
    for(int i=0;i<2;i++){
     float t=i?.513f:.197f;
     impulse(t,range(37,59),.696f,2.28f);
     packet(t,.002f,.152f,39,409,1.76f,.47f);
     resonances(t,range(54,76),1.61f,.295f,9,1.69f);
    }
    packet(.29f,.089f,.59f,18,127,2.12f,.57f);
    break;
   case WakeAir:
    // A short compression and a slower rarefaction travelling past
    // the listener. The channel already models Doppler and propagation.
    packet(.003f,.038f,.061f,35,417,1.14f);
    impulse(.049f,89,.17f,1.13f);
    packet(.063f,.044f,.09f,230,3381,.56f,.37f);
    break;
   case Thump:
    packet(0,.00028f,.019f,379,6910,.81f,.41f);
    impulse(.001f,range(51,79),.461f,1.68f);
    for(int i=0;i<3;i++){
     float t=range(.028f,.128f);
     packet(t,.006f,.066f,83,907,.76f,.27f);
    }
    packet(.043f,.071f,.296f,29,181,1.41f,.39f);
    break;
   case Deluge:
    // A cascade of independently falling masonry, the earliest few
    // particles followed by a second, wider impact and rolling grit.
    bits(Brick,28,.031f,.68f,.51f);
    for(int i=0;i<7;i++){
     float t=.051f+.163f*i+range(.003f,.083f);
     body(t,range(.57f,1.41f),range(.26f,.63f));
     bits(i&1?Stone:Earth,9,t,.31f,.34f);
    }
    packet(.315f,.131f,.523f,37,360,1.07f,.37f);
    break;
   default:break;
  }
 }
