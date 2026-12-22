/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBMutex;

void constructMutex(CHBMutex *mutex, int recursive, int shared) __asm__("FUN_080847d8");
void destroyMutex(CHBMutex *mutex) __asm__("FUN_080847ec");

extern CHBMutex mutex __asm__("d_09d7d6e0");
extern CHBMutex mutex2 __asm__("d_09d7d6d8");

void staticInitIrcMutexes(int initialize, int priority) __asm__("FUN_09029ac8");

void staticInitIrcMutexes(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructMutex(&mutex, 1, 0);
    if (int now = priority == 0xffff && initialize == 1)
        constructMutex(&mutex2, 1, 0);
    if (int now = priority == 0xffff && initialize == 0)
        destroyMutex(&mutex2);
    if (int now = priority == 0xffff && initialize == 0)
        destroyMutex(&mutex);
}
