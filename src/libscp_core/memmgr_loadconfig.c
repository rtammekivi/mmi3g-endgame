#include "scp.h"

typedef struct MmConfig {
    const char *section;
    int queueSize;
    int initSize;
    int incSize;
} MmConfig;

int ConfigMgr_GetValueIntegerElemDef(void *c, const char *section, const char *key, int index, int min, int max,
                                     int def, int *value);
int sMemCfg_Load(void *c, MmConfig *o) __asm__("FUN_0000c888");

int sMemCfg_Load(void *c, MmConfig *o)
{
    int ret = 0;

    if (c == NULL) {
        ret = 2;
    } else if (o == NULL) {
        ret = 2;
    } else if (o->section == NULL) {
        ret = 2;
    } else if (*o->section == 0) {
        ret = 2;
    } else if (ConfigMgr_GetValueIntegerElemDef(c, o->section, "MsgQueueSize", 0, 10, 1000, o->queueSize,
                                                &o->queueSize) != 0) {
        ret = 12;
    } else if (ConfigMgr_GetValueIntegerElemDef(c, o->section, "MemMgrInitSize", 0, 256, 10240, o->initSize,
                                                &o->initSize) != 0) {
        ret = 12;
    } else if (ConfigMgr_GetValueIntegerElemDef(c, o->section, "MemMgrIncSize", 0, 0, 10240, o->incSize,
                                                &o->incSize) != 0) {
        ret = 12;
    }
    return ret;
}
