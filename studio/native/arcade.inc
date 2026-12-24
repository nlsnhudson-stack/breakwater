// Keyboard, pointer and stick share the same sector-to-tool mapping.
int wheelOwner,sector;
static bool adjusting;
static int draft;
static double repeatDamage;
static int heldDamage;
static bool waitForCentre;
static float wheelX(){return float(mouseX-(localPanel()?owner*W/2:0))*widthUI/(localPanel()?W/2:W);}
static float wheelY(){return float(mouseY)*heightUI/Ht;}
constexpr int toolCount=Toy::size;
constexpr float arc=6.28318531f/toolCount;
void chooseWheel(int who){
 adjusting=false;heldDamage=0;waitForCentre=false;owner=wheelOwner=who;sector=who?Toy::guestSelected:Toy::selected;
 if(mapMode)sector=Arsenal::index(sector);
 lastX=mouseX;lastY=mouseY;open(WHEEL);
}
void dial(){
 bool inside=!localPanel()||(mouseX>=owner*W/2&&mouseX<(owner+1)*W/2);
 bool cancel=pressed[27]||tap(8192)||tap(16),accept=pressed[13]||tap(4096);
 if(adjusting){
  if(cancel){adjusting=false;waitForCentre=true;return;}
  int step=int(tap(8)||tap(1)||pressed[39]||pressed[38])-int(tap(4)||tap(2)||pressed[37]||pressed[40]);
  float stick=axisPad(pad.lx);if(ab(axisPad(pad.rx))>ab(stick))stick=axisPad(pad.rx);
  if(ab(stick)<.28f)waitForCentre=false;
  int held=waitForCentre?0:stick>.45f?1:stick<-.45f?-1:0;
  if(held&&(held!=heldDamage||now()>=repeatDamage)){
   if(!step)step=held;
   repeatDamage=now()+(held!=heldDamage?.30:.078);
  }
  heldDamage=held;
  draft=int(clamp(float(draft+5*(step+wheelTicks)),25,200));
  if(tap(16384)||pressed['R'])draft=100;
  if(hitClick&&inside&&ab(wheelY()-heightUI*.5f-32)<32&&ab(wheelX()-widthUI*.5f)<272)
   draft=25+5*int(clamp((wheelX()-widthUI*.5f+260)*35/520+.5f,0,35));
  if(accept||(hitClick&&inside&&ab(wheelY()-heightUI*.5f-116)<26&&ab(wheelX()-widthUI*.5f)<248)){
   Toy::damage[wheelOwner][sector]=draft;
   adjusting=false;waitForCentre=true;
  }
  return;
 }
 if(sector!=12&&(tap(32768)||pressed['D'])){
  draft=Toy::power(wheelOwner,sector);heldDamage=0;adjusting=waitForCentre=true;return;
 }
 if(cancel){open(NONE);return;}
 float dx=axisPad(pad.rx),dy=-axisPad(pad.ry);
 if(dx*dx+dy*dy<.1f){dx=axisPad(pad.lx);dy=-axisPad(pad.ly);}
 if(dx*dx+dy*dy<.07f)waitForCentre=false;
 if(waitForCentre)dx=dy=0;
 bool pointing=inside&&(mouseX!=lastX||mouseY!=lastY||hitClick);
 if(pointing){
  dx=wheelX()-widthUI*.5f;dy=wheelY()-heightUI*.5f;lastX=mouseX;lastY=mouseY;
 }
 float mag=dx*dx+dy*dy;
 if(mag>(pointing?95*95:.1f))sector=(fl(atan2f(dx,-dy)/arc+.5f)+toolCount)%toolCount;
 int change=(pressed[39]||pressed[40]||tap(8)||tap(2))-(pressed[37]||pressed[38]||tap(4)||tap(1))-wheelTicks;
 sector=(sector+change+toolCount*100)%toolCount;
 if((hitClick&&inside)||accept||tap(512)||pressed[wheelOwner?117:116]||pressed['Q']){
  (wheelOwner?Toy::guestSelected:Toy::selected)=sector;
  notice(Toy::names[sector]);open(NONE);
 }
}
void wheelPaint(){
 float x=widthUI*.5f,y=heightUI*.5f;
 quad(0,0,int(widthUI+1),int(heightUI+1),0x06121f,.52f);
 auto ring=[&](float from,float to,float lo,float hi,U c,float opacity){
  color(c,opacity);glBegin(7);
  for(int j=0;j<24;j++){
   float a=from+(to-from)*j/24,b=from+(to-from)*(j+1)/24;
   glVertex2f(x+lo*sinf(a),y-lo*cosf(a));glVertex2f(x+hi*sinf(a),y-hi*cosf(a));
   glVertex2f(x+hi*sinf(b),y-hi*cosf(b));glVertex2f(x+lo*sinf(b),y-lo*cosf(b));
  }
  glEnd();
 };
 ring(0,6.28318531f,0,165,0x081827,.97f);
 for(int i=0;i<toolCount;i++){
  float a=i*arc,l=a-.486f*arc,r=a+.486f*arc;
  bool hi=i==sector;float outer=hi?367:354;
  U c=Toy::palette[i];ring(l,r,174,outer,hi?c:0x102638,.965f);ring(l,r,outer-6,outer,c,1);
  char num[12];sprintf(num,"%02d",i+1);
  text(x+217*sinf(a),y-217*cosf(a)+5,num,17,hi?ink:c,MONO,1);
  text(x+295*sinf(a),y-295*cosf(a)+6,Toy::names[i],20,hi?ink:paper,COND,1,91);
 }
 text(x,y-59,wheelOwner?"PLAYER 02    /    KIT":"PLAYER 01    /    KIT",15,pale,MONO,1);
 text(x,y+5,Toy::names[sector],43,Toy::palette[sector],COND,1,280);
 const char* info[]={"Fine material cut","Open a hole","Delayed burst","Timed burst","Bouncing tea","Five ducks","Colour burst","RT place / Right release","RT place / Right release","Fan of chips","Overhead burst","Four beats","Uncrewed Atlas 90","Three rolling waves","Five petals and a core","Hold RT / R2 for small chips","Three rising pops","Six petals in sequence"};
 static_assert(sizeof(info)/sizeof(*info)==toolCount);
 text(x,y+42,info[sector],19,pale,BODY,1,278);
 char line[100];sprintf(line,"DAMAGE   %d%%",Toy::power(wheelOwner,sector));
 text(x,y+84,sector==12?"FIXED DAMAGE":line,20,Toy::palette[sector],MONO,1);
 text(x,y+397,sector==12?"Plane run uses fixed aircraft damage":"Triangle / Y   Adjust damage     |     D   Keyboard",22,peach,BODY,1,714);
 text(x,y+430,"Stick / D-pad   Choose      Cross / A   Equip      Circle / B   Cancel",19,paper,BODY,1,735);
 if(adjusting){
  quad(0,0,int(widthUI+1),int(heightUI+1),0x020b14,.69f);
  quad(x-322,y-177,644,354,0x0b1c29);U c=Toy::palette[sector];
  quad(x-322,y-177,644,4,c);
  sprintf(line,"P%d     /     %s",wheelOwner+1,Toy::names[sector]);
  text(x,y-126,line,21,c,MONO,1);
  text(x-261,y-48,"DAMAGE",54,paper,COND);
  sprintf(line,"%d%%",draft);text(x+260,y-48,line,56,c,COND,2);
  float t=(draft-25)/175.f;
  quad(x-260,y+26,520,12,0x3b5164);quad(x-260,y+26,int(t*520),12,c);
  quad(x-260+int(520*75/175.f),y+19,2,26,pale);quad(x-268+int(520*t),y+15,16,34,paper);
  text(x-260,y+73,"25%",17,pale,MONO);text(x+260,y+73,"200%",17,pale,MONO,2);
  text(x,y+73,"Stick / D-pad    Adjust     Square / X    Reset",17,pale,BODY,1,378);
  quad(x-248,y+94,496,46,c);
  text(x,y+124,"Cross / A    Accept       |       Circle / B    Cancel",20,ink,BODY,1,456);
 }
}
