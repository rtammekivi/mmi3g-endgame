#include "scp.h"

typedef struct DefNode {
    void *next;
    char *value;
} DefNode;

typedef struct ISCoreDs {
    void *disp;
    int a4[2];
    StarRec_PAL_Mutex mutex;
    int a16[5];
    int state;
    int a40[9];
    DefNode *defs;
} ISCoreDs;

int CDispatcher_SendError2Router(void *d, const char *text);
int sISCore_ParseVerStr(ISCoreDs *c, const char *ver, unsigned char *major, unsigned char *minor, unsigned char *patch)
    __asm__("FUN_0002ca98");
int sISCore_SetDefVerNum(ISCoreDs *c, const char *name, unsigned char a, unsigned char b, unsigned char e) __asm__("FUN_0002cc00");
int sNameListD_Find(DefNode *list, const char *name, DefNode **out) __asm__("FUN_00031750");
int sNvList_Prepend(DefNode **pp, const char *name, const char *value) __asm__("FUN_00031648");
int ISCore_SetDefVerStr(ISCoreDs *c, const char *name, const char *ver) __asm__("FUN_0002dc10");

static __inline__ int sISCore_SetDefVerStr(ISCoreDs *s, const char *name, const char *ver)
{
    int ret = 0;
    DefNode *node = NULL;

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
        ret = sNameListD_Find(s->defs, name, &node);
        switch (ret) {
        case 0:
            if (node->value != NULL && *node->value != 0) {
                ret = 7;
            } else {
                unsigned int len = StarRec_PAL_strlen(ver);

                node->value = internStarRec_PAL_calloc(len + 1, 1);
                if (node->value == NULL) {
                    ret = 5;
                } else {
                    StarRec_PAL_strcpy(node->value, ver);
                }
            }
            break;
        case 6:
            ret = sNvList_Prepend(&s->defs, name, ver);
            break;
        default:
            ret = 7;
            break;
        }
    }
    return ret;
}

int ISCore_SetDefVerStr(ISCoreDs *c, const char *name, const char *ver)
{
    int ret = 0;
    ISCoreDs *s = c;
    unsigned char major = 0;
    unsigned char minor = 0;
    unsigned char patch = 0;

    if (s == NULL) {
        ret = 1;
    } else if (name == NULL) {
        CDispatcher_SendError2Router(s->disp, "ISCore_SetDefVerStr(): invalid parameter.");
        ret = 1;
    } else if (*name == 0) {
        CDispatcher_SendError2Router(s->disp, "ISCore_SetDefVerStr(): invalid parameter.");
        ret = 1;
    } else if (ver == NULL) {
        CDispatcher_SendError2Router(s->disp, "ISCore_SetDefVerStr(): invalid parameter.");
        ret = 1;
    } else if (*ver == 0) {
        CDispatcher_SendError2Router(s->disp, "ISCore_SetDefVerStr(): invalid parameter.");
        ret = 1;
    } else if (StarRec_PAL_MutexWait(s->mutex) != 0) {
        CDispatcher_SendError2Router(s->disp, "ISCore_SetDefVerStr(): StarRec_PAL_MutexWait() failed.");
        ret = 7;
    } else {
        if (s->state != 1 && s->state != 2) {
            CDispatcher_SendError2Router(s->disp, "ISCore_SetDefVerStr(): invalid state.");
            ret = 7;
        } else {
            switch (sISCore_ParseVerStr(s, ver, &major, &minor, &patch)) {
            case 0:
                ret = sISCore_SetDefVerNum(s, name, major, minor, patch);
                if (ret != 0) {
                    CDispatcher_SendError2Router(s->disp, "ISCore_SetDefVerStr(): sISCore_SetDefVerNum() failed.");
                }
                break;
            case 3:
                ret = sISCore_SetDefVerStr(s, name, ver);
                if (ret != 0) {
                    CDispatcher_SendError2Router(s->disp, "ISCore_SetDefVerStr(): sISCore_SetDefVerStr() failed.");
                }
                break;
            default:
                CDispatcher_SendError2Router(s->disp, "ISCore_SetDefVerStr(): sISCore_ParseVerStr() failed.");
                ret = 7;
                break;
            }
        }
        if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
            CDispatcher_SendError2Router(s->disp, "ISCore_SetDefVerStr(): StarRec_PAL_MutexSignal() failed.");
            ret = 7;
        }
    }
    return ret;
}
