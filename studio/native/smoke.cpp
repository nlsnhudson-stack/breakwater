#include "win.h"
extern "C" void mainCRTStartup(){initApp();Jobs::init();logline("timer %.6f %f",now(),sinf(3)); ExitProcess(0);}
