#include "scp.h"

typedef struct VerElem {
    void *name;
    void *next;
    unsigned char kind;
    unsigned char ver;
} VerElem;

typedef struct ISCoreCv {
    void *disp;
    int a4[2];
    StarRec_PAL_Mutex mutex;
    int a16[5];
    int state;
    int a40[10];
    void *list;
} ISCoreCv;

int CDispatcher_SendError2Router(void *d, const char *text);
int sDefVerNumList_GetElem(void *list, const char *name, VerElem **out) __asm__("FUN_000314e8");
int ISCore_CheckNeedVerNum(ISCoreCv *c, const char *name, unsigned char kind, unsigned char ver, int *out)
    __asm__("FUN_000302a8");

int ISCore_CheckNeedVerNum(ISCoreCv *c, const char *name, unsigned char kind, unsigned char ver, int *out)
{
    int ret = 0;
    VerElem *elem = NULL;
    const char *n = name;
    ISCoreCv *cc = c;

    ret = 1;
    if (cc == NULL) {
    } else if (name == NULL) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_CheckNeedVerNum(): invalid parameter.");
    } else if (*name == 0) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_CheckNeedVerNum(): invalid parameter.");
        __asm__ ("" : "+r" (ret));
        ret = 1;
    } else if (out == NULL) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_CheckNeedVerNum(): invalid parameter.");
        __asm__ ("" : "+r" (ret));
        ret = 1;
    } else if (StarRec_PAL_MutexWait(cc->mutex) != 0) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_CheckNeedVerNum(): StarRec_PAL_MutexWait() failed.");
        ret = 7;
    } else {
        *out = 3;
        ret = sDefVerNumList_GetElem(cc->list, n, &elem);
        switch (ret) {
        case 0:
            if (elem->kind == kind && elem->ver >= ver) {
                *out = 1;
            }
            break;
        case 6:
            break;
        default:
            CDispatcher_SendError2Router(cc->disp,
                                         "ISCore_CheckNeedVerNum(): ISCore_DefVerNumList_GetElem() failed.");
            break;
        }
        if (StarRec_PAL_MutexSignal(cc->mutex) != 0) {
            CDispatcher_SendError2Router(cc->disp, "ISCore_CheckNeedVerNum(): StarRec_PAL_MutexSignal() failed.");
            ret = 7;
        }
    }
    return ret;
}
