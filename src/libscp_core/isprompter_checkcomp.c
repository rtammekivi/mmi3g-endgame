#include "scp.h"

typedef struct PrompterMsg {
    int type;
    int a4;
    char *value;
    char dst[4];
    char name[4];
} PrompterMsg;

typedef struct ISPrompter {
    void *core;
    void *disp;
    void *cfg;
    void *comp;
    int busy;
    StarRec_PAL_Mutex mutex;
    char *otdFile;
    const char *checkPrompts;
    int sent;
    char *value;
} ISPrompter;

int sISPrompter_Reset(ISPrompter *s) __asm__("FUN_00033330");
int sISCore_AddCheck(void *c, const char *name) __asm__("FUN_0002fa3c");
int ConfigMgr_GetValueString(void *c, const char *section, const char *key, const char **value, int *len);
int ConfigMgr_GetValueIntegerElemDef(void *c, const char *section, const char *key, int index, int min, int max,
                                     int def, int *value);
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int size);
int GCFStruct_Init(PrompterMsg **m);
int GCFStruct_AddGCFAddr(void *addr, const char *name);
int GCFStruct_AppendStringFV(PrompterMsg *m, const char *key, const char *value);
int GCFStruct_AppendIdentFV(PrompterMsg *m, const char *key, const char *value);
int GCFStruct_FreeGCFStruct(PrompterMsg *m);
int CDispatcher_SendGCFStruct2Router(void *d, PrompterMsg *m);

static const char otdFileKey[] __attribute__((aligned(4))) = "ISPrompter_OtdFile";
static const char checkPromptsCondKey[] __attribute__((aligned(4))) = "ISPrompter_CheckPromptsCond";
static const char starRecFalse[] __attribute__((aligned(4))) = "StarRec_FALSE";
static const char starRecTrue[] __attribute__((aligned(4))) = "StarRec_TRUE";
const char prompterCheckOtd[] __asm__("d_00053914") __attribute__((visibility("hidden"), aligned(4))) = "prompt_CheckOTD";
const char prompterName[] __asm__("d_00053924") __attribute__((visibility("hidden"), aligned(4))) = "ISPrompter";
static const char otdFileIdent[] __attribute__((aligned(4))) = "otd_file";
static const char checkPromptsIdent[] __attribute__((aligned(4))) = "check_prompts";

static __inline__ int sISPrompter_LoadOtdFile(ISPrompter *s, const char *name)
{
    int ret = 0;
    const char *text = NULL;
    int len = 0;
    int cond = 0;

    if (s == NULL) {
        ret = 1;
    } else if (name == NULL) {
        ret = 1;
    } else if (*name == 0) {
        ret = 1;
    } else if (ConfigMgr_GetValueString(s->cfg, name, otdFileKey, &text, &len) != 0) {
        ret = 7;
    } else if ((s->otdFile = internStarRec_PAL_calloc(len + 1, 1)) == NULL) {
        ret = 5;
    } else {
        StarRec_PAL_strncpy(s->otdFile, text, len);
        if (ConfigMgr_GetValueIntegerElemDef(s->cfg, name, checkPromptsCondKey, 0, 0, 1, 0, &cond) != 0) {
            ret = 7;
        } else if (cond == 0) {
            s->checkPrompts = starRecFalse;
        } else if (cond == 1) {
            s->checkPrompts = starRecTrue;
        } else {
            ret = 7;
        }
        if (ret != 0) {
            if (s->otdFile != NULL) {
                internStarRec_PAL_free(s->otdFile);
                s->otdFile = NULL;
            }
            if (s->checkPrompts != NULL) {
                s->checkPrompts = NULL;
            }
        }
    }
    return ret;
}

static __inline__ int sISPrompter_SendRequest(ISPrompter *s)
{
    int ret = 0;
    PrompterMsg *m = NULL;

    if (GCFStruct_Init(&m) != 0) {
        ret = 7;
    } else if (GCFStruct_AddGCFAddr(m->dst, prompterName) != 0) {
        ret = 7;
    } else if (GCFStruct_AddGCFAddr(m->name, prompterCheckOtd) != 0) {
        ret = 7;
    } else {
        m->type = 1;
        m->value = s->value;
        if (GCFStruct_AppendStringFV(m, otdFileIdent, s->otdFile) != 0) {
            ret = 7;
        } else if (GCFStruct_AppendIdentFV(m, checkPromptsIdent, s->checkPrompts) != 0) {
            ret = 7;
        } else if (CDispatcher_SendGCFStruct2Router(s->disp, m) != 0) {
            ret = 7;
        } else {
            s->sent = 1;
            m = NULL;
        }
    }
    if (ret != 0) {
        if (m != NULL) {
            GCFStruct_FreeGCFStruct(m);
        }
    }
    return ret;
}

int sISPrompter_CheckComp(ISPrompter *s, const char *name) __asm__("FUN_00033384");

int sISPrompter_CheckComp(ISPrompter *h, const char *name)
{
    int ret = 0;
    ISPrompter *s = h;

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
        } else if (sISPrompter_Reset(s) != 0) {
            ret = 7;
        } else if (sISPrompter_LoadOtdFile(s, name) != 0) {
            ret = 7;
        } else if (sISCore_AddCheck(s->core, prompterCheckOtd) != 0) {
            ret = 7;
        } else {
            s->busy = 1;
            s->value++;
            if (sISPrompter_SendRequest(s) != 0) {
                ret = 7;
            }
        }
        if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
            ret = 7;
        }
    }
    return ret;
}
