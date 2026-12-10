#include "scp.h"

typedef struct ConfigMgr {
    StarRec_PAL_Mutex mutex;
} ConfigMgr;

int sConfigMgr_DeleteKey(ConfigMgr *c, const char *section, const char *key, int flags) __asm__("FUN_0000ea80");

int ConfigMgr_DeleteKey(ConfigMgr *c, const char *section, const char *key)
{
    int ret = 1;

    if (c != NULL) {
        ret = 3;
        if (StarRec_PAL_MutexWait(c->mutex) == 0) {
            ret = sConfigMgr_DeleteKey(c, section, key, 2);
            if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
                ret = 3;
            }
        }
    }
    return ret;
}
