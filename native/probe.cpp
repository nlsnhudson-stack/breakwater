#include "win.h"
#include "screen.inc"
#include "city.inc"
#include "renderer.inc"
namespace Phys{void draw(){}}
extern "C" void mainCRTStartup(){
 initApp();isTest=true;Jobs::init();screen();loadCity();
 V eye={481,10,1416};V dir=norm(V{549,18,1348}-eye);V side=norm(cross(dir,{0,1,0}));Camera cam={eye,dir,side,cross(side,dir),.6f,16.f/9};
 for(int i=0;i<4;i++){double t=now();for(int j=0;j<40;j++)collect(cam);
 logline("cull x40 %.2f ms count %d workers %d",1000*(now()-t),submitted,Jobs::peak);}
 if(!Render::init())fail("Renderer");Render::frame(cam,W,Ht,visible,submitted,events,0,0);paint2d();quad(0,20,150,15,0xFFB858);label(45,95,"London engine",2);capture("test.tga");logline("GL error %X",glGetError());ExitProcess(0);
}

