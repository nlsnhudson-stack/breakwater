H win,dc,rcx,opengl,faultDialog;
int W=1600,Ht=900;
bool quitFlag,isTest,fullScreen;
bool keys[256],pressed[256];
int wheelTicks,mouseX,mouseY,dragX,dragY;
bool dragging,hitClick,bigClick,mouseFiring,captured06; // captured: the mouse looks about
void requestQuit(){
 quitFlag=true;
 // Remove the last presented frame immediately, before any driver cleanup.
 if(win)ShowWindow(win,0);
}
L windowProc(H h,U msg,Q wp,L lp){
 switch(msg){
 case 16:requestQuit();return 0;
 case 2:quitFlag=true;return 0;
 case 8:memset(keys,0,sizeof keys);memset(pressed,0,sizeof pressed);dragX=dragY=wheelTicks=0;mouseFiring=hitClick=bigClick=dragging=false;break;
 case 20:return 1;
 case 256: if(wp<256){if(!keys[wp])pressed[wp]=true;keys[wp]=true;}return 0;
 case 257: if(wp<256)keys[wp]=false;return 0;
 case 512:{int x=(short)lp,y=(short)(lp>>16);if(dragging&&!captured06&&(wp&2)){dragX+=x-mouseX;dragY+=y-mouseY;}mouseX=x;mouseY=y;return 0;}
 case 513:mouseX=(short)lp;mouseY=(short)(lp>>16);hitClick=mouseFiring=true;return 0;
 case 514:mouseFiring=false;return 0;
 case 516:dragging=true;return 0;
 case 517:dragging=false;return 0;
 case 519:mouseX=(short)lp;mouseY=(short)(lp>>16);bigClick=true;return 0;
 case 522:wheelTicks+=(short)(wp>>16)/120;return 0;
 }
 return DefWindowProcA(h,msg,wp,lp);
}
void* glproc(const char*name){void*f=wglGetProcAddress(name);if((Q)f<=3||f==(H)-1)f=GetProcAddress(opengl,name);if(!f)logline("GL missing %s",name);return f;}
void(*useShader)(U);void(*bindArray)(U);void(*bindFbo)(U,U);void(*activeUnit)(U);
void (*startQ)(U,U),(*endQ)(U),(*makeQ)(int,U*),(*getQ)(U,U,Q*);U timeQueries[8];
using Fence=void*;
Fence (*fenceSync)(U,U);U (*waitSync)(Fence,U,Q);void(*freeSync)(Fence);
Fence prevFrame;
int fonts[3],hudScale;int (*swapInterval)(int);
bool screen(){
 SetProcessDPIAware();int sw=GetSystemMetrics(0),sh=GetSystemMetrics(1);
 fullScreen=opt("--fullscreen")!=nullptr;
 W=option("--width=",fullScreen?sw:(sw>1920?1920:int(sw*.85f)));Ht=option("--height=",fullScreen?sh:W*9/16);
 if(W<320||Ht<180||W>8192||Ht>8192)fail("screen dimensions");
 U style=fullScreen||isTest?0x80000000u:0xcf0000u;
 H inst=GetModuleHandleA(nullptr);
 WC wc={32,windowProc,0,0,inst,nullptr,LoadCursorA(nullptr,(const char*)32512),nullptr,nullptr,"Breakwater"};
 if(!RegisterClassA(&wc))fail("window class");
 Rect q={0,0,W,Ht};AdjustWindowRect(&q,style,0);
 win=CreateWindowExA(0,wc.name,"Breakwater"
#ifdef TEST_NATIVE06
 "    |    TEST recording"
#endif
 ,style,isTest?0:(sw-W)/2,isTest?0:(sh-Ht)/2,q.w-q.x,q.h-q.y,nullptr,nullptr,inst,nullptr);
 if(!win)fail("create window");dc=GetDC(win);opengl=LoadLibraryA("opengl32.dll");
 PFD p={};p.size=sizeof p;p.version=1;p.flags=0x25;p.bits=32;p.depth=24;p.stencil=8;
 int pix=ChoosePixelFormat(dc,&p);if(!pix||!SetPixelFormat(dc,pix,&p))fail("pixel format");
 rcx=wglCreateContext(dc);if(!rcx||!wglMakeCurrent(dc,rcx))fail("context");
 using NewCtx=H(*)(H,H,const int*);
 NewCtx create=(NewCtx)glproc("wglCreateContextAttribsARB");
 int attrs[]={0x2091,4,0x2092,5,0x9126,2,0};
 if(create){H next=create(dc,nullptr,attrs);if(next){wglMakeCurrent(nullptr,nullptr);wglDeleteContext(rcx);rcx=next;if(!wglMakeCurrent(dc,rcx))fail("GL 4.5");}}
 swapInterval=(int(*)(int))glproc("wglSwapIntervalEXT");if(swapInterval)swapInterval(isTest||opt("--uncapped")?0:1);
 GetClientRect(win,&q);W=q.w;Ht=q.h;
 logline("ADAPTER %s | %s | %s | %d x %d | test %d",glGetString(0x1f00),glGetString(0x1f01),glGetString(0x1f02),W,Ht,isTest);
 if(isTest&&(W!=option("--width=",W)||Ht!=option("--height=",Ht)))fail("wrong size");
 if(!glproc("glCreateShader"))fail("OpenGL modern desktop context required");
 #define LOAD(fun,str) fun=(decltype(fun))glproc(str);if(!fun)fail(str)
 LOAD(useShader,"glUseProgram");LOAD(bindArray,"glBindVertexArray");LOAD(bindFbo,"glBindFramebuffer");LOAD(activeUnit,"glActiveTexture");
 LOAD(makeQ,"glGenQueries");LOAD(startQ,"glBeginQuery");LOAD(endQ,"glEndQuery");LOAD(getQ,"glGetQueryObjectui64v");
 LOAD(fenceSync,"glFenceSync");LOAD(waitSync,"glClientWaitSync");LOAD(freeSync,"glDeleteSync");
 #undef LOAD
 makeQ(8,timeQueries);
 hudScale=(sw>=3200||W>=3200)?2:1;
 for(int j=0;j<3;j++){
  H face=CreateFontA(-hudScale*(j==0?16:j==1?21:31),0,0,0,j?700:500,0,0,0,1,0,0,4,0,"Segoe UI");
  H old=SelectObject(dc,face);
  fonts[j]=glGenLists(128);wglUseFontBitmapsA(dc,0,128,fonts[j]);
  SelectObject(dc,old);DeleteObject(face);
 }
 while(glGetError()){}
 return true;
}
static U displayStyle(bool full){return (full?0x80000000u:0xcf0000u)|0x10000000u;}
void toggleFull(){
 fullScreen=!fullScreen;
 int sw=GetSystemMetrics(0),sh=GetSystemMetrics(1);U style=displayStyle(fullScreen);
 const bool visible=!isTest||opt("--test-display");
 if(visible)ShowWindow(win,9);else style&=~0x10000000u;
 SetWindowLongPtrA(win,-16,style);SetWindowPos(win,nullptr,fullScreen?0:sw/12,fullScreen?0:sh/12,fullScreen?sw:sw*5/6,fullScreen?sh:sh*5/6,visible?0x64:0x24);
 Rect client;if(GetClientRect(win,&client)&&client.w>0&&client.h>0){W=client.w;Ht=client.h;}
}
void pump(){
 Msg m;while(PeekMessageA(&m,nullptr,0,0,1)){if(m.msg==18){requestQuit();break;}TranslateMessage(&m);DispatchMessageA(&m);if(quitFlag)break;}
 if(quitFlag)return;
 Rect q;GetClientRect(win,&q);W=q.w;Ht=q.h;
}
void closeScreen(){
 requestQuit();
 if(rcx){wglMakeCurrent(nullptr,nullptr);wglDeleteContext(rcx);rcx=nullptr;}
 if(dc&&win){ReleaseDC(win,dc);dc=nullptr;}
 if(win){DestroyWindow(win);win=nullptr;}
 logline("EXIT window and graphics closed");
}
void paint2d(){
 bindFbo(0x8d40,0);useShader(0);bindArray(0);activeUnit(0x84c0);glDisable(0xde1);glDisable(0xb71);glDisable(0xb44);glDisable(0xc11);
 glEnable(0xbe2);glBlendFunc(0x302,0x303);glViewport(0,0,W,Ht);
 glMatrixMode(0x1701);glLoadIdentity();glOrtho(0,W/hudScale,Ht/hudScale,0,-1,1);glMatrixMode(0x1700);glLoadIdentity();
}
void color(U c,float a=1){glColor4f((c>>16)/255.f,((c>>8)&255)/255.f,(c&255)/255.f,a);}
void quad(int x,int y,int w,int h,U c,float a=1){color(c,a);glBegin(7);glVertex2f(x,y);glVertex2f(x+w,y);glVertex2f(x+w,y+h);glVertex2f(x,y+h);glEnd();}
void label(int x,int y,const char*text,int font=0,U c=0xffffff){color(c);glListBase(fonts[font]);glRasterPos2f(x,y);glCallLists((int)strlen(text),0x1401,text);}
void capture(const char*file){
 B h[18]={};h[2]=2;h[12]=W;h[13]=W>>8;h[14]=Ht;h[15]=Ht>>8;h[16]=24;
 int stride=(W*3+3)&~3;B *data=make<B>(Ht*stride);glReadPixels(0,0,W,Ht,0x80e0,0x1401,data);
 H f=openf(file,true);if(!valid(f)||!put(f,h,18))fail("capture");
 int min=255,max=0;for(int i=0;i<Ht*stride;i+=13){if(data[i]<min)min=data[i];if(data[i]>max)max=data[i];}
 if(W*3==stride){if(!put(f,data,Ht*stride))fail("capture data");}else for(int i=0;i<Ht;i++)if(!put(f,data+i*stride,W*3))fail("capture row");
 closef(f);dealloc(data);logline("CAPTURE %s range %d..%d",file,min,max);
}
