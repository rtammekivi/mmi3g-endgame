#include "scp.h"

typedef struct RmssTg {
    int a[8];
    MsgQueue *queue;
    char *msg;
    int pos;
    int size;
} RmssTg;

extern const char rmssFile[] __asm__("d_000572c0") __attribute__((visibility("hidden")));

static const char kParam[] __attribute__((aligned(4))) = "sRmssSub_MsgTryGet(): invalid parameter \"pRmssSubPriv\".";
static const char kStatus[] __attribute__((aligned(4))) = "sRmssSub_MsgTryGet(): MsgQueue_GetStatus() failed.";
static const char kReceive[] __attribute__((aligned(4))) = "sRmssSub_MsgTryGet(): MsgQueue_ReceiveMsg() failed.";

void *memset(void *s, int c, unsigned int n);
int MsgQueue_GetStatus(MsgQueue *q, int *status);
int MsgQueue_ReceiveMsg(MsgQueue *q, void **msg);
void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int sRmssSub_MsgTryGet(RmssTg *p) __asm__("FUN_0003c6ec");

int sRmssSub_MsgTryGet(RmssTg *p)
{
    int ret = 0;
    int status[3];
    int len;

    memset(status, 0, 12);
    if (p == NULL) {
        CDM_ThrowMsg(NULL, kParam, rmssFile, 885, 1, 1);
        ret = 1;
    } else if (p->msg == NULL) {
        if (MsgQueue_GetStatus(p->queue, status) != 0) {
            CDM_ThrowMsg(p, kStatus, rmssFile, 901, 1, 1);
            ret = 5;
        } else if (status[0] == 0) {
            ret = 4;
        } else if (MsgQueue_ReceiveMsg(p->queue, (void **)&p->msg) != 0) {
            CDM_ThrowMsg(p, kReceive, rmssFile, 917, 1, 1);
            ret = 5;
        } else {
            len = StarRec_PAL_strlen(p->msg);
            p->pos = 0;
            p->size = len + 1;
        }
    }
    return ret;
}
