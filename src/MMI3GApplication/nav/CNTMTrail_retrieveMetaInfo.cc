/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: close=0x0804d12c _ZN10CTrailTextC1EPKvt=0x08e9d2bc */
#include "CNTMTrail.h"
#include "navTrace.h"

extern "C" int close(int file);
extern char trailTrace[] __asm__("d_09b0dae8");
extern const char s_metaInfo[] __asm__("s_0941daa8");
extern const char s_metaInvalid[] __asm__("s_0941dd44");
extern const char s_metaNotLocked[] __asm__("s_0941dd74");
extern const char s_metaReadFailed[] __asm__("s_0941dda4");
extern const char s_metaNotReleased[] __asm__("s_0941ddd0");

bool CNTMTrail::retrieveMetaInfo(CTrailMetaInfo *info)
{
    if (!m_id) {
        navTrace(trailTrace, s_metaInvalid);
        return false;
    }
    if (m_mutex.acquire() != 0) {
        navTrace(trailTrace, s_metaNotLocked);
        return false;
    }
    int file = openFile(s_metaInfo, 2);
    bool retrieved = false;
    if (file >= 0) {
        char buffer[1024];
        int size = readFile(file, buffer, sizeof buffer, 0);
        retrieved = size >= 0;
        if (retrieved)
            retrieved = info->assign(CTrailText(buffer, size));
        else
            navTrace(trailTrace, s_metaReadFailed);
        close(file);
    }
    if (m_mutex.release() != 0) {
        navTrace(trailTrace, s_metaNotReleased);
        retrieved = false;
    }
    return retrieved;
}
