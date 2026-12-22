/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */

class CGActiveExtension;
class CGGLExtensions;
class CHBMutex;

void constructExtensions(CGGLExtensions *extensions) __asm__("FUN_08d0dbf4");
void constructMutex(CHBMutex *mutex, int recursive, int shared) __asm__("FUN_080847d8");
void constructActiveExtension(CGActiveExtension *active, int value) __asm__("FUN_08d0d4ca");
void destroyMutex(CHBMutex *mutex) __asm__("FUN_080847ec");
void destroyExtensions(CGGLExtensions *extensions) __asm__("FUN_08d0d5ec");

extern CGGLExtensions gLExtensions __asm__("d_09d0ca84");
extern CHBMutex mutex __asm__("d_09d0caa4");
extern CGActiveExtension activeExtension __asm__("d_09d0caa0");

void staticInitGGLExtensions(int initialize, int priority) __asm__("FUN_08d0dd08");

void staticInitGGLExtensions(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        constructExtensions(&gLExtensions);
    if (int now = priority == 0xffff && initialize == 1)
        constructMutex(&mutex, 1, 0);
    if (int now = priority == 0xffff && initialize == 1)
        constructActiveExtension(&activeExtension, 0);
    if (int now = priority == 0xffff && initialize == 0)
        destroyMutex(&mutex);
    if (int now = priority == 0xffff && initialize == 0)
        destroyExtensions(&gLExtensions);
}
