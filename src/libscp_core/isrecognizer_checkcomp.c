#include "scp.h"

typedef struct RecognizerMsg {
    int type;
    int a4;
    char *value;
    char dst[4];
    char name[4];
} RecognizerMsg;

typedef struct ISRecognizer {
    void *core;
    void *disp;
    void *cfg;
    void *comp;
    int busy;
    StarRec_PAL_Mutex mutex;
    char *ardFile;
    char *brdFile;
    char **vePatterns;
    char **tePatterns;
    char *checkCoverage;
    int sent;
    char *value;
} ISRecognizer;

int sISRecognizer_Reset(ISRecognizer *s) __asm__("FUN_00033e08");
int sISCore_AddCheck(void *c, const char *name) __asm__("FUN_0002fa3c");
int sConfig_DupString(ISRecognizer *s, const char *section, const char *key, char **out) __asm__("FUN_00033c20");
int sSSS_GetValueArray(ISRecognizer *s, const char *section, const char *key, char ***out) __asm__("FUN_00033cb4");
int GCFStruct_Init(RecognizerMsg **m);
int GCFStruct_AddGCFAddr(void *addr, const char *name);
int GCFStruct_AppendStringFV(RecognizerMsg *m, const char *key, const char *value);
int GCFStruct_AppendIdentFV(RecognizerMsg *m, const char *key, const char *value);
int GCFStruct_InitListFV(void **fv, const char *key);
int GCFStruct_AppendStringListFV(void *fv, const char *value);
int GCFStruct_AppendFV(RecognizerMsg *m, void *fv);
int GCFStruct_FreeFV(void *fv);
int GCFStruct_FreeGCFStruct(RecognizerMsg *m);
int CDispatcher_SendGCFStruct2Router(void *d, RecognizerMsg *m);

static const char ardFileKey[] __attribute__((aligned(4))) = "ISRecognizer_ArdFile";
static const char brdFileKey[] __attribute__((aligned(4))) = "ISRecognizer_BrdFile";
static const char checkCoverageKey[] __attribute__((aligned(4))) = "ISRecognizer_CheckCoverage";
static const char vePatternListKey[] __attribute__((aligned(4))) = "ISRecognizer_VePatternList";
static const char tePatternListKey[] __attribute__((aligned(4))) = "ISRecognizer_TePatternList";
const char recognizerCheckDsr[] __asm__("d_00053dbc") __attribute__((visibility("hidden"), aligned(4))) = "DSR_CheckDSR";
const char recognizerName[] __asm__("d_00053dcc") __attribute__((visibility("hidden"), aligned(4))) = "ISRecognizer";
static const char ardFileIdent[] __attribute__((aligned(4))) = "ard_file";
static const char brdFileIdent[] __attribute__((aligned(4))) = "brd_file";
static const char vePatternListIdent[] __attribute__((aligned(4))) = "ve_pattern_list";
static const char tePatternListIdent[] __attribute__((aligned(4))) = "te_pattern_list";
static const char checkCoverageIdent[] __attribute__((aligned(4))) = "check_coverage";

static __inline__ int sISRecognizer_LoadConfig(ISRecognizer *s, const char *name)
{
    int ret = 0;

    if (s == NULL) {
        ret = 1;
    } else if (name == NULL) {
        ret = 1;
    } else if (*name == 0) {
        ret = 1;
    } else if (sConfig_DupString(s, name, ardFileKey, &s->ardFile) != 0) {
        ret = 7;
    } else if (sConfig_DupString(s, name, brdFileKey, &s->brdFile) != 0) {
        ret = 7;
    } else if (sConfig_DupString(s, name, checkCoverageKey, &s->checkCoverage) != 0) {
        ret = 7;
    } else {
        ret = sSSS_GetValueArray(s, name, vePatternListKey, &s->vePatterns);
        if (ret == 6) {
            ret = 0;
        }
        if (ret == 0) {
            ret = sSSS_GetValueArray(s, name, tePatternListKey, &s->tePatterns);
            if (ret == 6) {
                ret = 0;
            }
        }
    }
    if (ret != 0 && s != NULL) {
        if (s->ardFile != NULL) {
            internStarRec_PAL_free(s->ardFile);
            s->ardFile = NULL;
        }
        if (s->brdFile != NULL) {
            internStarRec_PAL_free(s->brdFile);
            s->brdFile = NULL;
        }
        if (s->vePatterns != NULL) {
            char **p = s->vePatterns;

            while (*p != NULL) {
                internStarRec_PAL_free(*p++);
            }
            internStarRec_PAL_free(s->vePatterns);
            s->vePatterns = NULL;
        }
        if (s->tePatterns != NULL) {
            char **p = s->tePatterns;

            while (*p != NULL) {
                internStarRec_PAL_free(*p++);
            }
            internStarRec_PAL_free(s->tePatterns);
            s->tePatterns = NULL;
        }
        if (s->checkCoverage != NULL) {
            internStarRec_PAL_free(s->checkCoverage);
            s->checkCoverage = NULL;
        }
    }
    return ret;
}

static __inline__ int sISRecognizer_SendRequest(ISRecognizer *s)
{
    int ret = 0;
    RecognizerMsg *m = NULL;
    void *fv = NULL;
    char **p;

    if (GCFStruct_Init(&m) != 0) {
        ret = 7;
    } else if (GCFStruct_AddGCFAddr(m->dst, recognizerName) != 0) {
        ret = 7;
    } else if (GCFStruct_AddGCFAddr(m->name, recognizerCheckDsr) != 0) {
        ret = 7;
    } else {
        m->type = 1;
        m->value = s->value;
        if (GCFStruct_AppendStringFV(m, ardFileIdent, s->ardFile) != 0) {
            ret = 7;
        } else if (GCFStruct_AppendStringFV(m, brdFileIdent, s->brdFile) != 0) {
            ret = 7;
        } else if (GCFStruct_InitListFV(&fv, vePatternListIdent) != 0) {
            ret = 7;
        } else {
            p = s->vePatterns;
            while (p != NULL && *p != NULL && ret == 0) {
                if (GCFStruct_AppendStringListFV(fv, *p) != 0) {
                    ret = 7;
                } else {
                    p++;
                }
            }
            if (ret == 0) {
                if (GCFStruct_AppendFV(m, fv) != 0) {
                    ret = 7;
                } else {
                    fv = NULL;
                    if (GCFStruct_InitListFV(&fv, tePatternListIdent) != 0) {
                        ret = 7;
                    } else {
                        p = s->tePatterns;
                        while (p != NULL && *p != NULL && ret == 0) {
                            if (GCFStruct_AppendStringListFV(fv, *p) != 0) {
                                ret = 7;
                            } else {
                                p++;
                            }
                        }
                        if (ret == 0) {
                            if (GCFStruct_AppendFV(m, fv) != 0) {
                                ret = 7;
                            } else {
                                fv = NULL;
                                if (GCFStruct_AppendIdentFV(m, checkCoverageIdent, s->checkCoverage) != 0) {
                                    ret = 7;
                                } else if (CDispatcher_SendGCFStruct2Router(s->disp, m) != 0) {
                                    ret = 7;
                                } else {
                                    m = NULL;
                                    s->sent = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (ret != 0) {
        if (fv != NULL) {
            GCFStruct_FreeFV(fv);
        }
        if (m != NULL) {
            GCFStruct_FreeGCFStruct(m);
        }
    }
    return ret;
}

int sISRecognizer_CheckComp(ISRecognizer *s, const char *name) __asm__("FUN_00033ed4");

int sISRecognizer_CheckComp(ISRecognizer *h, const char *name)
{
    int ret = 0;
    ISRecognizer *s = h;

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
        } else if (sISRecognizer_Reset(s) != 0) {
            ret = 7;
        } else if (sISRecognizer_LoadConfig(s, name) != 0) {
            ret = 7;
        } else if (sISCore_AddCheck(s->core, recognizerCheckDsr) != 0) {
            ret = 7;
        } else {
            s->busy = 1;
            s->value++;
            if (sISRecognizer_SendRequest(s) != 0) {
                ret = 7;
            }
        }
        if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
            ret = 7;
        }
    }
    return ret;
}
