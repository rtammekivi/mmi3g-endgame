#include "scp.h"

typedef struct GdElem {
    int a0;
    int set;
    unsigned char v[3];
} GdElem;

typedef struct ISCoreGd {
    void *disp;
    int a4[2];
    StarRec_PAL_Mutex mutex;
    int a16[5];
    int state;
    int a40[10];
    void *list;
} ISCoreGd;

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_SendInfo2Router(void *d, const char *text);
int sDefVerNumList_GetElem(void *list, const char *name, GdElem **out) __asm__("FUN_000314e8");
int ISCore_GetDefVerNum(ISCoreGd *c, const char *name, unsigned char *a, unsigned char *b, unsigned char *e)
    __asm__("FUN_00030998");

int ISCore_GetDefVerNum(ISCoreGd *c, const char *name, unsigned char *a, unsigned char *b, unsigned char *e)
{
    int ret = 0;
    GdElem *elem = NULL;
    const char *n = name;
    ISCoreGd *cc = c;
    unsigned char *pa = a;
    unsigned char *pb = b;

    ret = 1;
    if (cc == NULL) {
    } else if (name == NULL) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_GetDefVerNum(): invalid parameter.");
    } else if (*name == 0) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_GetDefVerNum(): invalid parameter.");
        __asm__ ("" : "+r" (ret));
        ret = 1;
    } else if (a == NULL) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_GetDefVerNum(): invalid parameter.");
        __asm__ ("" : "+r" (ret));
        ret = 1;
    } else if (b == NULL) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_GetDefVerNum(): invalid parameter.");
        __asm__ ("" : "+r" (ret));
        ret = 1;
    } else if (e == NULL) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_GetDefVerNum(): invalid parameter.");
        __asm__ ("" : "+r" (ret));
        ret = 1;
    } else if (StarRec_PAL_MutexWait(cc->mutex) != 0) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_GetDefVerNum(): StarRec_PAL_MutexWait() failed.");
        ret = 7;
    } else {
        if (cc->state == 0) {
            CDispatcher_SendError2Router(cc->disp, "ISCore_GetDefVerNum(): invalid state.");
            ret = 7;
        } else if ((ret = sDefVerNumList_GetElem(cc->list, n, &elem)) != 0) {
            CDispatcher_SendError2Router(cc->disp,
                                         "ISCore_GetDefVerNum(): ISCore_DefVerNumList_GetElem() failed.");
            ret = 7;
        } else if (elem->set == 1) {
            *pa = elem->v[0];
            *pb = elem->v[1];
            *e = elem->v[2];
        } else {
            CDispatcher_SendInfo2Router(cc->disp,
                                        "ISCore_GetDefVerNum(): version number element not found.");
            ret = 6;
        }
        if (StarRec_PAL_MutexSignal(cc->mutex) != 0) {
            CDispatcher_SendError2Router(cc->disp, "ISCore_GetDefVerNum(): StarRec_PAL_MutexSignal() failed.");
            ret = 7;
        }
    }
    return ret;
}
