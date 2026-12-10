#include "cdchannel.h"

typedef struct CtGcf {
    int a0;
    int kind;
} CtGcf;

int GCFParse_Parse(void *parser, void *msg, CtGcf **out);
int GCFParse_FreeGCFStruct(void *parser, CtGcf *gcf);
int CDispatcher_DispatchMsg(void *disp, CtGcf *gcf);
int sCDChannel_Thread(CDChannel *chan) __asm__("FUN_000119d4") __attribute__((visibility("hidden")));

int sCDChannel_Thread(CDChannel *chan)
{
    CDRouter *d = NULL;
    CtGcf *gcf = NULL;
    void *msg = NULL;
    CDRouter *t;
    int code;

    if (chan != NULL && (t = chan->d) != NULL) {
        t->a14 = 1;
        d = t;
        do {
            msg = NULL;
            gcf = NULL;
            code = 0;
            if (MsgQueue_ReceiveMsg(d->queue, &msg) != 0) {
                CDChannel_SendError2Router(chan, "CDChannel_DispatchThread(): MsgQueue_ReceiveMsg() failed.");
            } else if (msg == NULL) {
                code = 10;
            } else {
                if (GCFParse_Parse(d->parser, msg, &gcf) != 0) {
                    CDChannel_SendError2Router(chan, "CDChannel_DispatchThread(): GCFParse_Parse() failed.");
                } else {
                    code = gcf->kind;
                    if (CDispatcher_DispatchMsg((void *)d->a8, gcf) != 0) {
                        CDChannel_SendError2Router(chan, "CDChannel_DispatchThread(): CDispatcher_DispatchMsg() failed.");
                        GCFParse_FreeGCFStruct(d->parser, gcf);
                    }
                    if (GCFParse_FreeGCFStruct(d->parser, gcf) != 0) {
                        CDChannel_SendError2Router(chan, "CDChannel_DispatchThread(): GCFParse_FreeGCFStruct() failed.");
                    }
                }
            }
            if (msg != NULL) {
                if (d->rif->releaseBuf(d->rif, msg) != 0) {
                    CDChannel_SendError2Router(chan, "CDChannel_DispatchThread(): fpReleaseMsgBuffer() failed.");
                }
            }
        } while (code != 10);
        d->a14 = 0;
    }
    return 0;
}
