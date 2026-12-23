#include "scp.h"

typedef struct CommonComp {
    void *id;
    int handle;
    char **defaultCalls;
} CommonComp;

typedef struct ISCommon {
    void *core;
    void *disp;
    void *cfg;
    CommonComp *comp;
    int busy;
    StarRec_PAL_Mutex mutex;
    char **calls;
    int pending;
    int id;
} ISCommon;

typedef struct CommonString {
    char *text;
} CommonString;

int sISCommon_Reset(ISCommon *s) __asm__("FUN_00031918");
int sISCore_AddCheck(void *c, const char *name) __asm__("FUN_0002fa3c");
int ConfigMgr_GetNumValueElems(void *c, const char *section, const char *key, unsigned int *count);
int ConfigMgr_GetValueStringElem(void *c, const char *section, const char *key, int index, const char **text, int *len);
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int size);
int dynstring_init(CommonString **ds);
int dynstring_deInit(CommonString **ds);
int dynstring_reset(CommonString *ds);
int dynstring_sprintf(CommonString *ds, const char *format, ...);
int CDispatcher_SendMsg2Router(void *d, const char *msg);

static const char callNameListKey[] __attribute__((aligned(4))) = "ISCommon_CallNameList";
static const char callFormat[] __attribute__((aligned(4))) = "CALL %s:%d %s;";
const char commonName[] __asm__("d_00052ca0") __attribute__((visibility("hidden"), aligned(4))) = "ISCommon";

static __inline__ int sISCommon_LoadCalls(ISCommon *s, const char *name)
{
    int ret = 0;
    char *buf = NULL;
    const char *text = NULL;
    int len = 0;
    unsigned int n = 0;
    unsigned int i;
    int found = 0;

    if (s == NULL) {
        ret = 1;
    } else if (name == NULL) {
        ret = 1;
    } else if (*name == 0) {
        ret = 1;
    } else {
        switch (ConfigMgr_GetNumValueElems(s->cfg, name, callNameListKey, &n)) {
        case 0:
            found = 1;
            break;
        case 9:
            break;
        default:
            ret = 1;
            break;
        }
        if (found && ret == 0) {
            s->calls = internStarRec_PAL_calloc(n + 1, 4);
            if (s->calls == NULL) {
                ret = 5;
            } else {
                for (i = 0; (i < n) & (ret == 0); i++) {
                    if (ConfigMgr_GetValueStringElem(s->cfg, name, callNameListKey, i, &text, &len) != 0) {
                        ret = 7;
                    } else if ((buf = internStarRec_PAL_calloc(len + 1, 1)) == NULL) {
                        ret = 5;
                    } else {
                        StarRec_PAL_strncpy(buf, text, len);
                        s->calls[i] = buf;
                        buf = NULL;
                    }
                }
                if (ret != 0) {
                    if (buf != NULL) {
                        internStarRec_PAL_free(buf);
                    }
                    if (s->calls != NULL) {
                        char **p = s->calls;

                        while (*p != NULL) {
                            internStarRec_PAL_free(*p++);
                        }
                        internStarRec_PAL_free(s->calls);
                        s->calls = NULL;
                    }
                }
            }
        }
    }
    return ret;
}

static __inline__ int sISCommon_SendCalls(ISCommon *s)
{
    int ret = 0;
    CommonString *ds = NULL;
    char **p;

    if (s == NULL) {
        ret = 1;
    } else if (dynstring_init(&ds) != 0) {
        ret = 7;
    } else {
        if (s->calls != NULL) {
            p = s->calls;
        } else {
            p = s->comp->defaultCalls;
        }
        while (*p != NULL && ret == 0) {
            if (dynstring_sprintf(ds, callFormat, commonName, s->id, *p) != 0) {
                ret = 7;
            } else if (CDispatcher_SendMsg2Router(s->disp, ds->text) != 0) {
                ret = 7;
            } else {
                s->pending++;
                if (dynstring_reset(ds) != 0) {
                    ret = 7;
                } else {
                    p++;
                }
            }
        }
        if (dynstring_deInit(&ds) != 0) {
            ret = 7;
        }
    }
    return ret;
}

int sISCommon_Load(ISCommon *s, const char *name) __asm__("FUN_0003197c");

int sISCommon_Load(ISCommon *h, const char *name)
{
    int ret = 0;
    ISCommon *s = h;
    char **p;

    if (s == NULL) {
        ret = 1;
    } else if (name == NULL) {
        ret = 1;
    } else if (*name == 0) {
        ret = 1;
    } else if (StarRec_PAL_MutexWait(s->mutex) != 0) {
        ret = 7;
    } else {
        if (s->busy != 0) {
            ret = 2;
        } else if (sISCommon_Reset(s) != 0) {
            ret = 7;
        } else if (sISCommon_LoadCalls(s, name) != 0) {
            ret = 7;
        } else {
            if (s->calls != NULL) {
                p = s->calls;
            } else {
                p = s->comp->defaultCalls;
            }
            while (*p != NULL) {
                if (sISCore_AddCheck(s->core, *p) != 0) {
                    ret = 7;
                } else {
                    p++;
                }
            }
            if (ret == 0) {
                s->busy = 1;
                s->id++;
                if (sISCommon_SendCalls(s) != 0) {
                    ret = 7;
                }
            }
        }
        if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
            ret = 7;
        }
    }
    return ret;
}
