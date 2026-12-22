/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBSimpleMutex;

const char *implVersion() __asm__("FUN_08182168");
void constructSimpleMutex(CHBSimpleMutex *mutex) __asm__("FUN_08081b74");
void destroySimpleMutex(CHBSimpleMutex *mutex) __asm__("FUN_08081b8c");

extern const char *moduleVersion __asm__("d_09a758e0");
extern CHBSimpleMutex simpleMutex __asm__("d_09a758d8");

void staticInitNavSubsystemConfig(int initialize, int priority) __asm__("FUN_081820b8");

void staticInitNavSubsystemConfig(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        moduleVersion = implVersion();
    if (int now = priority == 0xffff && initialize == 1)
        constructSimpleMutex(&simpleMutex);
    if (int now = priority == 0xffff && initialize == 0)
        destroySimpleMutex(&simpleMutex);
}
