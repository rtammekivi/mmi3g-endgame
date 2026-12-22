/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"
#include "CGStaticPoints.h"

class CGMapStatistics;

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructStatistics(CGMapStatistics *statistics) __asm__("FUN_0935c144");
void destroyStatistics(CGMapStatistics *statistics) __asm__("FUN_0935b7f4");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceExportThreadInfo __asm__("d_09d8bd20");
extern const char textExportThreadInfo[] __asm__("s_09a16684");
extern CGMapStatistics mapStatistics __asm__("d_09d8bb40");

void staticInitGMapStatistics(int initialize, int priority) __asm__("FUN_0935c210");

void staticInitGMapStatistics(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        if (++nullPositionGuard == 1) {
            nullPosition.m_first = 0;
            nullPosition.m_second = 0;
        }
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceExportThreadInfo, textExportThreadInfo);
    if (int now = priority == 0xffff && initialize == 1)
        constructStatistics(&mapStatistics);
    if (int now = priority == 0xffff && initialize == 0)
        destroyStatistics(&mapStatistics);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceExportThreadInfo);
}
