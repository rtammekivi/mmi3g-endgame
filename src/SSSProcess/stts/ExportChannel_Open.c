/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

struct ExportOps {
    int (*close)(struct ExportOps *ops);
    int (*connect)(struct ExportOps *ops);
    int (*send)(struct ChanRef *ref, void *msg);
    int (*disconnect)(struct ExportOps *ops);
    struct Chan *chan;
};

int SSSConfigMgr_Request(const char *path, void **mgr);
int ConfigMgr_GetValueIntegerElem(void *mgr, const char *section, const char *key, int index, int *value);
int GCFParse_Init(void **parser);
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio);
int StarRec_PAL_ThreadCreate(void *thread, int (*fn)(struct Chan *), void *arg);
int ExportConfig_Load(struct Chan *chan, void *config, struct ConfigSet *set) __asm__("FUN_080e3d3c");
int ExportChannel_RegisterRemote(struct Chan *chan) __asm__("FUN_080e4114");
int ExportRemoteReadThread(struct Chan *chan) __asm__("FUN_080e4920");
int ExportRemoteWriteThread(struct Chan *chan) __asm__("FUN_080e4bf4");
int ExportChannel_Shut(struct ExportOps *ops) __asm__("FUN_080e39b8");
int ExportChannel_Open(struct ExportOps *ops) __asm__("FUN_080e442c");

extern char s_0816558c[], s_081655d4[], s_081655e4[], s_08165640[], s_08165654[], s_08165850[], s_081656b4[],
    s_081656cc[], s_08165734[], s_0816579c[], s_081657b4[], s_081657c8[], s_08165824[], s_08165890[], s_081658a4[],
    s_081658f4[], s_08165948[], s_08165974[], s_081659b8[], s_08165a04[], s_08165a1c[], s_08165a84[], s_08165aec[],
    s_08165b38[];

int ExportChannel_Open(struct ExportOps *ops)
{
    int ret = 0;
    int blocking = 0;
    struct Chan *chan;
    int err;

    if (ops == 0 || ops->chan == 0) {
        ret = 2;
    } else if ((chan = ops->chan)->state != 1) {
        ret = 4;
    } else {
        chan->state = 3;
        chan->f76[0] = 64;
        if (SSSConfigMgr_Request(*(const char **)chan->port, &chan->mgr) != 0) {
            ExportChannel_Send(chan, s_0816558c);
            ret = 4;
        } else if (ConfigMgr_GetValueIntegerElem(chan->mgr, chan->port->handle, s_081655d4, 0, &chan->f20) != 0) {
            ExportChannel_Send(chan, s_081655e4);
            ret = 4;
        } else if (ConfigMgr_GetValueIntegerElem(chan->mgr, chan->port->handle, s_08165640, 0, &chan->closed) != 0) {
            ExportChannel_Send(chan, s_08165654);
            ret = 4;
        } else if (GCFParse_Init(&chan->parser) != 0) {
            ExportChannel_Send(chan, s_08165850);
            ret = 4;
        } else if (StarRec_PAL_ThreadInit((void **)&chan->f100, s_081656b4, 3) != 0) {
            ExportChannel_Send(chan, s_081656cc);
            ret = 4;
        } else if (StarRec_PAL_ThreadCreate((void *)chan->f100, ExportRemoteWriteThread, chan) != 0) {
            ExportChannel_Send(chan, s_08165734);
            ret = 4;
        } else if (chan->f20 <= 0) {
            ExportChannel_SendInfo2Router(chan, s_0816579c);
            chan->state = 2;
        } else if (ExportConfig_GetString(chan->mgr, chan->port->handle, s_081657b4, (char **)&chan->f32) != 0) {
            ExportChannel_Send(chan, s_081657c8);
            ret = 4;
        } else if (ExportConfig_Load(chan, (void *)chan->f32, (struct ConfigSet *)&chan->f56) != 0) {
            ret = 4;
        } else if ((chan->reply = internStarRec_PAL_calloc(1, 64)) == 0) {
            ExportChannel_Send(chan, s_08165824);
            ret = 3;
        } else if (GCFParse_Init((void **)&chan->f76[1]) != 0) {
            ExportChannel_Send(chan, s_08165850);
            ret = 4;
        } else if (ConfigMgr_GetValueIntegerElem(chan->mgr, chan->port->handle, s_08165890, 0, &blocking) != 0) {
            ExportChannel_Send(chan, s_081658a4);
            ret = 4;
        } else {
            if (blocking != 0 || chan->closed != 0) {
                ExportChannel_SendInfo2Router(chan, s_081658f4);
                err = ExportChannel_Connect(chan, 0, 10);
                if (err == 0)
                    ExportChannel_SendInfo2Router(chan, s_08165948);
            } else {
                err = ExportChannel_Connect(chan, 1, 10);
                if (err == 0)
                    ExportChannel_SendInfo2Router(chan, s_08165948);
            }
            if (err != 0) {
                if (err != 4) {
                    ExportChannel_Send(chan, s_08165974);
                    ret = 4;
                } else {
                    ExportChannel_SendInfo2Router(chan, s_081659b8);
                    if (StarRec_PAL_ThreadInit((void **)&chan->f88, s_08165a04, 3) != 0) {
                        ExportChannel_Send(chan, s_08165a1c);
                        ret = 4;
                    } else if (StarRec_PAL_ThreadCreate((void *)chan->f88, ExportRemoteReadThread, chan) != 0) {
                        ExportChannel_Send(chan, s_08165a84);
                        ret = 4;
                    } else {
                        chan->state = 2;
                    }
                }
            } else if (StarRec_PAL_ThreadInit((void **)&chan->f88, s_08165a04, 3) != 0) {
                ExportChannel_Send(chan, s_08165a1c);
                ret = 4;
            } else if (StarRec_PAL_ThreadCreate((void *)chan->f88, ExportRemoteReadThread, chan) != 0) {
                ExportChannel_Send(chan, s_08165a84);
                ret = 4;
            } else if (ExportChannel_RegisterRemote(chan) != 0) {
                ExportChannel_Send(chan, s_08165aec);
                ret = 4;
            } else if (ExportChannel_RegisterLocal(chan) != 0) {
                ExportChannel_Send(chan, s_08165b38);
                ret = 4;
            } else {
                chan->state = 2;
            }
        }
        if (ret != 0)
            ExportChannel_Shut(ops);
    }
    return ret;
}
