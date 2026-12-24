/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08165948[], s_08165b80[], s_08165bb8[], s_08165bfc[], s_08165c30[], s_08165c74[], s_08165cb0[];
extern char s_08165cec[], s_08165d3c[], s_08165d78[], s_08165d7c[], s_08165db4[];

int GCFParse_ParseHeader(void *parser, const char *msg, struct GcfMessage **gcf);
int GCFParse_FreeGCFStruct(void *parser, struct GcfMessage *gcf);
int SAM_Reset(int sam);
int sss_read(void *connection, char *data, int size, int *total);
int sss_close(void *connection);
int ExportChannel_RegisterRemote(struct Chan *chan) __asm__("FUN_080e4114");
int ExportRemoteReadThread(struct Chan *chan) __asm__("FUN_080e4920");

static inline int ExportChannel_ResizeRemoteMsgBuff(struct Chan *chan)
{
    int ret = 0;
    void *reply;

    if (chan == 0) {
        ret = 1;
    } else if (chan->mgr == 0) {
        ret = 5;
    } else {
        reply = internStarRec_PAL_realloc(chan->reply, chan->f76[0] + 64);
        if (reply == 0) {
            ret = 3;
        } else {
            chan->reply = reply;
            chan->f76[0] += 64;
        }
    }
    return ret;
}

int ExportRemoteReadThread(struct Chan *chan)
{
    int done = 0;
    int fail = 0;
    int total = 0;
    struct GcfMessage *gcf = 0;
    char *data;
    int size;
    int n;

    if (chan != 0) {
        data = chan->reply;
        size = chan->f76[0];
        do {
            n = 0;
            if (chan->connection != 0)
                n = sss_read(chan->connection, data, size, &total);
            if (n == 0) {
                if (chan->closed != 0 && chan->state != 4) {
                    if (chan->f8 != 0)
                        SAM_Reset(chan->f8);
                    done = 1;
                } else {
                    do {
                        if (chan->state == 4) {
                            done = 1;
                        } else {
                            if (chan->connection != 0) {
                                ExportChannel_SendInfo2Router(chan, s_08165b80);
                                if (ExportChannel_SendMsg2Router(chan, chan->config[0].section) != 0)
                                    ExportChannel_Send(chan, s_08165bb8);
                                if (sss_close(chan->connection) != 0)
                                    chan->connection = 0;
                            }
                            fail = ExportChannel_Connect(chan, 3, 10);
                            if (fail != 0) {
                                if (fail == 4) {
                                    ExportChannel_SendInfo2Router(chan, s_08165bfc);
                                } else {
                                    ExportChannel_Send(chan, s_08165c30);
                                    done = 1;
                                }
                            } else {
                                ExportChannel_SendInfo2Router(chan, s_08165948);
                                if (ExportChannel_RegisterRemote(chan) != 0) {
                                    ExportChannel_Send(chan, s_08165c74);
                                    fail = ExportChannel_RegisterLocal(chan);
                                } else {
                                    fail = ExportChannel_RegisterLocal(chan);
                                }
                                if (fail != 0)
                                    ExportChannel_Send(chan, s_08165cb0);
                            }
                        }
                    } while (done != 1 && fail != 0);
                }
            } else if (n != total) {
                if (ExportChannel_ResizeRemoteMsgBuff(chan) != 0) {
                    ExportChannel_Send(chan, s_08165cec);
                    done = 1;
                } else {
                    size = 64;
                    data = (char *)chan->reply + (chan->f76[0] - size);
                }
            } else {
                if (chan->closed != 0) {
                    if (ExportChannel_SendMsg2Router(chan, chan->reply) != 0)
                        ExportChannel_Send(chan, s_08165bb8);
                } else if (GCFParse_ParseHeader((void *)chan->f76[1], chan->reply, &gcf) != 0) {
                    ExportChannel_Send(chan, s_08165d3c);
                } else {
                    if (gcf->type == 1 || gcf->type == 3 || gcf->type == 2
                        || (gcf->type == 4 && StarRec_PAL_strcmp((char *)chan->f32, *(char **)gcf->f8[2]) != 0)) {
                        if (ExportChannel_SendMsg2Router(chan, chan->reply) != 0)
                            ExportChannel_Send(chan, s_08165bb8);
                    } else if (gcf->type == 5 && gcf->priority == 12) {
                        if (StarRec_PAL_strcmp(s_08165d78, gcf->address) == 0
                            || StarRec_PAL_strcmp((char *)chan->f32, gcf->address) == 0) {
                            if (MsgQueue_SendMsg(chan->queue, chan->info, 256) != 0)
                                ExportChannel_Send(chan, s_08165d7c);
                        }
                    }
                    if (GCFParse_FreeGCFStruct((void *)chan->f76[1], gcf) != 0)
                        ExportChannel_Send(chan, s_08165db4);
                    else
                        gcf = 0;
                }
                data = chan->reply;
                size = chan->f76[0];
            }
        } while (done != 1);
    }
    return 0;
}
