#include "scp.h"

typedef struct SpmMsg {
    int type;
    int a4;
    char *value;
    char dst[4];
    char name[4];
} SpmMsg;

typedef struct ISSpm {
    void *core;
    void *disp;
    void *cfg;
    void *comp;
    int busy;
    StarRec_PAL_Mutex mutex;
    char *matrix;
    int matrixNo;
    int sent;
    char *value;
} ISSpm;

int sISSpm_Reset(ISSpm *s) __asm__("FUN_00032a6c");
int sISCore_AddCheck(void *c, const char *name) __asm__("FUN_0002fa3c");
int ConfigMgr_GetValueString(void *c, const char *section, const char *key, const char **value, int *len);
int ConfigMgr_GetValueIntegerElem(void *c, const char *section, const char *key, int index, int *value);
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int size);
int GCFStruct_Init(SpmMsg **m);
int GCFStruct_AddGCFAddr(void *addr, const char *name);
int GCFStruct_AppendStringFV(SpmMsg *m, const char *key, const char *value);
int GCFStruct_AppendIntFV(SpmMsg *m, const char *key, int value);
int GCFStruct_FreeGCFStruct(SpmMsg *m);
int CDispatcher_SendGCFStruct2Router(void *d, SpmMsg *m);

static const char matrixFileKey[] __attribute__((aligned(4))) = "ISSpm_ConfMatrixFile";
static const char matrixNoListKey[] __attribute__((aligned(4))) = "ISSpm_ConfMatrixNoList";
const char spmGetVersionInfo[] __asm__("d_000534c0") __attribute__((visibility("hidden"), aligned(4))) = "SPM_GetVersionInfo";
const char spmName[] __asm__("d_000534d4") __attribute__((visibility("hidden"), aligned(4))) = "ISSpm";
static const char matrixIdent[] __attribute__((aligned(4))) = "confusion_matrix";
static const char matrixNoIdent[] __attribute__((aligned(4))) = "confusion_matrix_no";

static __inline__ int sISSpm_LoadMatrix(ISSpm *s, const char *name)
{
    int ret = 0;
    const char *text = NULL;
    int len = 0;

    if (s == NULL) {
        ret = 1;
    } else if (name == NULL) {
        ret = 1;
    } else if (*name == 0) {
        ret = 1;
    } else if (ConfigMgr_GetValueString(s->cfg, name, matrixFileKey, &text, &len) != 0) {
        ret = 7;
    } else if ((s->matrix = internStarRec_PAL_calloc(len + 1, 1)) == NULL) {
        ret = 5;
    } else {
        StarRec_PAL_strncpy(s->matrix, text, len);
        if (ConfigMgr_GetValueIntegerElem(s->cfg, name, matrixNoListKey, 0, &s->matrixNo) != 0) {
            ret = 7;
        } else if (s->matrixNo < 0) {
            ret = 7;
        }
        if (ret != 0) {
            if (s->matrix != NULL) {
                internStarRec_PAL_free(s->matrix);
                s->matrix = NULL;
            }
        }
    }
    return ret;
}

static __inline__ int sISSpm_SendRequest(ISSpm *s)
{
    int ret = 0;
    SpmMsg *m = NULL;

    if (GCFStruct_Init(&m) != 0) {
        ret = 7;
    } else if (GCFStruct_AddGCFAddr(m->dst, spmName) != 0) {
        ret = 7;
    } else if (GCFStruct_AddGCFAddr(m->name, spmGetVersionInfo) != 0) {
        ret = 7;
    } else {
        m->type = 1;
        m->value = s->value;
        if (GCFStruct_AppendStringFV(m, matrixIdent, s->matrix) != 0) {
            ret = 7;
        } else if (GCFStruct_AppendIntFV(m, matrixNoIdent, s->matrixNo) != 0) {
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

int sISSpm_CheckComp(ISSpm *s, const char *name) __asm__("FUN_00032abc");

int sISSpm_CheckComp(ISSpm *h, const char *name)
{
    int ret = 0;
    ISSpm *s = h;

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
        } else if (sISSpm_Reset(s) != 0) {
            ret = 7;
        } else if (sISSpm_LoadMatrix(s, name) != 0) {
            ret = 7;
        } else if (sISCore_AddCheck(s->core, spmGetVersionInfo) != 0) {
            ret = 7;
        } else {
            s->busy = 1;
            s->value++;
            if (sISSpm_SendRequest(s) != 0) {
                ret = 7;
            }
        }
        if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
            ret = 7;
        }
    }
    return ret;
}
