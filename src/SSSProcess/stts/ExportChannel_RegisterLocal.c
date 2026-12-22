/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_081654f8[], s_08165500[];

int ExportChannel_RegisterLocal(struct Chan *chan)
{
    int ret = 0;
    int i = 0;
    char **list = 0;
    char *text = 0;

    if (chan == 0) {
        ret = 1;
    } else if (chan->mgr == 0) {
        ret = 5;
    } else if (chan->port == 0) {
        ret = 5;
    } else if (chan->closed == 0) {
        if (ExportChannel_SendMsg2Router(chan, chan->config->name) != 0) {
            ret = 5;
        } else if (ConfigMgr_GetValueArray(chan->mgr, chan->port->handle, s_081654f8, &list) != 0 || list == 0) {
            ExportChannel_Send(chan, s_08165500);
            ret = 5;
        } else {
            for (; list[i] != 0; i++) {
                if (ExportConfig_Expand(chan, chan->port->handle, list[i], &text) != 0) {
                    ret = 5;
                } else {
                    if (ExportChannel_SendMsg2Router(chan, text) != 0)
                        ret = 5;
                    internStarRec_PAL_free(text);
                    text = 0;
                }
            }
            if (ConfigMgr_FreeStringArray(chan->mgr, &list) != 0)
                ret = 5;
        }
        if (ExportChannel_SendMsg2Router(chan, chan->config->value) != 0)
            ret = 5;
    }
    return ret;
}
