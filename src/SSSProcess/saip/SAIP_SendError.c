/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_08157ebc[];

int SAIP_SendError(struct Saip *saip, const char *msg)
{
    int res = 0;
    dynstring_t *str = 0;
    int ret = 1;
    int err = 0;

    if (saip == 0) {
        ret = 5;
    } else if (msg == 0) {
        ret = 4;
    } else {
        if (dynstring_init(&str) != 0)
            err = 1;
        else if (dynstring_append(str, s_08157ebc, saip->name, msg) != 0)
            err = 1;
        if (err == 1)
            res = CDispatcher_SendError2Router(saip->cdispatcher, msg);
        else
            res = CDispatcher_SendError2Router(saip->cdispatcher, str->str);
        if (res != 0)
            ret = 3;
        if (str != 0)
            dynstring_deInit(&str);
    }
    return ret;
}

