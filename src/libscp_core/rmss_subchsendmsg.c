#include "scp.h"

typedef struct RmssSendSub {
    int a0;
    int a4;
    void *router;
    int a12[3];
    StarRec_PAL_Mutex mutex;
    int a28;
    MsgQueue *queue;
    int a36[3];
    int state;
    int rcvid;
    int a56[17];
    int status;
    int a128[4];
    int nbytes;
    void *ocb;
} RmssSendSub;

typedef struct RmssSendPriv {
    int a0[11];
    RmssSendSub *sub;
} RmssSendPriv;

typedef struct RmssSendCh {
    int a0[4];
    RmssSendPriv *priv;
} RmssSendCh;

extern const char rmssFile[] __asm__("d_000572c0") __attribute__((visibility("hidden")));

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int MsgReply(int rcvid, int status, const void *msg, int size);
int sRmssSub_MsgSynchRead(RmssSendSub *p, void *ocb, void *ctp, int max) __asm__("FUN_0003ca08");
int sRmssSub_ChSendMsg(RmssSendCh *ch, char *gcf) __asm__("FUN_0003cc58");

int sRmssSub_ChSendMsg(RmssSendCh *ch, char *gcf)
{
    int ret = 0;
    RmssSendPriv *p;
    RmssSendSub *sub;
    RmssSendSub *q;
    int state;

    if (ch == NULL) {
        CDM_ThrowMsg(NULL, "sRmssSub_ChSendMsg(): invalid parameter \"pChannel\".", rmssFile, 419, 1, 1);
        ret = 2;
    } else if ((p = ch->priv) == NULL) {
        CDM_ThrowMsg(NULL, "sRmssSub_ChSendMsg(): invalid parameter \"pChannel->privateData\".", rmssFile, 425, 1,
                     1);
        ret = 2;
    } else if (gcf == NULL) {
        CDM_ThrowMsg(NULL, "sRmssSub_ChSendMsg(): invalid parameter \"pGcfMsg\".", rmssFile, 431, 1, 1);
        ret = 2;
    } else if (*gcf == 0) {
        CDM_ThrowMsg(NULL, "sRmssSub_ChSendMsg(): invalid parameter \"(*pGcfMsg)\".", rmssFile, 437, 1, 1);
        ret = 2;
    } else if (sub = p->sub, q = sub, sub->router == NULL) {
        CDM_ThrowMsg(sub, "sRmssSub_ChSendMsg(): invalid parameter \"pChannelData->pRouter\".", rmssFile, 455, 1, 1);
        ret = 2;
    } else if (MsgQueue_SendMsg(sub->queue, gcf, 0) != 0) {
        CDM_ThrowMsg(sub, "sRmssSub_ChSendMsg(): MsgQueue_SendMsg() failed.", rmssFile, 464, 1, 1);
        ret = 4;
    } else if (StarRec_PAL_MutexWait(sub->mutex) != 0) {
        CDM_ThrowMsg(sub, "sRmssSub_ChSendMsg(): StarRec_PAL_MutexWait() failed.", rmssFile, 473, 1, 1);
        ret = 4;
    } else {
        state = sub->state;
        if (state == 1) {
            if (sRmssSub_MsgSynchRead(sub, sub->ocb, &sub->rcvid, sub->nbytes) != 0) {
                CDM_ThrowMsg(sub, "sRmssSub_ChSendMsg(): sRmssSub_MsgSynchRead() failed.", rmssFile, 490, 1, 1);
                ret = 4;
            } else if (MsgReply(sub->rcvid, sub->status, NULL, 0) == -1) {
                CDM_ThrowMsg(sub, "sRmssSub_ChSendMsg(): MsgReply() failed.", rmssFile, 506, 1, 1);
                ret = 4;
            } else {
                sub->state = 0;
            }
        }
        if (StarRec_PAL_MutexSignal(q->mutex) != 0) {
            CDM_ThrowMsg(sub, "sRmssSub_ChSendMsg(): StarRec_PAL_MutexSignal() failed.", rmssFile, 523, 1, 1);
            ret = 4;
        }
    }
    return ret;
}
