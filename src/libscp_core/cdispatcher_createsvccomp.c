#include "cdchannel.h"

typedef struct SvcDesc {
    const char *name;
    int (*init)(void **comp, void *disp, void *cfg, void *arg);
    void *deinit;
    void *arg;
} SvcDesc;

typedef struct SvcComp {
    void **insts;
    SvcDesc *desc;
    unsigned int count;
    struct SvcComp *next;
} SvcComp;

typedef struct SvcEntry {
    int a0[3];
    SvcComp *comps;
} SvcEntry;

typedef struct SvcDisp {
    CDChannel *chan;
    int a4[5];
    unsigned int inst;
} SvcDisp;

int ConfigMgr_GetValueIntegerElemDef(void *c, const char *section, const char *key, int index, int min, int max,
                                     int def, int *value);
int sHashList4_Find(SvcDisp *d, const char *name, SvcEntry **out) __asm__("FUN_0001222c");
int sArray_Set(SvcDisp *d, unsigned int index, void *value, SvcComp *comp) __asm__("FUN_000122d4");
int sCDispatcher_CreateSvcComp(SvcDisp *d, void *cfg, const char *name, SvcDesc *desc) __asm__("FUN_00012314");

static const char instCnt[] __attribute__((aligned(4))) = "InstCnt";
static const char countFailed[] __attribute__((aligned(4))) = "sCDispatcher_CreateSvcComp(): ConfigMgr_GetValueIntegerElemDef(instance count) failed.";
static const char compInitFailed[] __attribute__((aligned(4))) = "sCDispatcher_CreateSvcComp(): svcCompInit() failed.";
static const char initFailed[] __attribute__((aligned(4))) = "sCDispatcher_CreateSvcComp(): sCDispatcher_InitSvcComp() failed.";
static const char entryFailed[] __attribute__((aligned(4))) = "sCDispatcher_InitSvcComp(): sCDispatcher_GetSvcEntry() failed.";
static const char noMemory[] __attribute__((aligned(4))) = "sCDispatcher_InitSvcComp(): no memory available.";

static __inline__ int sCDispatcher_InitSvcComp(SvcDisp *d, const char *name, SvcDesc *desc, unsigned int count,
                                               SvcComp **out)
{
    int ret;
    SvcEntry *entry = NULL;
    SvcComp *comp;

    if (d == NULL || name == NULL || desc == NULL || count == 0 || out == NULL) {
        ret = 2;
    } else {
        *out = NULL;
        if (sHashList4_Find(d, name, &entry) != 0) {
            CDChannel_SendError2Router(d->chan, entryFailed);
            ret = 4;
        } else {
            comp = internStarRec_PAL_calloc(1, sizeof(SvcComp));
            if (comp == NULL) {
                CDChannel_SendError2Router(d->chan, noMemory);
                ret = 5;
            } else {
                comp->insts = internStarRec_PAL_calloc(count, sizeof(void *));
                if (comp->insts == NULL) {
                    CDChannel_SendError2Router(d->chan, noMemory);
                    ret = 5;
                } else {
                    comp->desc = desc;
                    comp->count = count;
                    comp->next = entry->comps;
                    entry->comps = comp;
                    *out = comp;
                    ret = 0;
                }
            }
        }
    }
    return ret;
}

int sCDispatcher_CreateSvcComp(SvcDisp *d, void *cfg, const char *name, SvcDesc *desc)
{
    void *inst = NULL;
    unsigned int count = 0;
    unsigned int i = 0;
    SvcComp *comp = NULL;

    if (d == NULL || cfg == NULL || desc == NULL) {
        return 2;
    }
    if (ConfigMgr_GetValueIntegerElemDef(cfg, desc->name, instCnt, 0, 1, 128, 1, (int *)&count) != 0) {
        CDChannel_SendError2Router(d->chan, countFailed);
        return 4;
    }
    for (; i < count; i++) {
        d->inst = i + 1;
        if (desc->init(&inst, d, cfg, desc->arg) != 0) {
            CDChannel_SendError2Router(d->chan, compInitFailed);
            return 4;
        }
        if (i == 0) {
            if (inst != NULL) {
                if (sCDispatcher_InitSvcComp(d, name, desc, count, &comp) != 0) {
                    CDChannel_SendError2Router(d->chan, initFailed);
                    return 4;
                }
                if (sArray_Set(d, i, inst, comp) != 0) {
                    CDChannel_SendError2Router(d->chan, initFailed);
                    return 4;
                }
            }
        } else if (sArray_Set(d, i, inst, comp) != 0) {
            CDChannel_SendError2Router(d->chan, initFailed);
            return 4;
        }
    }
    return 0;
}
