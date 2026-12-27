// The player's fault key: d-pad left, or F12. It keeps what an agent needs to see
// the fault for itself: a picture, where everybody was, the last things done and a
// saved game of that moment. tools/faults.mjs gives each one a number.
namespace Live {namespace FaultKey {
static int asked,came;static double last=-9;
struct Date {unsigned short year,month,weekday,day,h,m,s,ms;};
static void ask(int who){if(asked||now()-last<1.)return;asked=who+1;last=now();}
static void say(H f,const char* fmt,...){char b[2048];va_list a;va_start(a,fmt);int n=vsprintf(b,fmt,a);va_end(a);b[n++]='\n';put(f,b,n);}
static void copyIn(H to,const char* path,U most){
 H f=CreateFileA(path,0x80000000u,3,nullptr,3,128,nullptr);if(!valid(f))return;
 U size=GetFileSize(f,nullptr);if(size>most)SetFilePointer(f,int(size-most),nullptr,0);else most=size;
 B b[4096];U got=0;while(most&&ReadFile(f,b,most<sizeof b?most:U(sizeof b),&got,nullptr)&&got){put(to,b,got);most-=got;}closef(f);
}
static void person(H f,int who){
 const User& u=who?guest:user;const char* doing=u.mode==2?"in a vehicle":u.mode==1?"on foot":"free camera";
 if(auto* a=Flight::aboard(who)){char s[96];sprintf(s,"%s the %s%s",a->pilot==who+1?"flying":"walking inside",Flight::name(a->model),a->crashed?", crashed":"");say(f,"player %d: %s at %.1f %.1f %.1f, going %.1f m/s, yaw %.2f pitch %.2f bank %.2f",who+1,s,a->p.x,a->p.y,a->p.z,len(a->v),a->yaw,a->pitch,a->bank);return;}
 if(!who&&Marine::active())doing="aboard a ship";if(Lifts::waiting(who))doing="in a lift";
 const int tool=who?Toy::guestSelected:Toy::selected;
 say(f,"player %d: %s at %.2f %.2f %.2f, yaw %.3f pitch %.3f, speed %.1f, tool %d, %s",who+1,doing,u.eye.x,u.eye.y,u.eye.z,u.yaw,u.pitch,u.v,tool,u.grounded?"standing on something":"in the air");
}
static void report(H f,const Date& d,const Camera& c,float fps){
 say(f,"time: %04d-%02d-%02d %02d:%02d:%02d",d.year,d.month,d.day,d.h,d.m,d.s);say(f,"map: %s %08x",mapMode?worldName:"street",mapIdentity());
 say(f,"asked by: player %d",asked);person(f,0);if(split)person(f,1);
 say(f,"camera: %.2f %.2f %.2f  %.2f %.2f %.2f  %.3f",c.eye.x,c.eye.y,c.eye.z,c.eye.x+20*c.dir.x,c.eye.y+20*c.dir.y,c.eye.z+20*c.dir.z,c.tanHalfY);
 V n;float far=385;const int row=ray(c.eye,c.dir,far,n);const V at=c.eye+c.dir*far;
 if(far<384)say(f,"looking at: %.2f %.2f %.2f, %.1f m away, row %d, building %d",at.x,at.y,at.z,far,row,row>=0?int(boxes[row].group/100):0);else say(f,"looking at: nothing within 385 m");
 say(f,"state: tick %d, %s%s%spage %d, %.0f fps, %dx%d, %d edits, %d loose pieces, %d moving",simTick,pause?"paused, ":"",slow?"slow motion, ":"",split?"two players, ":"",Menu::page,fps,W,Ht,numEdits,Phys::pieces,Phys::moving);
 for(int i=0;i<Flight::totalPlanes();i++){auto& a=Flight::at(i);if(a.exists&&len(a.p-c.eye)<1500)say(f,"plane %d: %s at %.1f %.1f %.1f, %.0f m away, %s, going %.1f m/s, %d holes, turned %.2f %.2f %.2f",i,Flight::name(a.model),a.p.x,a.p.y,a.p.z,len(a.p-c.eye),a.crashed?"crashed":a.grounded?"on the ground":"flying",len(a.v),a.tears,a.yaw,a.pitch,a.bank);}
 say(f,"\nLast things done to the world (tick, kind, mode, place, strength):");
 for(int i=numEdits>12?numEdits-12:0;i<numEdits;i++){auto& e=edits[i];say(f," %d kind %d mode %d at %.1f %.1f %.1f strength %.2f",e.tick,e.id,e.mode,e.p.x,e.p.y,e.p.z,e.strength);}
}
// Called once the picture is drawn and before it is shown.
static void take(const Camera& c,float fps){
 if(!asked)return;
 auto k=GetModuleHandleA("kernel32.dll");auto clock=(void(*)(Date*))GetProcAddress(k,"GetLocalTime");auto folder=(int(*)(const char*,void*))GetProcAddress(k,"CreateDirectoryA");
 Date d{};if(clock)clock(&d);char dir[80],p[120];sprintf(dir,"faults/%04d-%02d-%02d_%02d-%02d-%02d",d.year,d.month,d.day,d.h,d.m,d.s);
 if(folder){folder("faults",nullptr);folder(dir,nullptr);}
 sprintf(p,"%s/report.partial",dir);H f=openf(p,true);if(!valid(f)){asked=0;notice("The fault could not be saved");return;}
 double t=now(),took[3];report(f,d,c,fps);took[0]=now()-t;t=now();
 say(f,"\nBuild:");copyIn(f,"built.txt",400);say(f,"\nEnd of the log:");copyIn(f,isTest?"profile.log":"Breakwater.log",6000);
 char path[120];sprintf(path,"%s/picture.tga",dir);capture(path);took[1]=now()-t;t=now();
 char names[3][120];const char* ends[]={"bin","bak","tmp"};for(int i=0;i<3;i++)sprintf(names[i],"%s/game.%s",dir,ends[i]);
 const bool kept=!replay&&saveTo({names[0],names[1],names[2]});say(f,"\nsaved game: %s",kept?"yes":"no");closef(f);
 // The name changes last, so half a fault is never picked up.
 sprintf(path,"%s/report.txt",dir);MoveFileExA(p,path,9);
 char s[80];sprintf(s,"Fault saved    /    %02d:%02d",d.h,d.m);notice(s);took[2]=now()-t;logline("FAULT %s saved game %d; report %.0f picture %.0f game %.0f ms",dir,int(kept),1000*took[0],1000*took[1],1000*took[2]);asked=0;came++;
}
}
}
