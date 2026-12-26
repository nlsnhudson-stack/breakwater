// What the checks of the menus share.
namespace MenuQA {
using BellQA::check;
static void menuShot(const char* label){
 Menu::renderMenu();char path[96];sprintf(path,"bell-%s.tga",label);capture(path);
 check(!glGetError()&&SwapBuffers(dc),"catalogue graphics");
}
// Click the rendered centre of the actual button through the game's menu
// handler. These are local input fields in --test, never OS mouse events.
static void clickMenu(int id){
 Menu::paint();
 for(int i=0;i<Menu::count;i++){
  auto b=Menu::list[i];if(b.id!=id)continue;
  mouseX=int((b.x+.5f*b.w)*W/Menu::widthUI);mouseY=int((b.y+.5f*b.h)*Ht/Menu::heightUI);
  hitClick=true;Menu::handle();consume();return;
 }
 fail("missing menu button");
}
}
