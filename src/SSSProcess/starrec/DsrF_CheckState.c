/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include <stdarg.h>
#include "dsr.h"

int DsrF_CheckState(int handle, int state, ...)
{
    va_list ap;
    int ret = 1;
    int found;
    int count;

    if ((unsigned int)handle < 64 && DSR_handles[handle] != 0) {
        va_start(ap, state);
        found = 0;
        count = 0;
        DsrParam_MutexWait(DSR_handles[handle]->mutex);
        while (state != DSR_END_STATES && state != DSR_ANY_STATE) {
            if (state == (int)DSR_handles[handle]->state)
                found = 1;
            count++;
            state = va_arg(ap, int);
        }
        ret = 2;
        if (count == 0)
            ret = 0;
        else if (state == DSR_END_STATES) {
            if (found)
                ret = 0;
        } else if (state == DSR_ANY_STATE)
            ret = found * 2;
        if (ret == 2) {
            DsrF_ReportState(handle);
            DsrParam_MutexSignal(DSR_handles[handle]->mutex);
        }
    }
    return ret;
}
