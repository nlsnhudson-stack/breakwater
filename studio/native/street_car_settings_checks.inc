// Validate physical preference storage only in the isolated QA directory.
// Toggling during a game must not reset the vehicle or modify the save.
static void carSettingsChecks(){
 check(isTest&&opt("--bell-car-settings")&&!funCarMode,"default fun driving off");
 visitStreet();Menu::open(Menu::HOME);Menu::act(Menu::OPTIONS);
 Menu::renderMenu();
 check(Menu::page==Menu::SETTINGS&&Menu::count&&Menu::list[0].id==Menu::FUN_CAR_T,"title settings button");
 if(funCarMode)Menu::act(Menu::FUN_CAR_T);
 capture("bell-car-settings-off.tga");SwapBuffers(dc);
 Menu::act(Menu::FUN_CAR_T);check(funCarMode&&!Menu::prefsFailed,"toggle fun car on");
 funCarMode=false;Menu::readBellPrefs(true);check(funCarMode,"restore fun car on");
 Menu::act(Menu::BACK);check(Menu::page==Menu::HOME,"settings return to title");
 start();streetSelectCar(0);tick();eventCount=0;
 check(funCarMode&&user.mode==2,"preference carries into Bell Street");
 auto at=user.eye;int count=numEdits;
 Menu::open(Menu::PAUSE);Menu::act(Menu::OPTIONS);Menu::renderMenu();
 check(Menu::page==Menu::SETTINGS&&Menu::count&&Menu::list[0].id==Menu::FUN_CAR_T,"pause settings button");
 capture("bell-car-settings-on.tga");SwapBuffers(dc);
 Menu::act(Menu::FUN_CAR_T);check(!funCarMode&&!Menu::prefsFailed,"toggle fun car off");
 funCarMode=true;Menu::readBellPrefs(true);check(!funCarMode,"restore fun car off");
 Menu::act(Menu::BACK);check(Menu::page==Menu::PAUSE,"settings return to pause");
 Menu::act(Menu::RESUME);
 check(!Menu::page&&user.mode==2&&len(at-user.eye)<.001f&&numEdits==count,"same car on resume");
 logline("BELL CAR SETTINGS PASS default=off home=on pause=off persisted=2");
}
