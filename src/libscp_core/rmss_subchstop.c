#include "scp.h"

typedef struct RmssStopRouter RmssStopRouter;

struct RmssStopRouter {
    int (*requestBuf)(RmssStopRouter *r, int size, void **buf);
    int (*releaseBuf)(RmssStopRouter *r, char *buf);
};

typedef struct RmssStopSub {
    int a0[2];
    RmssStopRouter *router;
    int state;
    int a16[4];
    MsgQueue *queue;
    char *msg;
    int a40[2];
    int blocked;
    int rcvid;
} RmssStopSub;

typedef struct RmssStopPriv {
    int a[11];
    RmssStopSub *sub;
} RmssStopPriv;

typedef struct RmssStopChannel {
    int a[4];
    RmssStopPriv *priv;
} RmssStopChannel;

extern const char rmssFile[] __asm__("d_000572c0") __attribute__((visibility("hidden")));

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int MsgError(int rcvid, int err);
int *__get_errno_ptr(void);
int sRmssSub_MsgTryGet(RmssStopSub *p) __asm__("FUN_0003c6ec");
int sRmssSub_ChStop(RmssStopChannel *c) __asm__("FUN_0003c7f8");

static __inline__ int sRmssSub_MsgsRelease(RmssStopSub *p)
{
    int ret;
    RmssStopSub *q = p;

    if (p == NULL) {
        CDM_ThrowMsg(NULL, "sRmssSub_MsgsRelease(): invalid parameter \"pRmssSubPriv\".", rmssFile, 783, 1, 1);
        ret = 1;
    } else {
        do {
            ret = sRmssSub_MsgTryGet(p);
            switch (ret) {
            case 0:
                if (q->router->releaseBuf(q->router, p->msg) != 0) {
                    CDM_ThrowMsg(q, "sRmssSub_MsgsRelease(): pRouter->fpReleaseMsgBuffer() failed.", rmssFile, 806, 1,
                                 1);
                    ret = 5;
                } else {
                    p->msg = NULL;
                }
                break;
            case 4:
                ret = 0;
                break;
            default:
                CDM_ThrowMsg(NULL, "sRmssSub_MsgsRelease(): sRmssSub_MsgTryGet() failed.", rmssFile, 823, 1, 1);
                break;
            }
        } while (ret == 4);
    }
    return ret;
}

int sRmssSub_ChStop(RmssStopChannel *c)
{
    int ret = 0;
    RmssStopSub *p;
    void *cdm;

    if (c == NULL) {
        CDM_ThrowMsg(c, "sRmssSub_ChStop(): invalid parameter \"pChannel\".", rmssFile, 576, 1, 1);
        ret = 2;
    } else if (c->priv == NULL) {
        CDM_ThrowMsg(c->priv, "sRmssSub_ChStop(): invalid parameter \"pChannel->privateData\".", rmssFile, 582, 1, 1);
        ret = 2;
    } else {
        p = c->priv->sub;
        cdm = p;
        if (p->state != 0) {
            CDM_ThrowMsg(cdm, "sRmssSub_ChStop(): invalid channel state: \"CHANNEL_STATE_STOPPED\".", rmssFile, 600, 1,
                         1);
            ret = 4;
        } else if (sRmssSub_MsgsRelease(p) != 0) {
            CDM_ThrowMsg(cdm, "sRmssSub_ChStop(): sRmssSub_MsgsRelease() failed.", rmssFile, 609, 1, 1);
            ret = 4;
        } else {
            if (p->blocked == 1) {
                if (MsgError(p->rcvid, 9) == -1 && *__get_errno_ptr() != 3) {
                    CDM_ThrowMsg(cdm, "sRmssSub_ChStop(): MsgError() failed.", rmssFile, 643, 1, 1);
                    ret = 4;
                }
                p->blocked = 0;
            }
            p->state = 1;
        }
    }
    return ret;
}
