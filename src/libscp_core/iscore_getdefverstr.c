#include "scp.h"

typedef struct GsStrElem {
    void *next;
    char *value;
} GsStrElem;

typedef struct GsNumElem {
    int a0;
    int set;
    unsigned char v[3];
} GsNumElem;

typedef struct GsString {
    char *text;
    int size;
} GsString;

typedef struct ISCoreGs {
    void *disp;
    int a4[2];
    StarRec_PAL_Mutex mutex;
    int a16[5];
    int state;
    int a40[9];
    GsStrElem *strList;
    void *numList;
} ISCoreGs;

int CDispatcher_SendError2Router(void *d, const char *text);
int sNameListD_Find(GsStrElem *list, const char *name, GsStrElem **out) __asm__("FUN_00031750");
int sDefVerNumList_GetElem(void *list, const char *name, GsNumElem **out) __asm__("FUN_000314e8");
int dynstring_init(GsString **ds);
int dynstring_deInit(GsString **ds);
int dynstring_sprintf(GsString *ds, const char *format, ...);
int ISCore_GetDefVerStr(ISCoreGs *c, const char *name, char **out) __asm__("FUN_00030b28");
extern const char invalidState[] __asm__("d_00050800") __attribute__((visibility("hidden")));
extern const char versionFormat[] __asm__("d_00050e14") __attribute__((visibility("hidden")));

int ISCore_GetDefVerStr(ISCoreGs *c, const char *name, char **out)
{
    int ret = 0;
    ISCoreGs *s = c;
    GsStrElem *strElem = NULL;
    GsNumElem *numElem = NULL;
    GsString *ds = NULL;

    if (s == NULL) {
        ret = 1;
    } else if (name == NULL) {
        CDispatcher_SendError2Router(s->disp, "ISCore_GetDefVerStr(): invalid parameter.");
        ret = 1;
    } else if (*name == 0) {
        CDispatcher_SendError2Router(s->disp, "ISCore_GetDefVerStr(): invalid parameter.");
        ret = 1;
    } else if (out == NULL) {
        CDispatcher_SendError2Router(s->disp, "ISCore_GetDefVerStr(): invalid parameter.");
        ret = 1;
    } else if (StarRec_PAL_MutexWait(s->mutex) != 0) {
        CDispatcher_SendError2Router(s->disp, "ISCore_GetDefVerStr(): StarRec_PAL_MutexWait() failed.");
        ret = 7;
    } else {
        if (s->state == 0) {
            CDispatcher_SendError2Router(s->disp, invalidState);
            ret = 7;
        } else {
            ret = sNameListD_Find(s->strList, name, &strElem);
            switch (ret) {
            case 0:
                *out = internStarRec_PAL_calloc(StarRec_PAL_strlen(strElem->value) + 1, 1);
                if (*out == NULL) {
                    CDispatcher_SendError2Router(s->disp, "ISCore_GetDefVerStr(): no memory available.");
                    ret = 5;
                } else {
                    StarRec_PAL_strcpy(*out, strElem->value);
                }
                break;
            case 6:
                ret = sDefVerNumList_GetElem(s->numList, name, &numElem);
                if (ret != 0) {
                    CDispatcher_SendError2Router(s->disp,
                                                 "ISCore_GetDefVerStr(): ISCore_DefVerNumList_GetElem() failed.");
                } else {
                    if (dynstring_init(&ds) != 0) {
                        CDispatcher_SendError2Router(s->disp, "ISCore_GetDefVerStr(): dynstring_init() failed.");
                        ret = 7;
                    } else if (dynstring_sprintf(ds, versionFormat, numElem->v[0], numElem->v[1], numElem->v[2]) != 0) {
                        CDispatcher_SendError2Router(s->disp, "ISCore_GetDefVerStr(): dynstring_sprintf() failed.");
                        ret = 7;
                    } else {
                        *out = internStarRec_PAL_calloc(ds->size, 1);
                        if (*out == NULL) {
                            CDispatcher_SendError2Router(s->disp, "ISCore_GetDefVerStr(): no memory available.");
                            ret = 5;
                        } else {
                            StarRec_PAL_strcpy(*out, ds->text);
                        }
                    }
                    if (ds != NULL) {
                        if (dynstring_deInit(&ds) != 0) {
                            CDispatcher_SendError2Router(s->disp, "ISCore_GetDefVerStr(): dynstring_deInit() failed.");
                            ret = 7;
                        }
                    }
                }
                break;
            default:
                CDispatcher_SendError2Router(s->disp,
                                             "ISCore_GetDefVerStr(): ISCore_DefVerStrList_GetElem() failed.");
                break;
            }
        }
        if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
            CDispatcher_SendError2Router(s->disp, "ISCore_GetDefVerStr(): StarRec_PAL_MutexSignal() failed.");
            ret = 7;
        }
    }
    return ret;
}
