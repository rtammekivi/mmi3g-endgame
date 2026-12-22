/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

struct ExportOps {
    int (*close)(struct ExportOps *ops);
    int (*connect)(struct ExportOps *ops);
    int (*send)(struct ChanRef *ref, void *msg);
    int (*disconnect)(struct ExportOps *ops);
    struct Chan *chan;
};

int MsgQueue_Init(void **queue, int size);
int ExportChannel_Free(struct ExportOps *ops) __asm__("FUN_080e37e4");
int ExportChannel_Open(struct ExportOps *ops) __asm__("FUN_080e442c");
int ExportChannel_Shut(struct ExportOps *ops) __asm__("FUN_080e39b8");
int ExportConfig_Load(struct Chan *chan, void *config, struct ConfigSet *set) __asm__("FUN_080e3d3c");
int ExportChannel_Create(void **out, struct ChanPort *port) __asm__("FUN_080e4714");

int ExportChannel_Create(void **out, struct ChanPort *port)
{
    int ret = 0;
    struct Chan *chan = 0;
    struct ExportOps *ops;

    if (!out || !port) {
        ret = 2;
    } else {
        *out = 0;
        ops = internStarRec_PAL_calloc(1, sizeof(*ops));
        if (ops == 0 || (chan = internStarRec_PAL_calloc(1, sizeof(*chan))) == 0) {
            ret = 3;
        } else {
            chan->owner = ops;
            chan->ops = 0;
            chan->f8 = 0;
            chan->port = port;
            chan->state = 0;
            chan->f20 = 0;
            chan->closed = 0;
            chan->mgr = 0;
            chan->f32 = 0;
            chan->connect = 0;
            chan->config[0].value = 0;
            chan->config[0].key = 0;
            chan->config[0].section = 0;
            chan->control = 0;
            chan->f76[0] = 0;
            chan->f64 = 0;
            chan->info = 0;
            chan->f76[1] = 0;
            chan->connection = 0;
            chan->f88[0] = 0;
            chan->f88[1] = 0;
            chan->queue = 0;
            chan->f100 = 0;
            if (MsgQueue_Init(&chan->queue, 100) != 0
                || ExportConfig_Load(chan, chan->port->handle, chan->config) != 0) {
                ret = 4;
            } else {
                ops->chan = chan;
                chan = 0;
                ops->close = ExportChannel_Free;
                ops->connect = ExportChannel_Open;
                ops->send = ExportChannel_SendMsg;
                ops->disconnect = ExportChannel_Shut;
                *out = ops;
                ops = 0;
            }
        }
        if (chan != 0) {
            if (chan->reply != 0) {
                internStarRec_PAL_free(chan->reply);
                chan->reply = 0;
            }
            internStarRec_PAL_free(chan);
        }
        if (ops != 0)
            internStarRec_PAL_free(ops);
    }
    return ret;
}
