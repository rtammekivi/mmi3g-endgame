/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

struct ExportOps {
    int (*close)(struct ExportOps *ops);
    int (*connect)(struct ExportOps *ops);
    int (*send)(struct ChanRef *ref, void *msg);
    int (*disconnect)(struct ExportOps *ops);
    struct Chan *chan;
};

int sss_close(void *connection);
int GCFParse_DeInit(void **parser);
int SSSConfigMgr_Free(void **mgr);
int ExportChannel_Shut(struct ExportOps *ops) __asm__("FUN_080e39b8");

int ExportChannel_Shut(struct ExportOps *ops)
{
    int ret = 0;
    int status = 0;
    struct Chan *chan;

    if (ops == 0 || ops->chan == 0) {
        ret = 1;
    } else {
        chan = ops->chan;
        if (chan->state < 2 || chan->state > 3) {
            ret = 4;
        } else {
            chan->state = 4;
            if (chan->f100 != 0) {
                if (MsgQueue_SendMsg(chan->queue, 0, 256) != 0)
                    ret = 4;
                if (StarRec_PAL_ThreadWait((void *)chan->f100, &status) != 0)
                    ret = 4;
                if (StarRec_PAL_ThreadDeInit((void **)&chan->f100) != 0)
                    ret = 4;
            }
            if (chan->f88[0] != 0) {
                if (chan->connection != 0) {
                    if (sss_close(chan->connection) == 0)
                        ret = 4;
                    else
                        chan->connection = 0;
                }
                if (StarRec_PAL_ThreadWait((void *)chan->f88[0], &status) != 0)
                    ret = 4;
                if (StarRec_PAL_ThreadDeInit((void **)&chan->f88[0]) != 0)
                    ret = 4;
            }
            if (chan->f88[1] != 0 && GCFParse_DeInit((void **)&chan->f88[1]) != 0)
                ret = 4;
            if (chan->f76[1] != 0 && GCFParse_DeInit((void **)&chan->f76[1]) != 0)
                ret = 4;
            if (chan->mgr != 0 && SSSConfigMgr_Free(&chan->mgr) != 0)
                ret = 4;
            if (chan->connect != 0) {
                internStarRec_PAL_free(chan->connect);
                chan->connect = 0;
            }
            if (chan->reply != 0) {
                internStarRec_PAL_free(chan->reply);
                chan->reply = 0;
            }
            if (ExportConfig_Free(chan, (struct ConfigSet *)&chan->f56) != 0)
                ret = 4;
            if (chan->f32 != 0) {
                internStarRec_PAL_free((void *)chan->f32);
                chan->f32 = 0;
            }
            if (ret == 0)
                chan->state = 1;
        }
    }
    return ret;
}
