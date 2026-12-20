// Timing only. All simulation counters are collected on the owner thread.
namespace Monitor06 {
struct Stats {
 double structure,advance,index,solve,physics,traffic,cull,scene,sound;
 int contacts,bursts,steps;
};
static Stats frame;
static void startLog(){
 struct Date {unsigned short year,month,weekday,day,h,m,s,ms;} date{};
 auto local=(void(*)(Date*))GetProcAddress(GetModuleHandleA("kernel32.dll"),"GetLocalTime");
 if(local)local(&date);
 char stamp[100],backup[180];
 sprintf(stamp,"%04d-%02d-%02d_%02d-%02d-%02d_%u",date.year,date.month,date.day,date.h,date.m,date.s,GetCurrentProcessId());
 const char* file="TEST.log";
 H old=openf(file);bool full=valid(old)&&GetFileSize(old,nullptr)>=32*1024*1024;closef(old);
 sprintf(backup,"TEST-%s.log",stamp);
 if(full)MoveFileExA(file,backup,0);
 // FILE_APPEND_DATA / OPEN_ALWAYS. Never truncate earlier play sessions.
 logFile=CreateFileA(file,4,1,nullptr,4,128,nullptr);
 if(!valid(logFile))logFile=CreateFileA(backup,4,1,nullptr,1,128,nullptr);
 logline("\nSESSION native=0.7 mode=TEST local=%s build=07CABIN",stamp);
}
}
