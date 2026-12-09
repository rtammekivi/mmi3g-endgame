#include "scp.h"

typedef struct SmbRouter {
    int a[2];
    StarRec_PAL_Mutex mutex;
    int b[9];
    MsgQueue *queue;
} SmbRouter;

typedef struct SmbOwner {
    int a[6];
    SmbRouter *router;
} SmbOwner;

int MsgQueue_SendMsg(MsgQueue *queue, void *msg, int timeout);
int sRouter_SendMsgBuf(SmbOwner *o, void *key, char *buf, int timeout) __asm__("FUN_00009478");

int sRouter_SendMsgBuf(SmbOwner *o, void *key, char *buf, int timeout)
{
    SmbRouter *r;
    int ret = 0;

    if (o == NULL) {
        ret = 2;
    } else if (key == NULL) {
        ret = 2;
    } else if (buf == NULL) {
        ret = 2;
    } else if ((r = o->router) == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(r->mutex) != 0) {
        ret = 12;
    } else {
        __asm__ ("" : "+r" (ret));
        buf -= 8;
        *(void **)buf = key;
        if (StarRec_PAL_MutexSignal(r->mutex) != 0) {
            ret = 12;
        }
        if (ret == 0) {
            if (MsgQueue_SendMsg(r->queue, buf, timeout) != 0) {
                ret = 12;
            }
        }
    }
    return ret;
}
