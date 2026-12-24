/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int SSDsr_SetId(struct SSDsr *handle, struct DsrMessage *msg)
{
    struct SSDsr *dsr = 0;

    if (handle == 0)
        return 0;
    if (msg == 0)
        return 0;
    dsr = handle;
    if (dynstring_reset(dsr->id) != 0)
        return 0;
    if (dynstring_append(dsr->id, msg->id->text) != 0)
        return 0;
    StarRec_PAL_MutexWait(dsr->eventLock);
    dsr->confirmed = 0;
    dsr->detected = 0;
    dsr->closed = 0;
    StarRec_PAL_MutexSignal(dsr->eventLock);
    return 1;
}
