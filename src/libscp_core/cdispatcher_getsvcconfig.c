#include "scp.h"

typedef struct SvcCfg {
    int a0;
    int type;
    int a8[3];
    struct SvcCfg *sub;
    struct SvcCfg *list;
} SvcCfg;

typedef struct SvcEntry {
    int a0;
    int a4;
    SvcCfg *cfg;
} SvcEntry;

typedef struct SvcDispatcher {
    void *chan;
} SvcDispatcher;

extern const char kConfig[] __asm__("d_0004200c") __attribute__((visibility("hidden")));

int CDChannel_SendError2Router(void *chan, const char *text);
int GCFStruct_GetNextFV4Name(SvcCfg *list, const char *name, SvcCfg **fv);
int sHashList4_Find(SvcDispatcher *d, const char *name, SvcEntry **out) __asm__("FUN_0001222c");
int CDispatcher_GetSvcConfig(SvcDispatcher *d, const char *name, const char *key, SvcCfg **out);

int CDispatcher_GetSvcConfig(SvcDispatcher *d, const char *name, const char *key, SvcCfg **out)
{
    SvcEntry *entry = NULL;
    SvcCfg *fv = NULL;
    SvcCfg *list = NULL;
    SvcCfg *cfg;

    if (d == NULL || name == NULL || key == NULL || out == NULL) {
        return 2;
    }
    *out = NULL;
    if (sHashList4_Find(d, name, &entry) != 0) {
        CDChannel_SendError2Router(d->chan, "CDispatcher_GetSvcConfig(): sCDispatcher_GetSvcEntry() failed.");
        return 4;
    }
    cfg = entry->cfg;
    if (cfg != NULL) {
        list = cfg->list;
        if (cfg->type == 1) {
            if (GCFStruct_GetNextFV4Name(list, kConfig, &fv) != 0) {
                CDChannel_SendError2Router(d->chan, "CDispatcher_GetSvcConfig(): GCFStruct_GetNextFV4Name() failed.");
                return 4;
            }
            list = fv->sub;
            fv = NULL;
        }
        if (GCFStruct_GetNextFV4Name(list, key, &fv) != 0) {
            CDChannel_SendError2Router(d->chan, "CDispatcher_GetSvcConfig(): GCFStruct_GetNextFV4Name() failed.");
            return 4;
        }
    } else {
        CDChannel_SendError2Router(d->chan, "CDispatcher_GetSvcConfig(): service configuration not available.");
        return 4;
    }
    *out = fv;
    return 0;
}
