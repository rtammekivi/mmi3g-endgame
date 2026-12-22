/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CGRouteSetting;
class CGRouteSettingHolder;
class CHBMutex;

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructDefaultSetting(CGRouteSetting *setting) __asm__("FUN_093411b4");
void constructMutex(CHBMutex *mutex, int recursive, int shared) __asm__("FUN_080847d8");
void constructSettingHolder(CGRouteSettingHolder *holder) __asm__("FUN_09341720");
void destroySettingHolder(CGRouteSettingHolder *holder) __asm__("FUN_09341474");
void destroyMutex(CHBMutex *mutex) __asm__("FUN_080847ec");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceSetSegment __asm__("d_09d8aa54");
extern const char textSetSegment[] __asm__("s_09a117f0");
extern CGRouteSetting routeSetting __asm__("d_09d8aa3c");
extern CHBMutex mutex __asm__("d_09d8aa34");
extern CGRouteSettingHolder routeSettingHolder __asm__("d_09d8aa30");

void staticInitGRouteSetting(int initialize, int priority) __asm__("FUN_09341c5c");

void staticInitGRouteSetting(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSetSegment, textSetSegment);
    if (int now = priority == 0xffff && initialize == 1)
        constructDefaultSetting(&routeSetting);
    if (int now = priority == 0xffff && initialize == 1)
        constructMutex(&mutex, 1, 0);
    if (int now = priority == 0xffff && initialize == 1)
        constructSettingHolder(&routeSettingHolder);
    if (int now = priority == 0xffff && initialize == 0)
        destroySettingHolder(&routeSettingHolder);
    if (int now = priority == 0xffff && initialize == 0)
        destroyMutex(&mutex);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSetSegment);
}
