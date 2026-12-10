#include "scp.h"

typedef struct CvNode {
    const char *name;
    char *val;
    unsigned char major;
    unsigned char minor;
} CvNode;

typedef struct CvCore {
    void *disp;
    int a4[2];
    StarRec_PAL_Mutex mutex;
    int a16[5];
    int state;
    int a40[6];
    void *a64[3];
    void *strList;
    void *numList;
} CvCore;

int CDispatcher_SendError2Router(void *d, const char *text);
int sISCore_ParseVerStr(CvCore *c, const char *ver, unsigned char *a, unsigned char *b, unsigned char *d)
    __asm__("FUN_0002ca98");
int sNameListC_Find(void *list, const char *name, void *out) __asm__("FUN_000314e8");
int sNameListD_Find(void *list, const char *name, void *out) __asm__("FUN_00031750");
typedef struct VNum {
    unsigned char major;
    unsigned char minor;
    struct VNum *next;
} VNum;

typedef struct VStr {
    char *val;
    struct VStr *next;
} VStr;

typedef struct VNameNum {
    const char *name;
    int a4;
    int a8;
    VNum *list;
} VNameNum;

typedef struct VNameStr {
    const char *name;
    int a4;
    VStr *list;
} VNameStr;

int ISCore_CheckNeedVerStr(CvCore *c, const char *name, const char *ver, int *out) __asm__("FUN_00030540");
int ISCore_CheckDefVerStr(CvCore *c, const char *name, const char *ver, int *out) __asm__("FUN_00030754");

int ISCore_CheckNeedVerStr(CvCore *c, const char *name, const char *ver, int *out)
{
    register CvCore *cc __asm__("r8") = c;
    int ret = 0;
    CvNode *str = NULL;
    CvNode *num = NULL;
    unsigned char maj = 0;
    unsigned char min = 0;
    unsigned char *pmin = &min;
    unsigned char patch = 0;
    unsigned char *ppatch = &patch;

    __asm__ ("" : "+r" (ret));
    if (cc == NULL) {
        ret = 1;
    } else if (name == NULL) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_CheckNeedVerStr(): invalid parameter.");
        ret = 1;
    } else if (*name == 0) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_CheckNeedVerStr(): invalid parameter.");
        ret = 1;
    } else if (ver == NULL) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_CheckNeedVerStr(): invalid parameter.");
        ret = 1;
    } else if (*ver == 0) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_CheckNeedVerStr(): invalid parameter.");
        ret = 1;
    } else if (out == NULL) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_CheckNeedVerStr(): invalid parameter.");
        ret = 1;
    } else if (StarRec_PAL_MutexWait(cc->mutex) != 0) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_CheckNeedVerStr(): StarRec_PAL_MutexWait() failed.");
        ret = 7;
    } else {
        *out = 3;
        switch (sISCore_ParseVerStr(cc, ver, &maj, pmin, ppatch)) {
        case 0:
            ret = sNameListC_Find(cc->numList, name, &num);
            switch (ret) {
            case 0:
                if (maj == num->major && *pmin <= num->minor) {
                    *out = 1;
                }
                break;
            case 6:
                break;
            default:
                CDispatcher_SendError2Router(cc->disp,
                                             "ISCore_CheckNeedVerStr(): ISCore_DefVerNumList_GetElem() failed.");
                break;
            }
            break;
        case 3:
            ret = sNameListD_Find(cc->strList, name, &str);
            switch (ret) {
            case 0:
                if (StarRec_PAL_strcmp(ver, str->val) == 0) {
                    *out = 1;
                }
                break;
            case 6:
                break;
            default:
                CDispatcher_SendError2Router(cc->disp,
                                             "ISCore_CheckNeedVerStr(): ISCore_DefVerStrList_GetElem() failed.");
                break;
            }
            break;
        default:
            CDispatcher_SendError2Router(cc->disp, "ISCore_CheckNeedVerStr(): sISCore_ParseVerStr() failed.");
            ret = 7;
            break;
        }
        if (StarRec_PAL_MutexSignal(cc->mutex) != 0) {
            CDispatcher_SendError2Router(cc->disp, "ISCore_CheckNeedVerStr(): StarRec_PAL_MutexSignal() failed.");
            ret = 7;
        }
    }
    return ret;
}

int ISCore_CheckDefVerStr(CvCore *c, const char *name, const char *ver, int *out)
{
    register CvCore *cc __asm__("r9") = c;
    int ret = 0;
    VNameStr *str = NULL;
    VNameNum *num = NULL;
    unsigned char maj = 0;
    unsigned char min = 0;
    unsigned char *pmin = &min;
    unsigned char patch = 0;
    unsigned char *ppatch = &patch;

    __asm__("" : "+r"(ret));
    if (cc == NULL) {
        ret = 1;
    } else if (name == NULL) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_CheckNeedVerStr(): invalid parameter.");
        ret = 1;
    } else if (*name == 0) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_CheckDefVerStr(): invalid parameter.");
        ret = 1;
    } else if (ver == NULL) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_CheckDefVerStr(): invalid parameter.");
        ret = 1;
    } else if (*ver == 0) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_CheckDefVerStr(): invalid parameter.");
        ret = 1;
    } else if (out == NULL) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_CheckDefVerStr(): invalid parameter.");
        ret = 1;
    } else if (StarRec_PAL_MutexWait(cc->mutex) != 0) {
        CDispatcher_SendError2Router(cc->disp, "ISCore_CheckDefVerStr(): StarRec_PAL_MutexWait() failed.");
        ret = 7;
    } else {
        *out = 1;
        switch (sISCore_ParseVerStr(cc, ver, &maj, pmin, ppatch)) {
        case 0:
            ret = sNameListC_Find(cc->numList, name, &num);
            switch (ret) {
            case 0: {
                VNum *n = num->list;
                if (n != NULL && *out != 3) {
                    unsigned char m = maj;
                    unsigned char *pm = pmin;
                    do {
                        unsigned char mj = n->major;
                        if (m != mj || *pm < n->minor) {
                            *out = 3;
                        } else {
                            n = n->next;
                        }
                    } while (n != NULL && *out != 3);
                }
                break;
            }
            case 6:
                break;
            default:
                CDispatcher_SendError2Router(cc->disp,
                                             "ISCore_CheckDefVerStr(): ISCore_DefVerNumList_GetElem() failed.");
                break;
            }
            break;
        case 3:
            ret = sNameListD_Find(cc->strList, name, &str);
            switch (ret) {
            case 0: {
                VStr *s = str->list;
                while (s != NULL && *out != 3) {
                    if (StarRec_PAL_strcmp(ver, s->val) == 0) {
                        s = s->next;
                    } else {
                        *out = 3;
                    }
                }
                break;
            }
            case 6:
                break;
            default:
                CDispatcher_SendError2Router(cc->disp,
                                             "ISCore_CheckDefVerStr(): ISCore_DefVerStrList_GetElem() failed.");
                break;
            }
            break;
        default:
            CDispatcher_SendError2Router(cc->disp, "ISCore_CheckDefVerStr(): sISCore_ParseVerStr() failed.");
            ret = 7;
            break;
        }
        if (StarRec_PAL_MutexSignal(cc->mutex) != 0) {
            CDispatcher_SendError2Router(cc->disp, "ISCore_CheckDefVerStr(): StarRec_PAL_MutexSignal() failed.");
            ret = 7;
        }
    }
    return ret;
}
