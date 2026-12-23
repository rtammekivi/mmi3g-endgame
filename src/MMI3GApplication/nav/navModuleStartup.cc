/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: atexit=0x0804bfac */
#include "CNavModuleLauncher.h"

extern const char s_startNav[] __asm__("s_0992a3b0");
extern const char s_startupTimeout[] __asm__("s_0992a7b0");
extern STraceChannel controllerTrace __asm__("d_09a5b6a4");
extern char isLauncherCreated __asm__("d_09d764a8");
extern CNavModuleLauncher navLauncher __asm__("d_09d764b0");
extern CNavModuleLauncher *currentLauncher __asm__("d_09d764a4");

extern "C" int atexit(void (*function)());
void createLauncher(CNavModuleLauncher *launcher) __asm__("FUN_08f4b760");
void destroyLauncher() __asm__("FUN_08f4b744");
void runNavMain() __asm__("FUN_08f4bd94");
int clearSystemMessage(int message) __asm__("FUN_08f4bc44");
int setSystemMessage(int message) __asm__("FUN_08e88038");
int milliseconds() __asm__("FUN_08e882c4");
int sleepMilliseconds(int milliseconds) __asm__("FUN_08e880d8");

void startNavModules() __asm__("FUN_08f4b924");
int waitForSystemStartup(int reason) __asm__("FUN_08f4bc70");
int releaseSystemStartup(int reason) __asm__("FUN_08f4bcf0");

void startNavModules()
{
    launcherLog(&launcherTrace, s_startNav);
    if (!isLauncherCreated) {
        createLauncher(&navLauncher);
        isLauncherCreated = 1;
        atexit(destroyLauncher);
    }
    currentLauncher = &navLauncher;
    navLauncher.start();
    runNavMain();
    currentLauncher = 0;
}

int waitForSystemStartup(int reason)
{
    if (reason == 0) {
        clearSystemMessage(1);
        return 0;
    }
    if (reason == 1) {
        int start = milliseconds();
        while (milliseconds() - start < 3000) {
            if (clearSystemMessage(1))
                return 0;
            sleepMilliseconds(2);
        }
        launcherLog(&controllerTrace, s_startupTimeout);
        return -1;
    }
    if (reason == -1)
        return 0;
    return 0;
}

int releaseSystemStartup(int reason)
{
    if (reason == 0)
        return 0;
    if (reason == 1)
        return 0;
    if (reason == -1)
        setSystemMessage(1);
    return 0;
}
