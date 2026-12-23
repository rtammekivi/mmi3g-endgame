/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08165d78[], s_08165df0[], s_08165e2c[], s_08165e5c[], s_08165e98[], s_08165edc[], s_08165f18[];

int GCFParse_ParseHeader(void *parser, const char *msg, struct GcfMessage **gcf);
int GCFParse_FreeGCFStruct(void *parser, struct GcfMessage *gcf);
int sss_write(void *connection, const char *data, int size);
int ExportRemoteWriteThread(struct Chan *chan) __asm__("FUN_080e4bf4");

int ExportRemoteWriteThread(struct Chan *handle)
{
    struct Chan *chan = 0;
    char *msg = 0;
    int done = 0;
    struct GcfMessage *gcf = 0;

    chan = handle;
    if (chan != 0) {
        do {
            if (MsgQueue_ReceiveMsg(chan->queue, (void **)&msg) != 0) {
                ExportChannel_Send(chan, s_08165df0);
                done = 1;
            } else if (msg == 0) {
                if (chan->state == 4)
                    done = 1;
            } else {
                if (chan->closed != 0) {
                    if (chan->f20 == 1 && chan->connection != 0) {
                        if (sss_write(chan->connection, msg, StarRec_PAL_strlen(msg)) == 0)
                            ExportChannel_Send(chan, s_08165e2c);
                    }
                } else if (GCFParse_ParseHeader(chan->parser, msg, &gcf) != 0) {
                    ExportChannel_Send(chan, s_08165e5c);
                } else {
                    if (gcf->type == 1 || gcf->type == 3 || gcf->type == 2 || gcf->type == 4
                        || (gcf->type == 5 && (gcf->priority == 13 || gcf->priority == 2))) {
                        if (chan->f20 == 1 && chan->connection != 0) {
                            if (sss_write(chan->connection, msg, StarRec_PAL_strlen(msg)) == 0)
                                ExportChannel_Send(chan, s_08165e2c);
                        }
                    } else if (gcf->type == 5 && gcf->priority == 12) {
                        if (StarRec_PAL_strcmp(s_08165d78, gcf->address) == 0
                            || StarRec_PAL_strcmp(chan->port->handle, gcf->address) == 0) {
                            if (ExportChannel_SendMsg2Router(chan, chan->config[0].key) != 0)
                                ExportChannel_Send(chan, s_08165e98);
                        }
                    }
                    if (GCFParse_FreeGCFStruct(chan->parser, gcf) != 0)
                        ExportChannel_Send(chan, s_08165edc);
                    else
                        gcf = 0;
                }
                if (msg != chan->info && msg != chan->control) {
                    if (ExportChannel_Close(chan, (void **)&msg) != 0)
                        ExportChannel_Send(chan, s_08165f18);
                }
            }
        } while (done != 1);
    }
    return 0;
}
