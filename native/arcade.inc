// Keyboard, pointer and stick share the same sector-to-tool mapping.
int wheelOwner,sector;
constexpr int toolCount=Toy::size;
constexpr float arc=6.28318531f/toolCount;
void chooseWheel(int who){
 wheelOwner=who;sector=who?Toy::guestSelected:Toy::selected;
 lastX=mouseX;lastY=mouseY;open(WHEEL);
}
void dial(){
 if(pressed[27]||tap(8192)||tap(16)){open(NONE);return;}
 float dx=axisPad(pad.rx),dy=-axisPad(pad.ry);
 if(dx*dx+dy*dy<.1f){dx=axisPad(pad.lx);dy=-axisPad(pad.ly);}
 bool pointing=mouseX!=lastX||mouseY!=lastY||hitClick;
 if(pointing){
  dx=(mouseX-W*.5f)*900/Ht;dy=(mouseY-Ht*.5f)*900/Ht;lastX=mouseX;lastY=mouseY;
 }
 float mag=dx*dx+dy*dy;
 if(mag>(pointing?95*95:.1f))sector=(fl(atan2f(dx,-dy)/arc+.5f)+toolCount)%toolCount;
 int change=(pressed[39]||pressed[40]||tap(8)||tap(2))-(pressed[37]||pressed[38]||tap(4)||tap(1))-wheelTicks;
 sector=(sector+change+toolCount*100)%toolCount;
 if(hitClick||pressed[13]||tap(4096)||tap(512)||pressed[wheelOwner?117:116]||pressed['Q']){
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
  text(x+295*sinf(a),y-295*cosf(a)+7,Toy::names[i],21,hi?ink:paper,COND,1,108);
 }
 text(x,y-59,wheelOwner?"PLAYER 02    /    KIT":"PLAYER 01    /    KIT",15,pale,MONO,1);
 text(x,y+5,Toy::names[sector],43,Toy::palette[sector],COND,1,280);
 const char* info[]={"Fine material cut","Open a hole","Delayed burst","Timed burst","Bouncing tea","Five ducks","Colour burst","RT place / Right release","RT place / Right release","Fan of chips","Overhead burst","Four beats","Uncrewed Atlas 90","Three rolling waves","Five petals and a core"};
 text(x,y+45,info[sector],21,pale,BODY,1);
 text(x,y+406,"Stick or arrows    Choose      /      Cross, R1 or Enter    Equip      /      Circle or Esc    Cancel",18,paper,BODY,1);
}
