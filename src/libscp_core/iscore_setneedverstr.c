#include "scp.h"

typedef struct NeedNode NeedNode;

typedef struct ISCoreNv {
    void *disp;
    int a4[2];
    StarRec_PAL_Mutex mutex;
    int a16[5];
    int state;
    int a40[9];
    NeedNode *need;
} ISCoreNv;

int CDispatcher_SendError2Router(void *d, const char *text);
int sISCore_ParseVerStr(ISCoreNv *c, const char *ver, unsigned char *major, unsigned char *minor, unsigned char *patch)
    __asm__("FUN_0002ca98");
int sISCore_SetNeedVerNum(ISCoreNv *c, const char *name, unsigned char a, unsigned char b, unsigned char e) __asm__("FUN_0002ccb0");
int sNameListD_Find(NeedNode *list, const char *name, NeedNode **out) __asm__("FUN_00031750");
int sNvList_Prepend(NeedNode **pp, const char *name, const char *value) __asm__("FUN_00031648");
int sStrNode_Push(NeedNode *o, const char *s) __asm__("FUN_000317d0");
int ISCore_SetNeedVerStr(ISCoreNv *c, const char *name, const char *ver) __asm__("FUN_0002ff80");

static __inline__ int sISCore_SetNeedVerStr(ISCoreNv *s, const char *name, const char *ver)
{
    int ret = 0;
    NeedNode *node = NULL;

    if (s == NULL) {
        ret = 1;
    } else if (name == NULL) {
        ret = 1;
    } else if (*name == 0) {
        ret = 1;
    } else if (ver == NULL) {
        ret = 1;
    } else if (*ver == 0) {
        ret = 1;
    } else {
        ret = sNameListD_Find(s->need, name, &node);
        if (ret != 0) {
            if (ret == 6) {
                ret = sNvList_Prepend(&s->need, name, NULL);
                if (ret == 0) {
                    node = s->need;
                }
            } else {
                ret = 7;
            }
        }
        if (ret == 0) {
            ret = sStrNode_Push(node, ver);
        }
    }
    return ret;
}

int ISCore_SetNeedVerStr(ISCoreNv *c, const char *name, const char *ver)
{
    int ret = 0;
    ISCoreNv *s = c;
    unsigned char major = 0;
    unsigned char minor = 0;
    unsigned char patch = 0;

    if (s == NULL) {
        ret = 1;
    } else if (name == NULL) {
        CDispatcher_SendError2Router(s->disp, "ISCore_SetNeedVerStr(): invalid parameter.");
        ret = 1;
    } else if (*name == 0) {
        CDispatcher_SendError2Router(s->disp, "ISCore_SetNeedVerStr(): invalid parameter.");
        ret = 1;
    } else if (ver == NULL) {
        CDispatcher_SendError2Router(s->disp, "ISCore_SetNeedVerStr(): invalid parameter.");
        ret = 1;
    } else if (*ver == 0) {
        CDispatcher_SendError2Router(s->disp, "ISCore_SetNeedVerStr(): invalid parameter.");
        ret = 1;
    } else if (StarRec_PAL_MutexWait(s->mutex) != 0) {
        CDispatcher_SendError2Router(s->disp, "ISCore_SetNeedVerStr(): StarRec_PAL_MutexWait() failed.");
        ret = 7;
    } else {
        if (s->state != 1 && s->state != 2) {
            CDispatcher_SendError2Router(s->disp, "ISCore_SetNeedVerStr(): invalid state.");
            ret = 7;
        } else {
            switch (sISCore_ParseVerStr(s, ver, &major, &minor, &patch)) {
            case 0:
                ret = sISCore_SetNeedVerNum(s, name, major, minor, patch);
                if (ret != 0) {
                    CDispatcher_SendError2Router(s->disp, "ISCore_SetNeedVerStr(): sISCore_SetNeedVerNum() failed.");
                }
                break;
            case 3:
                ret = sISCore_SetNeedVerStr(s, name, ver);
                if (ret != 0) {
                    CDispatcher_SendError2Router(s->disp, "ISCore_SetNeedVerStr(): sISCore_SetNeedVerStr() failed.");
                }
                break;
            default:
                CDispatcher_SendError2Router(s->disp, "ISCore_SetNeedVerStr(): sISCore_ParseVerStr() failed.");
                ret = 7;
                break;
            }
        }
        if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
            CDispatcher_SendError2Router(s->disp, "ISCore_SetNeedVerStr(): StarRec_PAL_MutexSignal() failed.");
            ret = 7;
        }
    }
    return ret;
}
