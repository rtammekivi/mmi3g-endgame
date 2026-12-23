#include "scp.h"

typedef struct SSSMonInit {
    MsgQueue *queue;
    void *mutex;
    void *sendMutex;
    void *msgPool;
    void *dataPool;
    void *config;
    int bufSize;
    int bufMemory;
    int timestamp;
    int logMode;
    int mode;
    int a44;
    int a48;
    int a52;
    int a56;
    void *sysConfig;
    int a64;
} SSSMonInit;

extern SSSMonInit *sssMonitor __asm__("d_00059c4c") __attribute__((visibility("hidden")));

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
int SSSConfigMgr_Request(const char *name, void **c);
int ConfigMgr_Init(void **c);
int ConfigMgr_LoadFile(void *c, const char *file, const char *section);
int ConfigMgr_GetValueIntegerElem(void *c, const char *section, const char *key, int index, int *value);
int ConfigMgr_GetValueIntegerElemDef(void *c, const char *section, const char *key, int index, int min, int max,
                                     int def, int *value);
int StarRec_PAL_MutexInit(void **m);
int StarRec_PAL_remove(const char *file);
int SSSMonitor_DeInit(SSSMonInit **m);
int SSSMonitor_Init(SSSMonInit **out, const char *name);

static inline int loadConfig(SSSMonInit *s)
{
    int ret;
    void *config = s->config;
    void *sys = s->sysConfig;
    int rc;

    ret = 0;
    if (s == NULL) {
        ret = 1;
    } else if (sys == NULL || config == NULL) {
        ret = 2;
    } else {
        if (ConfigMgr_GetValueIntegerElemDef(sys, "MonitorService", "MessageBufferSize", 0, 3, 1000, 100,
                                             &s->bufSize) != 0) {
            ret = 3;
        } else if (ConfigMgr_GetValueIntegerElemDef(sys, "MonitorService", "MessageBufferMemory", 0, 1024, 512000, 20480,
                                                    &s->bufMemory) != 0) {
            ret = 3;
        } else if (ConfigMgr_GetValueIntegerElemDef(sys, "MonitorService", "TimestampEnable", 0, 0, 1, 0,
                                                    &s->timestamp) != 0) {
            ret = 3;
        } else if (ConfigMgr_GetValueIntegerElemDef(sys, "MonitorService", "LogMode", 0, 0, 3, 0, &s->logMode) != 0) {
            ret = 3;
        } else {
            rc = ConfigMgr_LoadFile(config, "monitor.cfg", "MonitorService");
            switch (rc) {
            case 0:
                rc = ConfigMgr_GetValueIntegerElem(config, "MonitorService", "MessageBufferSize", 0, &s->bufSize);
                if ((rc != 0) & (rc != 9)) {
                    ret = 3;
                } else {
                    rc = ConfigMgr_GetValueIntegerElem(config, "MonitorService", "MessageBufferMemory", 0,
                                                       &s->bufMemory);
                }
                if ((ret == 0) & (rc != 0) && rc != 9) {
                    ret = 3;
                } else {
                    rc = ConfigMgr_GetValueIntegerElem(config, "MonitorService", "TimestampEnable", 0, &s->timestamp);
                }
                if ((ret == 0) & (rc != 0) && rc != 9) {
                    ret = 3;
                } else {
                    ConfigMgr_GetValueIntegerElem(config, "MonitorService", "LogMode", 0, &s->logMode);
                }
                break;
            case 3:
            case 6:
                if (StarRec_PAL_remove("monitor.cfg") != 0) {
                    ret = 3;
                }
                break;
            case 5:
                break;
            default:
                ret = 3;
                break;
            }
            sssMonitor->mode = sssMonitor->logMode;
        }
    }
    return ret;
}

int SSSMonitor_Init(SSSMonInit **out, const char *name)
{
    int ret = 0;

    if (name == NULL) {
        ret = 2;
    } else if (out == NULL) {
        ret = 2;
    } else if (sssMonitor != NULL) {
        ret = 1;
    } else {
        sssMonitor = internStarRec_PAL_calloc(1, sizeof(SSSMonInit));
        if (sssMonitor == NULL) {
            ret = 3;
        } else {
            sssMonitor->logMode = 0;
            sssMonitor->mode = 0;
            sssMonitor->bufMemory = 0;
            sssMonitor->bufSize = 0;
            sssMonitor->timestamp = 0;
            sssMonitor->dataPool = NULL;
            sssMonitor->msgPool = NULL;
            sssMonitor->queue = NULL;
            sssMonitor->mutex = NULL;
            sssMonitor->sendMutex = NULL;
            sssMonitor->config = NULL;
            sssMonitor->a44 = 0;
            sssMonitor->a48 = 0;
            sssMonitor->sysConfig = NULL;
            sssMonitor->a64 = 0;
            if (SSSConfigMgr_Request(name, &sssMonitor->sysConfig) != 0) {
                ret = 3;
            } else if (ConfigMgr_Init(&sssMonitor->config) != 0) {
                ret = 3;
            } else if (StarRec_PAL_MutexInit(&sssMonitor->mutex) != 0) {
                ret = 3;
            } else if (StarRec_PAL_MutexInit(&sssMonitor->sendMutex) != 0) {
                ret = 3;
            } else if (loadConfig(sssMonitor) != 0) {
                ret = 3;
            } else if ((sssMonitor->msgPool = MemMgr_Init(sssMonitor->bufMemory, 0)) == NULL) {
                ret = 3;
            } else if ((sssMonitor->dataPool = MemMgr_Init(1220, 0)) == NULL) {
                ret = 3;
            } else if (MsgQueue_Init(&sssMonitor->queue, sssMonitor->bufSize + 10) != 0) {
                ret = 3;
            }
            if (ret != 0) {
                SSSMonitor_DeInit(&sssMonitor);
            }
        }
        *out = sssMonitor;
    }
    return ret;
}
