#include "common.h"
#include <stdarg.h>
extern "C" {
int _fltused=0;
using H=void*;
using L=int64_t;
using WinFn=L(*)(H,U,Q,L);
struct WC{U style;WinFn proc;int cb1,cb2;H instance,icon,cursor,brush;const char*menu,*name;};
struct Rect{I x,y,w,h;};
struct Point{I x,y;};
struct Msg{H hwnd;U msg;Q wp;L lp;U time;Point pt;U priv;};
struct PFD{uint16_t size,version;U flags;B type,bits,r,rs,g,gs,b,bs,a,as,acc,ar,ag,ab,aa,depth,stencil,aux,layer,res;U mask,visible,damage;};
static_assert(sizeof(PFD)==40&&sizeof(WC)==72&&sizeof(Msg)==48);
#define SYS __declspec(dllimport)
SYS void ExitProcess(U);
SYS H VirtualAlloc(H,size_t,U,U);
SYS int VirtualFree(H,size_t,U);
SYS const char*GetCommandLineA();
SYS H CreateFileA(const char*,U,U,H,U,U,H);
SYS U GetFileSize(H,U*);
SYS int ReadFile(H,void*,U,U*,H);
SYS int WriteFile(H,const void*,U,U*,H);
SYS int FlushFileBuffers(H);
SYS int MoveFileExA(const char*,const char*,U);
SYS int CloseHandle(H);
SYS H GetModuleHandleA(const char*);
SYS H LoadLibraryA(const char*);
SYS H GetProcAddress(H,const char*);
SYS U GetModuleFileNameA(H,char*,U);
SYS int SetCurrentDirectoryA(const char*);
SYS int QueryPerformanceFrequency(L*),QueryPerformanceCounter(L*);
SYS U GetLastError();
SYS H CreateThread(H,size_t,U(*)(H),H,U,U*);
SYS int SwitchToThread();
SYS void Sleep(U);
SYS U GetCurrentThreadId(),GetCurrentProcessId();
SYS void GetSystemInfo(H);
SYS H CreateEventA(H,int,int,const char*);
SYS U WaitForSingleObject(H,U);
SYS int SetEvent(H);
SYS unsigned short RegisterClassA(WC*);
SYS L DialogBoxIndirectParamW(H,const void*,H,WinFn,L),SendMessageW(H,U,Q,L);
SYS H CreateWindowExW(U,const wchar_t*,const wchar_t*,U,int,int,int,int,H,H,H,H),SetFocus(H);
SYS int EndDialog(H,L),GetWindowTextW(H,wchar_t*,int);
SYS Q SetTimer(H,Q,U,H);
SYS int WideCharToMultiByte(U,U,const wchar_t*,int,char*,int,const char*,int*);
SYS H CreateWindowExA(U,const char*,const char*,U,int,int,int,int,H,H,H,H);
SYS L DefWindowProcA(H,U,Q,L);
SYS int ShowWindow(H,int),DestroyWindow(H),GetSystemMetrics(int);
SYS H GetDC(H),GetForegroundWindow();
SYS int ReleaseDC(H,H);
SYS H LoadCursorA(H,const char*);
SYS int PeekMessageA(Msg*,H,U,U,U),TranslateMessage(Msg*),GetClientRect(H,Rect*);
SYS L DispatchMessageA(Msg*);
SYS short GetAsyncKeyState(int),GetKeyState(int);
SYS int ShowCursor(int),SetCursorPos(int,int),ClientToScreen(H,Point*);
SYS int GetCursorPos(Point*),ScreenToClient(H,Point*),SetProcessDPIAware(),SetWindowTextA(H,const char*);
SYS L SetWindowLongPtrA(H,int,L);
SYS int SetWindowPos(H,H,int,int,int,int,U),AdjustWindowRect(Rect*,U,int);
SYS int ChoosePixelFormat(H,PFD*),SetPixelFormat(H,int,PFD*),SwapBuffers(H);
SYS H CreateFontA(int,int,int,int,int,U,U,U,U,U,U,U,U,const char*);
SYS H SelectObject(H,H);SYS int DeleteObject(H);
SYS H wglCreateContext(H),wglGetProcAddress(const char*);
SYS int wglMakeCurrent(H,H),wglDeleteContext(H),wglUseFontBitmapsA(H,U,U,U);
SYS void glFinish(),glFlush(),glReadPixels(int,int,int,int,U,U,void*),glGetIntegerv(U,int*);
SYS const B*glGetString(U);SYS U glGetError(),glGenLists(int);
SYS void glViewport(int,int,int,int),glDisable(U),glEnable(U),glBindTexture(U,U),glColor4f(float,float,float,float),glBegin(U),glEnd(),glVertex2f(float,float),glMatrixMode(U),glLoadIdentity(),glOrtho(double,double,double,double,double,double),glRasterPos2f(float,float),glListBase(U),glCallLists(int,U,const void*),glBlendFunc(U,U),glScissor(int,int,int,int),glClear(U),glClearColor(float,float,float,float);
int sprintf(char*,const char*,...),vsprintf(char*,const char*,va_list),sscanf(const char*,const char*,...),atoi(const char*);
double atof(const char*);
size_t strlen(const char*);
int strcmp(const char*,const char*);
char*strstr(const char*,const char*);
int memcmp(const void*,const void*,size_t);
void*memcpy(void*,const void*,size_t),*memset(void*,int,size_t),*memmove(void*,const void*,size_t);
void qsort(void*,size_t,size_t,int(*)(const void*,const void*));
}
constexpr H badhandle(){return nullptr;}
H logFile;
const char*args;
const char*opt(const char*arg){auto p=strstr(args,arg);return p?p+strlen(arg):nullptr;}
int option(const char*s,int def){auto p=opt(s);return p?atoi(p):def;}
bool valid(H f){return f&&f!=(H)(-1LL);}
H openf(const char*p,bool write=false){return CreateFileA(p,write?0x40000000:0x80000000,1,nullptr,write?2:3,128,nullptr);}
void closef(H f){if(valid(f))CloseHandle(f);}
bool put(H f,const void*p,U n){U w=0;return WriteFile(f,p,n,&w,nullptr)&&w==n;}
bool get(H f,void*p,U n){U w=0;return ReadFile(f,p,n,&w,nullptr)&&w==n;}
void logline(const char*fmt,...){if(!valid(logFile))return;char b[16384];va_list a;va_start(a,fmt);int n=vsprintf(b,fmt,a);va_end(a);b[n++]='\n';put(logFile,b,n);}
[[noreturn]] void fail(const char*what){logline("ERROR %s (%u)",what,GetLastError());ExitProcess(2);__builtin_unreachable();}
void* alloc(size_t n){void*m=VirtualAlloc(nullptr,n?n:1,0x3000,4);if(!m)fail("allocation");return m;}
void dealloc(void*p){if(p)VirtualFree(p,0,0x8000);}
template<typename T>T* make(int n){return (T*)alloc(sizeof(T)*(size_t)n);}
double freq;
double now(){L t;QueryPerformanceCounter(&t);return t*freq;}
#ifdef TEST_NATIVE06
#include "monitor_start.inc"
#endif
void initApp(){
 char path[1024];GetModuleFileNameA(nullptr,path,sizeof path);int i=(int)strlen(path)-1;while(i&&path[i]!='\\')i--;path[i]=0;SetCurrentDirectoryA(path);
 args=GetCommandLineA();
 #ifdef TEST_NATIVE06
 if(opt("--test")&&!opt("--tracecheck"))logFile=openf("profile.log",true);else Monitor06::startLog();
 #else
 logFile=openf(opt("--studio-live=")?"studio-view.log":opt("--physics")?"physics.log":opt("--test")?"profile.log":"Breakwater.log",true);
 #endif
 L t;QueryPerformanceFrequency(&t);freq=1./t;logline("BREAKWATER | x64");
}
namespace Jobs{
double joinWall;
struct alignas(128) Lane{H gate,thread;int dozing;};
Lane team[16];int n=1;int total,grain,active,peak,batches,blocks,wanted;void(*work)(int,int);
// Which job is out, how many pieces it has and the next one to be taken, all in
// one number: taking a piece and learning whose it is happens in a single step.
// So a job is over once its pieces are done, whoever did them. A thread that
// wakes late finds nothing left and holds nobody up.
alignas(128) Q ticket;alignas(128) int finished;
constexpr Q pieceBits=20,pieceMask=(Q(1)<<pieceBits)-1;
Q consume(){
 Q got=__atomic_fetch_add(&ticket,Q(1),__ATOMIC_ACQ_REL);
 if((got&pieceMask)>=((got>>pieceBits)&pieceMask))return got>>40;
 int live=__atomic_add_fetch(&active,1,__ATOMIC_RELAXED);
 int flag=__atomic_load_n(&peak,__ATOMIC_RELAXED);
 while(flag<live&&!__atomic_compare_exchange_n(&peak,&flag,live,true,__ATOMIC_RELAXED,__ATOMIC_RELAXED)){}
 do{
  const int from=int(got&pieceMask)*grain,to=total-from<grain?total:from+grain;
  work(from,to);__atomic_fetch_add(&finished,1,__ATOMIC_RELEASE);
  got=__atomic_fetch_add(&ticket,Q(1),__ATOMIC_ACQ_REL);
 }while((got&pieceMask)<((got>>pieceBits)&pieceMask));
 __atomic_sub_fetch(&active,1,__ATOMIC_RELAXED);
 return got>>40;
}
// Each one woken wakes two more, so nobody has to call them all.
void rouse(int who){
 const int most=__atomic_load_n(&wanted,__ATOMIC_RELAXED);
 for(int i=2*who+1;i<=2*who+2&&i<most;i++)if(__atomic_exchange_n(&team[i].dozing,0,__ATOMIC_SEQ_CST))SetEvent(team[i].gate);
}
U worker(H p){
 auto& lane=*(Lane*)p;const int who=int(&lane-team);Q seen=0;
 for(;;){
  // Pieces of work follow one another closely, and waking up takes longer than
  // most of them. Stay up for a moment before going to sleep.
  bool fresh=false;
  for(int k=0;k<5000&&!fresh;k++){fresh=(__atomic_load_n(&ticket,__ATOMIC_ACQUIRE)>>40)!=seen;if(!fresh)__builtin_ia32_pause();}
  if(!fresh){
   __atomic_store_n(&lane.dozing,1,__ATOMIC_SEQ_CST);
   // If a job came in just now, go to it. Whoever has rung the bell already
   // has to be waited for, or the next sleep would end at once.
   if((__atomic_load_n(&ticket,__ATOMIC_SEQ_CST)>>40)==seen||!__atomic_exchange_n(&lane.dozing,0,__ATOMIC_SEQ_CST))WaitForSingleObject(lane.gate,0xffffffff);
  }
  rouse(who);seen=consume();
 }
}
// One errand at a time, run on a thread of its own beside everything else.
struct alignas(128) Errand{H gate;int want,done;void(*fn)();};
Errand errand;
U runner(H){for(;;){WaitForSingleObject(errand.gate,0xffffffff);const int id=__atomic_load_n(&errand.want,__ATOMIC_ACQUIRE);if(id==errand.done)continue;errand.fn();__atomic_store_n(&errand.done,id,__ATOMIC_RELEASE);}}
// Waits for the last one to be finished.
void settle(){int spins=0;while(__atomic_load_n(&errand.done,__ATOMIC_ACQUIRE)!=errand.want){__builtin_ia32_pause();if(++spins==2000){SwitchToThread();spins=0;}}}
void send(void(*fn)()){settle();if(n<2){fn();return;}if(!errand.gate){errand.gate=CreateEventA(nullptr,0,0,nullptr);if(!errand.gate||!CreateThread(nullptr,1024*1024,runner,nullptr,0,nullptr))fail("errand");}errand.fn=fn;__atomic_add_fetch(&errand.want,1,__ATOMIC_RELEASE);SetEvent(errand.gate);}
void init(){
 U info[20]={};GetSystemInfo(info);int cpus=(int)info[8];n=(int)clamp(option("--workers=",cpus),1,16);
 logline("Logical processors %d. Worker cap %d",cpus,n);
 for(int i=1;i<n;i++){
  auto& t=team[i];t.gate=CreateEventA(nullptr,0,0,nullptr);t.thread=CreateThread(nullptr,1024*1024,worker,&t,0,nullptr);
  if(!t.thread||!t.gate)fail("worker");
 }
}
}
void parallel(int count,int g,void(*fn)(int,int)){
 if(count<=0)return;
 using namespace Jobs;
 if(g<=0)g=1;
 int chunks=(count+g-1)/g;
 int size=chunks<n?chunks:n;
 if(size<2){fn(0,count);return;}
 if(chunks>500000){g=count/400000+1;chunks=(count+g-1)/g;}
 if(chunks<32&&size>8)size=8;
 ++batches;blocks+=chunks;
 total=count;grain=g;work=fn;finished=0;__atomic_store_n(&wanted,size,__ATOMIC_RELAXED);
 const Q id=((ticket>>40)+1)&0xffffffu;
 __atomic_store_n(&ticket,id<<40|Q(chunks)<<pieceBits,__ATOMIC_SEQ_CST);
 rouse(0);consume();
 double top=now();
 int spins=0;while(__atomic_load_n(&finished,__ATOMIC_ACQUIRE)!=chunks){__builtin_ia32_pause();if(++spins==4000){SwitchToThread();spins=0;}}
 joinWall+=now()-top;
}
