#include "scp.h"

typedef struct RmssDiSub {
    int a0[3];
    int state;
    int a16;
    char parser[4];
    StarRec_PAL_Mutex mutex;
    int a28;
    MsgQueue *queue;
} RmssDiSub;

typedef struct RmssDiOwner {
    int a0[11];
    RmssDiSub *sub;
} RmssDiOwner;

extern const char rmssFile[] __asm__("d_000572c0") __attribute__((visibility("hidden")));

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int StarRec_PAL_MutexDeInit(StarRec_PAL_Mutex *mutex);
int StarRec_RmssSub_DeInit(RmssDiOwner **pp) __asm__("FUN_0003ceb4");

int StarRec_RmssSub_DeInit(RmssDiOwner **pp)
{
    int ret = 0;
    RmssDiSub *sub;
    RmssDiSub *t;

    if (pp == NULL) {
        CDM_ThrowMsg(NULL, "StarRec_RmssSub_DeInit(): invalid parameter \"ppRmssSub\".", rmssFile, 1397, 1, 1);
        ret = 1;
    } else if (*pp == NULL) {
        CDM_ThrowMsg(*pp, "StarRec_RmssSub_DeInit(): invalid parameter \"(*ppRmssSub)\".", rmssFile, 1403, 1, 1);
        ret = 1;
    } else {
        sub = (*pp)->sub;
        t = sub;
        if (sub != NULL && sub->state != 1) {
            CDM_ThrowMsg(sub, "StarRec_RmssSub_DeInit(): invalid channel state: \"CHANNEL_STATE_RUNNING\".", rmssFile,
                         1422, 1, 1);
            ret = 5;
        }
        if (ret == 0) {
            if (t != NULL) {
                if (t->queue != NULL && MsgQueue_DeInit(&t->queue) != 0) {
                    CDM_ThrowMsg(sub, "StarRec_RmssSub_DeInit(): MsgQueue_DeInit() failed.", rmssFile, 1438, 1, 1);
                    ret = 5;
                }
                if (*(int *)t->parser != 0 && GCFParse_DeInit(t->parser) != 0) {
                    CDM_ThrowMsg(sub, "StarRec_RmssSub_DeInit(): GCFParse_DeInit() failed.", rmssFile, 1450, 1, 1);
                    ret = 5;
                }
                if (t->mutex != NULL && StarRec_PAL_MutexDeInit(&t->mutex) != 0) {
                    CDM_ThrowMsg(sub, "StarRec_RmssSub_DeInit(): StarRec_PAL_MutexDeInit() failed.", rmssFile, 1462,
                                 1, 1);
                    ret = 5;
                }
                internStarRec_PAL_free((*pp)->sub);
                (*pp)->sub = NULL;
            }
            internStarRec_PAL_free(*pp);
            *pp = NULL;
        }
    }
    return ret;
}
