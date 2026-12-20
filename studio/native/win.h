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
SYS H CreateWindowExA(U,const char*,const char*,U,int,int,int,int,H,H,H,H);
SYS L DefWindowProcA(H,U,Q,L);
SYS int ShowWindow(H,int),DestroyWindow(H),GetSystemMetrics(int);
SYS H GetDC(H),GetForegroundWindow();
SYS int ReleaseDC(H,H);
SYS H LoadCursorA(H,const char*);
SYS int PeekMessageA(Msg*,H,U,U,U),TranslateMessage(Msg*),GetClientRect(H,Rect*);
SYS L DispatchMessageA(Msg*);
SYS short GetAsyncKeyState(int),GetKeyState(int);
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
 logFile=openf(opt("--studio-live=")?"studio-view.log":opt("--physics")?"physics.log":opt("--test")?"profile.log":"London.log",true);
 #endif
 L t;QueryPerformanceFrequency(&t);freq=1./t;logline("BREAKWATER | London native build | x64");
}
namespace Jobs{
double joinWall;
struct alignas(128) Lane{H gate,thread;int done;};
Lane team[16];int n=1;int seq,total,grain,cursor,limit,active,peak,batches,blocks;void(*work)(int,int);
void consume(){
 int chunk=__atomic_fetch_add(&cursor,grain,__ATOMIC_RELAXED);
 if(chunk>=total)return;
 int live=__atomic_add_fetch(&active,1,__ATOMIC_RELAXED);
 int flag=__atomic_load_n(&peak,__ATOMIC_RELAXED);
 while(flag<live&&!__atomic_compare_exchange_n(&peak,&flag,live,true,__ATOMIC_RELAXED,__ATOMIC_RELAXED)){}
 do{work(chunk,chunk+grain<total?chunk+grain:total);chunk=__atomic_fetch_add(&cursor,grain,__ATOMIC_RELAXED);}while(chunk<total);
 __atomic_sub_fetch(&active,1,__ATOMIC_RELAXED);
}
U worker(H p){
 auto& lane=*(Lane*)p;
 for(;;){
  WaitForSingleObject(lane.gate,0xffffffff);
  int id=__atomic_load_n(&seq,__ATOMIC_ACQUIRE);
  consume();
  __atomic_store_n(&lane.done,id,__ATOMIC_RELEASE);
 }
}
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
 if(chunks<32&&size>8)size=8;
 ++batches;blocks+=chunks;
 total=count;cursor=0;grain=g;work=fn;limit=size;
 int id=__atomic_add_fetch(&seq,1,__ATOMIC_RELEASE);
 for(int i=1;i<size;i++)SetEvent(team[i].gate);
 consume();
 double top=now();
 for(int i=1;i<size;i++){int spins=0;while(__atomic_load_n(&team[i].done,__ATOMIC_ACQUIRE)!=id){__builtin_ia32_pause();if(++spins==2000){SwitchToThread();spins=0;}}}
 joinWall+=now()-top;
}

