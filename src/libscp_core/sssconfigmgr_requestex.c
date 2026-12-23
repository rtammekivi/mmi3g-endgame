#include "scp.h"

typedef struct RqCfg {
    void *cfg;
    int a4;
    int a8;
    int loaded;
} RqCfg;

typedef struct RqShared {
    StarRec_PAL_Mutex mutex;
} RqShared;

extern RqShared *sharedLock __asm__("d_00059c50") __attribute__((visibility("hidden")));

int sSharedLock_Init(void) __asm__("FUN_00021324");
int sSSSConfigMgr_Find(const char *name, RqCfg **out) __asm__("FUN_00021398");
int ConfigMgr_LoadStringArray(void *c, char **list);
int ConfigMgr_LoadFile(void *c, const char *file, const char *prefix);
int SSSConfigMgr_Free(void **c);

int SSSConfigMgr_RequestEx(const char *name, char **list, void **out)
{
    unsigned int ret = 0;
    RqCfg *cfg = NULL;

    if (name == NULL) {
        ret = 2;
    } else if (*name == 0) {
        ret = 2;
    } else if (list == NULL) {
        ret = 2;
    } else if (*list == NULL) {
        ret = 2;
    } else if (out == NULL) {
        ret = 2;
    } else if (*out != NULL) {
        ret = 2;
    } else if (sharedLock == NULL) {
        ret = sSharedLock_Init();
    }
    if (ret == 0 && out != NULL) {
        ret = 3;
        if (StarRec_PAL_MutexWait(sharedLock->mutex) == 0) {
            ret = sSSSConfigMgr_Find(name, &cfg);
            if (ret == 0) {
                ret = 3;
                if (cfg->loaded != 1 && (ret = ConfigMgr_LoadStringArray(cfg->cfg, list)) == 0 &&
                    (ret = ConfigMgr_LoadFile(cfg->cfg, name, "*")) < 10) {
                    switch (ret) {
                    case 0:
                    case 5:
                    case 9:
                        ret = 0;
                        cfg->loaded = 1;
                        *out = cfg->cfg;
                        break;
                    default:
                        break;
                    }
                }
            }
            if (StarRec_PAL_MutexSignal(sharedLock->mutex) != 0) {
                ret = 3;
            }
            if (ret != 0 && cfg != NULL) {
                *out = cfg->cfg;
                SSSConfigMgr_Free(out);
            }
        }
    }
    return ret;
}

int SSSConfigMgr_Request(const char *name, void **out)
{
    unsigned int ret = 0;
    RqCfg *cfg = NULL;

    if (out == NULL) {
        ret = 2;
    } else if (*out != NULL) {
        ret = 2;
    } else if (sharedLock == NULL) {
        ret = sSharedLock_Init();
    }
    if (ret == 0 && out != NULL) {
        ret = 3;
        if (StarRec_PAL_MutexWait(sharedLock->mutex) == 0) {
            ret = sSSSConfigMgr_Find(name, &cfg);
            if (ret == 0) {
                if (cfg->loaded == 0 && (ret = ConfigMgr_LoadFile(cfg->cfg, name, "*")) < 10) {
                    switch (ret) {
                    case 0:
                    case 5:
                    case 9:
                        ret = 0;
                        cfg->loaded = 1;
                        break;
                    default:
                        break;
                    }
                }
                if (ret == 0) {
                    *out = cfg->cfg;
                }
            }
            if (StarRec_PAL_MutexSignal(sharedLock->mutex) != 0) {
                ret = 3;
            }
            if (ret != 0 && cfg != NULL) {
                *out = cfg->cfg;
                SSSConfigMgr_Free(out);
            }
        }
    }
    return ret;
}
