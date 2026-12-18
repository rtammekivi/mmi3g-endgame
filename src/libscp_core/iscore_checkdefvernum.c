#include "scp.h"

typedef struct DefVer {
    unsigned char major;
    unsigned char minor;
    struct DefVer *next;
} DefVer;

typedef struct DefElem {
    int a0[3];
    DefVer *vers;
} DefElem;

typedef struct ISCoreCd {
    void *disp;
    int a4[2];
    StarRec_PAL_Mutex mutex;
    int a16[5];
    int state;
    int a40[10];
    void *list;
} ISCoreCd;

int CDispatcher_SendError2Router(void *d, const char *text);
int sDefVerNumList_GetElem(void *list, const char *name, DefElem **out) __asm__("FUN_000314e8");
int ISCore_CheckDefVerNum(ISCoreCd *c, const char *name, unsigned char major, unsigned char minor, int *out)
    __asm__("FUN_000303e4");

int ISCore_CheckDefVerNum(ISCoreCd *c, const char *name, unsigned char major, unsigned char minor, int *out)
{
    int ret = 0;
    DefElem *elem = NULL;
    register const char *n __asm__ ("r10") = name;
    ISCoreCd *cc = c;
    DefVer *v;

    ret = 1;
    if (cc == NULL) {
    } else if (n == NULL) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_CheckDefVerNum(): invalid parameter.");
    } else if (*n == 0) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_CheckDefVerNum(): invalid parameter.");
        __asm__ ("" : "+r" (ret));
        ret = 1;
    } else if (out == NULL) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_CheckDefVerNum(): invalid parameter.");
        __asm__ ("" : "+r" (ret));
        ret = 1;
    } else if (StarRec_PAL_MutexWait(cc->mutex) != 0) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_CheckDefVerNum(): StarRec_PAL_MutexWait() failed.");
        ret = 7;
    } else {
        { register int k __asm__ ("r1") = 1; *out = k; }
        ret = sDefVerNumList_GetElem(cc->list, n, &elem);
        switch (ret) {
        case 0:
            v = elem->vers;
            while (v != NULL && *out != 3) {
                if (v->major != major) {
                    goto bad;
                } else if (v->minor > minor) {
                bad:
                    *out = 3;
                } else {
                    v = v->next;
                }
            }
            break;
        case 6:
            ret = 0;
            break;
        default:
            CDispatcher_SendError2Router(cc->disp,
                                         "ISCore_CheckDefVerNum(): ISCore_DefVerNumList_GetElem() failed.");
            break;
        }
        if (StarRec_PAL_MutexSignal(cc->mutex) != 0) {
            CDispatcher_SendError2Router(cc->disp, "ISCore_CheckDefVerNum(): StarRec_PAL_MutexSignal() failed.");
            ret = 7;
        }
    }
    return ret;
}
