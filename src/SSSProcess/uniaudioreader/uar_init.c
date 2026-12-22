/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "uar.h"

struct uarKeys {
    char *name[11];
};

struct TcpComParams {
    char *ip;
    int port;
};

int uniAudioReaderInit(struct uar **handle, void *cdispatcher, void *configMgr, struct uarCompParams *compParams)
    __asm__("FUN_0809c4bc");
int uniAudioReaderDeInit(struct uar **handle) __asm__("FUN_0809be3c");
void *uarProcessingSystemCallThread(void *param) __asm__("FUN_0809bb40");
int uarSysCallRegisterSystemCalls(struct uar *uar) __asm__("FUN_0809d3d4");
int AmxSvcComp_AddInputChannel(void *amxSvcComp, int id, struct uarAmxChannel **chan) __asm__("FUN_0806f9a0");
int CDispatcher_GetSvcCompHandle(void *cdispatcher, int id, void **handle);
void *MemMgr_Init(int size, int blockSize);
int MsgQueue_Init(void **queue, int size);
int StarRec_LL_init(void **list);
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio);
int StarRec_PAL_ThreadCreate(void *thread, void *(*fn)(void *), void *arg);
int TcpCom_Init(struct uarComConfig *config, void *params);
int TcpCom_DeInit(struct uarComConfig *config);
int ConfigMgr_GetValueIntegerElemDef(void *configMgr, int instId, const char *key, int elem, int min, int max, int def,
                                     int *value);
int ConfigMgr_GetValueStringDef(void *configMgr, int instId, const char *key, const char *def, char **value, int *size);
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
unsigned int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcpy(char *d, const char *s);
char *StarRec_PAL_strcat(char *d, const char *s);
int StarRec_PAL_strcmp(const char *a, const char *b);

extern const struct uarKeys d_0815c594;

extern char s_0815b248[], s_0815c098[], s_0815c3b8[], s_0815c3f0[], s_0815c424[], s_0815c458[], s_0815c48c[],
    s_0815c4c4[], s_0815c4f8[], s_0815c500[], s_0815c50c[], s_0815c518[], s_0815c524[], s_0815c538[], s_0815c54c[],
    s_0815c55c[], s_0815c56c[], s_0815c57c[], s_0815c5c0[], s_0815c5fc[], s_0815c644[], s_0815c690[], s_0815c6a0[],
    s_0815c6fc[], s_0815c740[], s_0815c748[], s_0815c7a0[], s_0815c7ac[], s_0815c7f4[], s_0815c7fc[], s_0815c848[],
    s_0815c850[], s_0815c890[], s_0815c89c[], s_0815c8d4[], s_0815c90c[], s_0815c988[], s_0815c98c[], s_0815c9e4[],
    s_0815ca0c[], s_0815ca58[], s_0815ca94[], s_0815cadc[], s_0815cb28[], s_0815cb74[], s_0815cbcc[], s_0815cc10[],
    s_0815cc68[], s_0815ccbc[], s_0815ccf8[], s_0815cd38[], s_0815cd58[], s_0815cd70[], s_0815cdb4[], s_0815cdfc[];

static inline int uarSvcCheckDefValues(struct uar *uar)
{
    int ret = 0;
    char *key = 0;
    unsigned int max = 0;
    unsigned int i;
    char *mode = 0;
    char *serverIP = 0;
    char *sampleAlignment = 0;
    char *rootDirectory = 0;
    int size = 0;
    int serverPort = 0;
    int msgQueueSize = 0;
    int blockSize = 0;
    int memoryBufferSize = 0;
    int preBufferSize = 0;
    int windowingSize = 0;
    int bundleSize = 0;
    struct TcpComParams *params;
    struct uarKeys keys = d_0815c594;

    if (uar->configMgr == 0) {
        ret = 1;
        uarError(uar->cdispatcher, 1, s_0815c5c0, s_0815b248, 1316);
    } else if (uar->compParams->prefix == 0) {
        ret = 1;
        uarError(uar->cdispatcher, 1, s_0815c5fc, s_0815b248, 1322);
    } else {
        for (i = 0; keys.name[i] != 0; i++)
            if (StarRec_PAL_strlen(keys.name[i]) > max)
                max = StarRec_PAL_strlen(keys.name[i]);
        key = internStarRec_PAL_calloc(StarRec_PAL_strlen(uar->compParams->prefix) + max + 1, 1);
        if (key == 0) {
            ret = 1;
            uarError(uar->cdispatcher, 1, s_0815c644, s_0815b248, 1349);
        } else {
            *key = 0;
            StarRec_PAL_strcpy(key, uar->compParams->prefix);
            StarRec_PAL_strcat(key, s_0815c690);
            if (ConfigMgr_GetValueIntegerElemDef(uar->configMgr, uar->compParams->instId, key, 0, 1, 128, 32,
                                                 &msgQueueSize) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815c6a0, s_0815b248, 1377);
            } else
                uar->msgQueueSize = msgQueueSize;
            *key = 0;
            StarRec_PAL_strcpy(key, uar->compParams->prefix);
            StarRec_PAL_strcat(key, s_0815c500);
            if (ConfigMgr_GetValueIntegerElemDef(uar->configMgr, uar->compParams->instId, key, 0, 64, 32768, 512,
                                                 &blockSize) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815c6fc, s_0815b248, 1405);
            } else
                uar->blockSize = *(unsigned short *)&blockSize;
            *key = 0;
            StarRec_PAL_strcpy(key, uar->compParams->prefix);
            StarRec_PAL_strcat(key, s_0815c524);
            if (ConfigMgr_GetValueIntegerElemDef(uar->configMgr, uar->compParams->instId, key, 0, 1024, 512000, 20480,
                                                 &memoryBufferSize) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815c6fc, s_0815b248, 1433);
            } else
                uar->memoryBufferSize = memoryBufferSize;
            *key = 0;
            StarRec_PAL_strcpy(key, uar->compParams->prefix);
            StarRec_PAL_strcat(key, s_0815c56c);
            if (ConfigMgr_GetValueIntegerElemDef(uar->configMgr, uar->compParams->instId, key, 0, 0, 10000, 10,
                                                 &preBufferSize) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815c6fc, s_0815b248, 1461);
            } else
                uar->preBufferSize = preBufferSize;
            *key = 0;
            StarRec_PAL_strcpy(key, uar->compParams->prefix);
            StarRec_PAL_strcat(key, s_0815c55c);
            if (ConfigMgr_GetValueIntegerElemDef(uar->configMgr, uar->compParams->instId, key, 0, 1, 100, 10,
                                                 &windowingSize) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815c6fc, s_0815b248, 1489);
            } else
                uar->windowingSize = windowingSize;
            *key = 0;
            StarRec_PAL_strcpy(key, uar->compParams->prefix);
            StarRec_PAL_strcat(key, s_0815c538);
            if (ConfigMgr_GetValueStringDef(uar->configMgr, uar->compParams->instId, key, s_0815c740, &sampleAlignment,
                                            &size) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815c748, s_0815b248, 1515);
            } else if (StarRec_PAL_strcmp(s_0815c740, sampleAlignment) == 0)
                uar->sampleAlignment = 0;
            else if (StarRec_PAL_strcmp(s_0815c7a0, sampleAlignment) == 0)
                uar->sampleAlignment = 1;
            else {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815c7ac, s_0815b248, 1531);
            }
            *key = 0;
            StarRec_PAL_strcpy(key, uar->compParams->prefix);
            StarRec_PAL_strcat(key, s_0815c4f8);
            if (ConfigMgr_GetValueStringDef(uar->configMgr, uar->compParams->instId, key, s_0815c7f4, &mode,
                                            &size) != 0) {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815c7fc, s_0815b248, 1554);
            } else if (StarRec_PAL_strcmp(s_0815c7f4, mode) == 0)
                uar->mode = 0;
            else if (StarRec_PAL_strcmp(s_0815c848, mode) == 0)
                uar->mode = 1;
            else {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815c850, s_0815b248, 1570);
            }
            if (uar->mode == 1) {
                *key = 0;
                StarRec_PAL_strcpy(key, uar->compParams->prefix);
                StarRec_PAL_strcat(key, s_0815c50c);
                if (ConfigMgr_GetValueStringDef(uar->configMgr, uar->compParams->instId, key, s_0815c890, &serverIP,
                                                &size) != 0) {
                    ret = 1;
                    uarError(uar->cdispatcher, 1, s_0815c7fc, s_0815b248, 1599);
                } else {
                    *key = 0;
                    StarRec_PAL_strcpy(key, uar->compParams->prefix);
                    StarRec_PAL_strcat(key, s_0815c518);
                    if (ConfigMgr_GetValueIntegerElemDef(uar->configMgr, uar->compParams->instId, key, 0, 0, 65535,
                                                         8888, &serverPort) != 0) {
                        ret = 1;
                        uarError(uar->cdispatcher, 1, s_0815c6fc, s_0815b248, 1624);
                    } else {
                        uar->comConfig = internStarRec_PAL_malloc(sizeof(struct uarComConfig));
                        if (uar->comConfig == 0) {
                            ret = 1;
                            uarError(uar->cdispatcher, 1, s_0815c89c, s_0815b248, 1638);
                        } else {
                            uar->comConfig->com = 0;
                            uar->comConfig->init = TcpCom_Init;
                            uar->comConfig->deInit = TcpCom_DeInit;
                            uar->comConfig->params = 0;
                            params = internStarRec_PAL_malloc(sizeof(struct TcpComParams));
                            if (uar->comConfig == 0) {
                                ret = 1;
                                uarError(uar->cdispatcher, 1, s_0815c8d4, s_0815b248, 1659);
                            } else {
                                params->port = serverPort;
                                params->ip = serverIP;
                                uar->comConfig->params = params;
                            }
                        }
                    }
                }
                if (ret == 0) {
                    *key = 0;
                    StarRec_PAL_strcpy(key, uar->compParams->prefix);
                    StarRec_PAL_strcat(key, s_0815c57c);
                    if (ConfigMgr_GetValueIntegerElemDef(uar->configMgr, uar->compParams->instId, key, 0, 1, 1024, 64,
                                                         &bundleSize) != 0) {
                        ret = 1;
                        uarError(uar->cdispatcher, 1, s_0815c6fc, s_0815b248, 1693);
                    } else {
                        uar->bundleSize = *(unsigned short *)&bundleSize;
                        if (uar->bundleSize * (uar->blockSize + 3) > 0xffffU) {
                            ret = 1;
                            uarError(uar->cdispatcher, 1, s_0815c90c, s_0815b248, 1708);
                        }
                    }
                }
            } else if (uar->mode == 0) {
                *key = 0;
                StarRec_PAL_strcpy(key, uar->compParams->prefix);
                StarRec_PAL_strcat(key, s_0815c54c);
                if (ConfigMgr_GetValueStringDef(uar->configMgr, uar->compParams->instId, key, s_0815c988,
                                                &rootDirectory, &size) != 0) {
                    ret = 1;
                    uarError(uar->cdispatcher, 1, s_0815c98c, s_0815b248, 1736);
                } else
                    uar->path = rootDirectory;
            } else {
                ret = 1;
                uarError(uar->cdispatcher, 1, s_0815c9e4, s_0815b248, 1747);
            }
        }
    }
    if (key != 0)
        internStarRec_PAL_free(key);
    return ret;
}

int uniAudioReaderInit(struct uar **handle, void *cdispatcher, void *configMgr, struct uarCompParams *compParams)
{
    int ret = 0;
    struct uar *uar;

    if (cdispatcher == 0) {
        ret = 1;
        uarError(0, 1, s_0815c3b8, s_0815b248, 121);
    } else if (handle == 0) {
        ret = 1;
        uarError(cdispatcher, 1, s_0815c3f0, s_0815b248, 127);
    } else if (*handle != 0) {
        ret = 1;
        uarError(cdispatcher, 1, s_0815c424, s_0815b248, 133);
    } else if (configMgr == 0) {
        ret = 1;
        uarError(cdispatcher, 1, s_0815c458, s_0815b248, 139);
    } else if (compParams == 0) {
        ret = 1;
        uarError(cdispatcher, 1, s_0815c48c, s_0815b248, 145);
    } else {
        uar = internStarRec_PAL_malloc(sizeof(struct uar));
        if (uar == 0) {
            ret = 1;
            uarError(cdispatcher, 1, s_0815c4c4, s_0815b248, 157);
        } else {
            uar->compParams = compParams;
            uar->cdispatcher = cdispatcher;
            uar->configMgr = configMgr;
            uar->sampleAlignment = 0;
            uar->amxSvcComp = 0;
            uar->amx = 0;
            uar->memoryMgr = 0;
            uar->mode = 0;
            uar->comConfig = 0;
            uar->windowingSize = 0;
            uar->preBufferSize = 0;
            uar->path = 0;
            uar->msgQueueSize = 0;
            uar->blockSize = 0;
            uar->bundleSize = 0;
            uar->memoryBufferSize = 0;
            uar->threadSysCall = 0;
            uar->threadAmx = 0;
            uar->mutexFlags = 0;
            uar->mutexCommConnect = 0;
            uar->mutexLLAccess = 0;
            uar->semaAmxRingBuffer = 0;
            uar->syncWindowing = 0;
            uar->syncStartPlaying = 0;
            uar->syncLastBlockPlayed = 0;
            uar->msgQueueSysCall = 0;
            uar->msgQueueAmx = 0;
            uar->lstWaitSysCalls = 0;
            uar->status = 1;
            uar->stopRequest = 0;
            uar->firstBlockSent = 0;
            uar->connected = 0;
            uar->syscallPlay = 0;
            uar->syscallStop = 0;
            uar->syscallGetStatus = 0;
            uar->syscallWait = 0;
            if (uarSvcCheckDefValues(uar) != 0)
                ret = 1;
            else if (CDispatcher_GetSvcCompHandle(uar->cdispatcher, uar->compParams->amxSvcCompId,
                                                  &uar->amxSvcComp) != 0) {
                ret = 1;
                uarError(cdispatcher, 1, s_0815ca0c, s_0815b248, 237);
            }
            uar->memoryMgr = MemMgr_Init(uar->memoryBufferSize, 1024);
            if (uar->memoryMgr == 0) {
                ret = 1;
                uarError(cdispatcher, 1, s_0815ca58, s_0815b248, 252);
            } else if (AmxSvcComp_AddInputChannel(uar->amxSvcComp, *uar->compParams->amxChannelId, &uar->amx) != 0) {
                ret = 1;
                uarError(cdispatcher, 1, s_0815ca94, s_0815b248, 264);
            } else if (uarSyncInit(&uar->syncWindowing, uar->windowingSize) == 0) {
                ret = 1;
                uarError(cdispatcher, 1, s_0815cadc, s_0815b248, 273);
            } else if (uarSyncInit(&uar->syncStartPlaying, 0) == 0) {
                ret = 1;
                uarError(cdispatcher, 1, s_0815cb28, s_0815b248, 282);
            } else if (uarSyncInit(&uar->syncLastBlockPlayed, 0) == 0) {
                ret = 1;
                uarError(cdispatcher, 1, s_0815c098, s_0815b248, 291);
            } else if (StarRec_PAL_SemaInit(&uar->semaAmxRingBuffer, 0) != 0) {
                ret = 1;
                uarError(cdispatcher, 1, s_0815cb74, s_0815b248, 300);
            } else if (StarRec_PAL_MutexInit(&uar->mutexFlags) != 0) {
                ret = 1;
                uarError(cdispatcher, 1, s_0815cbcc, s_0815b248, 309);
            } else if (StarRec_PAL_MutexInit(&uar->mutexCommConnect) != 0) {
                ret = 1;
                uarError(cdispatcher, 1, s_0815cc10, s_0815b248, 318);
            } else if (StarRec_PAL_MutexInit(&uar->mutexLLAccess) != 0) {
                ret = 1;
                uarError(cdispatcher, 1, s_0815cc10, s_0815b248, 327);
            } else if (StarRec_PAL_MutexInit(&uar->mutexMemAccess) != 0) {
                ret = 1;
                uarError(cdispatcher, 1, s_0815cc68, s_0815b248, 337);
            } else if (MsgQueue_Init(&uar->msgQueueSysCall, uar->msgQueueSize) != 0) {
                ret = 1;
                uarError(cdispatcher, 1, s_0815ccbc, s_0815b248, 348);
            } else if (MsgQueue_Init(&uar->msgQueueAmx, uar->preBufferSize) != 0) {
                ret = 1;
                uarError(cdispatcher, 1, s_0815ccbc, s_0815b248, 360);
            } else if (StarRec_LL_init(&uar->lstWaitSysCalls) != 0) {
                ret = 1;
                uarError(cdispatcher, 1, s_0815ccf8, s_0815b248, 367);
            } else if (StarRec_PAL_ThreadInit(&uar->threadSysCall, s_0815cd38, 3) != 0) {
                ret = 1;
                uarError(cdispatcher, 1, s_0815cd70, s_0815b248, 379);
            } else if (StarRec_PAL_ThreadInit(&uar->threadAmx, s_0815cd58, 3) != 0) {
                ret = 1;
                uarError(cdispatcher, 1, s_0815cd70, s_0815b248, 391);
            } else if (StarRec_PAL_ThreadCreate(uar->threadSysCall, uarProcessingSystemCallThread, uar) != 0) {
                ret = 1;
                uarError(cdispatcher, 1, s_0815cdb4, s_0815b248, 403);
            } else if (StarRec_PAL_ThreadCreate(uar->threadAmx, uarAmxProcessingThread, uar) != 0) {
                ret = 1;
                uarError(cdispatcher, 1, s_0815cdb4, s_0815b248, 415);
            } else if (uarSysCallRegisterSystemCalls(uar) != 0) {
                ret = 1;
            } else if (uar->mode == 1) {
                if (uar->comConfig->init(uar->comConfig, uar->comConfig->params) != 0) {
                    ret = 1;
                    uarError(cdispatcher, 1, s_0815cdfc, s_0815b248, 436);
                }
            }
        }
        *handle = uar;
    }
    if (ret != 0)
        uniAudioReaderDeInit((struct uar **)&handle);
    return ret;
}
