/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CNavTrace.h"

extern const char s_newJobId[] __asm__("s_09424898");
extern unsigned long lastJobId __asm__("d_09a32a4c");

class IJob {
public:
    static unsigned long getNewJobId() __asm__("FUN_0822f624");
};

unsigned long IJob::getNewJobId()
{
    if (++lastJobId == 0)
        lastJobId = 1;
    navTrace(jobTrace, s_newJobId, lastJobId);
    return lastJobId;
}
