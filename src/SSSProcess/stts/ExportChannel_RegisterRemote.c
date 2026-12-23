/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int sss_write(void *connection, const char *data, int size);
int ExportChannel_RegisterRemote(struct Chan *chan) __asm__("FUN_080e4114");

extern char s_081654b8[], s_081654c0[];

static inline int ExportChannel_Write(void *connection, const char *text)
{
    return sss_write(connection, text, StarRec_PAL_strlen(text));
}

int ExportChannel_RegisterRemote(struct Chan *chan)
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
    } else if (chan->connection == 0) {
        ret = 5;
    } else {
        if (ExportChannel_Write(chan->connection, (char *)chan->f56) == 0)
            ret = 5;
        if (chan->closed == 0) {
            if (ConfigMgr_GetValueArray(chan->mgr, chan->port->handle, s_081654b8, &list) != 0 || list == 0) {
                ExportChannel_Send(chan, s_081654c0);
                ret = 5;
            } else {
                for (; list[i] != 0; i++) {
                    if (ExportConfig_Expand(chan, (char *)chan->f32, list[i], &text) != 0) {
                        ret = 5;
                    } else {
                        if (ExportChannel_Write(chan->connection, text) == 0)
                            ret = 5;
                        internStarRec_PAL_free(text);
                        text = 0;
                    }
                }
                if (ConfigMgr_FreeStringArray(chan->mgr, &list) != 0)
                    ret = 5;
            }
        }
        if (ExportChannel_Write(chan->connection, (char *)chan->f64) == 0)
            ret = 5;
    }
    return ret;
}
