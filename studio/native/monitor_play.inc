namespace Monitor06 {
// GPU times are matched to their original frame eight frames later.
// Only read completed queries. A late result is missing (-1), never a stall.
struct Sample {
 int number;bool gpu;
 char text[1400];
};
static Sample samples[8];
static char buffer[32768];static int size,frames,hitches;
static double start,lastWrite,peak;
static bool recording;
static void flush(){
 if(size&&valid(logFile)&&!put(logFile,buffer,size)){
  recording=false;
  SetWindowTextA(win,"Breakwater TEST | log write failed");
 }
 size=0;lastWrite=now();
}
static void add(const char* line){
 int n=int(strlen(line));
 if(size+n+1>int(sizeof buffer))flush();
 memcpy(buffer+size,line,n);size+=n;buffer[size++]='\n';
}
static void retire(Sample& r){
 if(!r.number)return;
 double gpu=-1;
 if(r.gpu){
  Q ready=0,result=0;U id=timeQueries[(r.number-1)&7];
  getQ(id,0x8867,&ready);
  if(ready){getQ(id,0x8866,&result);gpu=result*.000001;}
 }
 sprintf(r.text+strlen(r.text),",%.3f",gpu);
 add(r.text);r.number=0;
}
static void begin(){
 recording=valid(logFile);
 if(!recording)SetWindowTextA(win,"Breakwater TEST | log unavailable");
 start=lastWrite=now();
 logline("TEST_BEGIN build=07CABIN width=%d height=%d vsync=%d hidden_check=%d",W,Ht,!isTest&&!opt("--uncapped"),int(isTest));
 logline("type,frame,seconds,frame_ms,input_ms,ticks_ms,physics_ms,structure_cuts_ms,advance_ms,index_ms,solve_ms,traffic_ms,aim_ms,visibility_ms,scene_ms,audio_ms,present_ms,trigger_ms,worker_wait_ms,steps,debt_ms,tick,moving,sleeping,parts,towers,contacts,struct_queue,cut_queue,edits,affected,events,draw_rows,split,paused,slow,replay,mode,menu,focus,width,height,camera_x,camera_y,camera_z,kit1,kit2,owner,weather,gpu_ms");
}
static void finish(){
 for(int i=0;i<8;i++)retire(samples[(frames+i)&7]);
 flush();
 logline("TEST_END frames=%d play_frames_over_33ms=%d worst_play_ms=%.3f seconds=%.3f",frames,hitches,peak,now()-start);
}
static void run(bool check){
 spot(3);Menu::open(Menu::HOME);
 if(!check)ShowWindow(win,5);
 begin();
 double last=now(),debt=0,sum=0;float fps=0;int n=0;
 while(!quitFlag){
  pump();
  if(quitFlag)break;
  if(!W||!Ht){flush();Sleep(50);last=now();continue;}
  double t=now(),delta=t-last;last=t;
  Sample& r=samples[frames&7];retire(r);
  Jobs::peak=Jobs::batches=Jobs::blocks=0;Jobs::joinWall=0;triggerCost=0;
  frame={};
  double inputStart=now();
  if(check){
   if(frames==4){Menu::open(Menu::NONE);spot(3);}
   if(frames==12)scenario(1);
   if(frames==87)toggleSplit();
   if(frames==99)toggleSplit();
   if(frames==110)Menu::open(Menu::HOME);
  }else input(mn(float(delta),.08f));
  if(quitFlag)break;
  double afterInput=now(),afterTick=afterInput,aim=0,present=0;
  Camera view={};int page=Menu::page;
  if(page&&!Menu::localPanel()){
   debt=0;Menu::renderMenu();
   double swap=now();SwapBuffers(dc);present=now()-swap;Sleep(8);
  }else{
   accumulate06(debt,delta);
   if(replay&&score){
    double until=now()+.066;
    do{
     if(Phys::moving==0&&!Phys::queuedStructure()&&!Phys::hasCutJobs()){
      int skip=Tape::limit(replayIndex<numEdits?edits[replayIndex].tick:stopTick)-simTick;
      simTick+=skip;Phys::frame+=skip;
     }
     replayCommands();if(!replay||!score)break;tick();frame.steps++;
    }while(now()<until);
    debt=0;
   }else{
    for(int i=0;!pause&&i<catchUp06&&debt>=1./60;i++){tick();frame.steps++;debt-=1./60;}
   }
   Phys::blend=clamp(float(debt*60),0,1);
   afterTick=now();view=getCamera();pointCamera(view,false);aim=now()-afterTick;
   startQ(0x88bf,timeQueries[frames&7]);
   render(view,true,fps,float(delta));
   endQ(0x88bf);
   double swap=now();SwapBuffers(dc);present=now()-swap;
   n++;sum+=delta;if(sum>.36){fps=n/float(sum);sum=0;n=0;}
  }
  double end=now(),ms=(end-t)*1000;
  if(!page){if(ms>33.333)++hitches;if(ms>peak)peak=ms;}
  r.number=++frames;r.gpu=!page;
  sprintf(r.text,
    "F,%d,%.4f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,"
    "%d,%.2f,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%.1f,%.1f,%.1f,%d,%d,%d,%d",
    frames,end-start,ms,(afterInput-inputStart)*1000,(afterTick-afterInput)*1000,
    frame.physics,frame.structure,frame.advance,frame.index,frame.solve,frame.traffic,aim*1000,
    frame.cull,frame.scene,frame.sound,present*1000,triggerCost,Jobs::joinWall*1000,
    frame.steps,debt*1000,simTick,Phys::moving,Phys::sleeping,Phys::pieces,Phys::towers,frame.contacts,
    Phys::queuedStructure(),Phys::Header::pending.n,numEdits,toolHits,frame.bursts,page?0:submitted,
    int(split),int(pause),int(slow),int(replay),user.mode,page,int(GetForegroundWindow()==win),W,Ht,
    view.eye.x,view.eye.y,view.eye.z,Toy::selected,Toy::guestSelected,focusOwner,Render::weather);
  if(end-lastWrite>.25||ms>50)flush();
  if(check&&frames>=118)break;
 }
 finish();
}
}
