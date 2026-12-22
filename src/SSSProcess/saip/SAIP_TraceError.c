/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_08157ebc[], s_08158354[], s_0815a520[];

int SAIP_TraceError(void *cdispatcher, int instId, const char *name, const char *msg)
{
    int ret = 1;
    int res = 0;
    dynstring_t *str = 0;
    int err = 0;

    if (cdispatcher == 0) {
        ret = 4;
    } else if (msg == 0) {
        ret = 4;
    } else if (name == 0 && instId == 0) {
        ret = 4;
    } else {
        if (dynstring_init(&str) != 0) {
            err = 1;
        } else if (name != 0) {
            if (dynstring_append(str, s_08157ebc, name, msg) != 0)
                err = 1;
        } else {
            if (dynstring_append(str, s_0815a520, s_08158354, instId, msg) != 0)
                err = 1;
        }
        if (err == 1) {
            if (CDispatcher_SendError2Router(cdispatcher, msg) != 0)
                ret = 3;
        } else {
            res = CDispatcher_SendError2Router(cdispatcher, str->str);
            if (res != 0)
                ret = 3;
        }
        if (str != 0)
            dynstring_deInit(&str);
    }
    return ret;
}

