#include "scp.h"

typedef struct GddGcf {
    int type;
    int a4;
    char *value;
    void *service;
    void *message;
} GddGcf;

typedef struct ISGcfGdm {
    void *core;
    void *disp;
    void *svc;
    void *comp;
    int pending;
    StarRec_PAL_Mutex mutex;
    char *gddName;
    int active;
    char *value;
} ISGcfGdm;

static const char gddFileNameKey[] __attribute__((aligned(4))) = "ISGcfGdm_GddFileName";
const char gdmGetDlgVerInfo[] __attribute__((visibility("hidden"), aligned(4))) = "GDM_GetDlgVerInfo";
const char gdmName[] __attribute__((visibility("hidden"), aligned(4))) = "ISGcfGdm";
static const char gddNameIdent[] __attribute__((aligned(4))) = "gddname";

int GCFStruct_Init(GddGcf **gcf);
int GCFStruct_AddGCFAddr(void **addr, const char *name);
int GCFStruct_AppendStringFV(GddGcf *gcf, const char *ident, const char *value);
int GCFStruct_FreeGCFStruct(GddGcf *gcf);
int CDispatcher_SendGCFStruct2Router(void *d, GddGcf *gcf);
int ConfigMgr_GetValueString(void *c, const char *section, const char *key, const char **value, int *len);
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int size);
int sISCore_AddCheck(void *c, const char *name) __asm__("FUN_0002fa3c");
int sISGcfGdm_Reset(ISGcfGdm *s) __asm__("FUN_00032214");
int sISGcfGdm_RequestGddName(ISGcfGdm *s, const char *section) __asm__("FUN_00032260");

static __inline__ int sISGcfGdm_LoadGddName(ISGcfGdm *s, const char *section)
{
    int ret = 0;
    const char *text = NULL;
    int len = 0;

    if (*section == 0) {
        ret = 1;
    } else if (ConfigMgr_GetValueString(s->svc, section, gddFileNameKey, &text, &len) != 0) {
        ret = 7;
    } else {
        s->gddName = internStarRec_PAL_calloc(len + 1, 1);
        if (s->gddName == NULL) {
            ret = 5;
        } else {
            StarRec_PAL_strncpy(s->gddName, text, len);
        }
    }
    return ret;
}

static __inline__ int sISGcfGdm_SendGddName(ISGcfGdm *s)
{
    int ret = 0;
    GddGcf *gcf = NULL;

    if (GCFStruct_Init(&gcf) != 0) {
        ret = 7;
    } else if (GCFStruct_AddGCFAddr(&gcf->service, gdmName) != 0) {
        ret = 7;
    } else if (GCFStruct_AddGCFAddr(&gcf->message, gdmGetDlgVerInfo) != 0) {
        ret = 7;
    } else {
        gcf->type = 1;
        gcf->value = s->value;
        if (GCFStruct_AppendStringFV(gcf, gddNameIdent, s->gddName) != 0) {
            ret = 7;
        } else if (CDispatcher_SendGCFStruct2Router(s->disp, gcf) != 0) {
            ret = 7;
        } else {
            s->active = 1;
            gcf = NULL;
        }
    }
    if (ret != 0) {
        if (gcf != NULL) {
            GCFStruct_FreeGCFStruct(gcf);
        }
    }
    return ret;
}

int sISGcfGdm_RequestGddName(ISGcfGdm *c, const char *section)
{
    int ret = 0;
    ISGcfGdm *s = c;

    if (s == NULL) {
        ret = 1;
    } else if (section == NULL) {
        ret = 1;
    } else if (*section == 0) {
        ret = 1;
    } else if (StarRec_PAL_MutexWait(s->mutex) != 0) {
        ret = 7;
    } else {
        if (s->pending != 0) {
            ret = 2;
        } else if (sISGcfGdm_Reset(s) != 0) {
            ret = 7;
        } else if (sISGcfGdm_LoadGddName(s, section) != 0) {
            ret = 7;
        } else if (sISCore_AddCheck(s->core, gdmGetDlgVerInfo) != 0) {
            ret = 7;
        } else {
            s->pending = 1;
            s->value++;
            if (sISGcfGdm_SendGddName(s) != 0) {
                ret = 7;
            }
        }
        if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
            ret = 7;
        }
    }
    return ret;
}
