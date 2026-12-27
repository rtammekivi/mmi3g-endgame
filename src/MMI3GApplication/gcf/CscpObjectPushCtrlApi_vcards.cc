/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf -fno-cse-skip-blocks -fno-gcse */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CscpObjectPushCtrlApi.h"

enum { ListOffset = 124, CountIndex = 14 };

extern const CHBTraceInfo traceObjectPushCtrlApi __asm__("d_09d8356c");

char **CscpObjectPushCtrlApi::getVCards(int *count)
{
    CHBTrace trace(&traceObjectPushCtrlApi);
    m_mutex.lock(-1);
    const int *list = (const int *)((const char *)this + ListOffset);
    if (count)
        *count = list[CountIndex];
    char **vcards = m_vcards;
    m_mutex.unlock();
    return vcards;
}
