/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceDataInfo {
    const char *service;
    const char *component;
};

struct DeviceData {
    void *owner;
    struct DeviceDataInfo *info;
    void *sysCallMgr;
    void *gcfMsgMgr;
    void *gcfMsgMgr2;
    void *eventMgr;
    void *shm2;
    void *shm3;
    void *shm1;
    void *shm4;
    void *oaMgr;
    void *oaMgrSimuCS;
    char pad030[0x080 - 0x030];
    int f80;
    int f84;
    void *strArray;
    char pad08c[0x0e8 - 0x08c];
    unsigned int svcCount;
    void *msgQueue;
    char pad0f0[0x598 - 0x0f0];
    void *strArray2;
    char pad59c[0x5a0 - 0x59c];
    int gcfQueueSize;
    unsigned int inQueueSize;
    unsigned int fcContinue;
    unsigned int fcStop;
    char name[64];
    char dataAccess[64];
    char *database;
    char *databaseSimuCS;
    int dlTimeout;
    int blockSizeAT;
    int ddLimit;
    int contactsLimit;
    char region[0x688 - 0x648];
    int *svcOrder;
    int cfgAt[6];
    int cfgIrmc[2];
    int cfgFbus[2];
    int cfgSyncml[2];
    int cfgAccAt[2];
    int cfgPbftp[2];
    char simuAddr[0x6e0 - 0x6cc];
    int dlIncStep;
    int simuCsLimit;
    int supportSimuCs;
    int serviceFallback;
    char simDevice[64];
    int syncmlTimeout;
    char pad734[0x738 - 0x734];
    int irmcTimeout;
    int pbftpTimeout;
    int pbapTimeout;
    char pad744[0x748 - 0x744];
};

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int ConfigMgr_GetArrayCount(void *cfg, const char *sec, const char *key, unsigned int *count) __asm__("FUN_080468ec");
int ConfigMgr_GetValueStringElem(void *cfg, const char *section, const char *key, unsigned int i, const char **s,
                                 unsigned int *len) __asm__("FUN_08048070");
int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def, const char **value,
                                unsigned int *len) __asm__("FUN_08048000");
int Config_GetInt(void *cfg, const char *sect, const char *key, int a, int min, int max, int def, int *out)
    __asm__("FUN_080484d0");
enum Protocol { PROTOCOL_NONE };

int Protocol_fromStr(const char *s, enum Protocol *out) __asm__("FUN_08089cf8");
int DataAccess_GetBuf(const char *name, void **val) __asm__("FUN_0806b070");
int GCFMsgMgr_Init(void **m, int n, const char *name, int prio) __asm__("FUN_08047350");
int SharedMemAccess_Create(void **pp, unsigned int size, const void *init) __asm__("FUN_0805c7cc");
int SysCallMgr_Init(void **mgr, void *owner, int n, int timeout, int flags) __asm__("FUN_08048d3c");
int EventMgr_Init(void **m, void *owner) __asm__("FUN_0804759c");
int MsgQueue_Init(void **queue, int size) __asm__("FUN_08047af8");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int DeviceData_RegisterCallbacks(struct DeviceData *m) __asm__("FUN_0808a1e8");
void DeviceData_EvtObjectAccessOpenedCB(void *pUserData) __asm__("FUN_0807f910");
void DeviceData_EvtObjectAccessSimuCSOpenedCB(void *pUserData) __asm__("FUN_0807f9b8");
int ObjectAccessCore_AddCallback(void *mgr, void (*fn)(void *), void *arg) __asm__("FUN_0807a2c0");
int DeviceData_DeInit(struct DeviceData **pp) __asm__("FUN_0807a48c");

extern const char msg_malloc[] __asm__("s_08286e24");
extern const char str_europe[] __asm__("s_08286e54");
extern const char msg_service[] __asm__("s_08286e5c");
extern const char msg_component[] __asm__("s_08286e88");
extern const char str_zero[] __asm__("d_08286eb3+1");
extern const char msg_noConfig[] __asm__("s_08286ef4");
extern const char key_name[] __asm__("s_08286f34");
extern const char msg_getName[] __asm__("s_08286f3c");
extern const char msg_nameLong[] __asm__("s_08286f94");
extern const char key_database[] __asm__("s_08286fe4");
extern const char str_defOadb[] __asm__("s_08286ff0");
extern const char msg_getDatabase[] __asm__("s_08286ffc");
extern const char msg_calloc[] __asm__("s_08287058");
extern const char key_databaseSimuCS[] __asm__("s_082870a4");
extern const char msg_getDatabaseSimuCS[] __asm__("s_082870b4");
extern const char msg_calloc2[] __asm__("s_08287118");
extern const char key_dataAccess[] __asm__("s_08287164");
extern const char str_empty[] __asm__("d_0828716f+1");
extern const char msg_getDataAccess[] __asm__("s_08287174");
extern const char msg_dataAccessLong[] __asm__("s_082871d4");
extern const char key_dlIncStep[] __asm__("s_08287220");
extern const char msg_dlTimeout[] __asm__("s_08287234");
extern const char key_svcOrder[] __asm__("s_082872a4");
extern const char msg_getSvcOrder[] __asm__("s_082872bc");
extern const char msg_svcOrderEmpty[] __asm__("s_08287328");
extern const char msg_svcType[] __asm__("s_08287388");
extern const char key_dlTimeout[] __asm__("s_082873e0");
extern const char key_blockSize[] __asm__("s_082873f8");
extern const char msg_blockSize[] __asm__("s_0828740c");
extern const char key_gcfQueue[] __asm__("s_08287478");
extern const char msg_gcfQueue[] __asm__("s_0828748c");
extern const char key_inQueue[] __asm__("s_082874f8");
extern const char msg_inQueue[] __asm__("s_08287514");
extern const char key_fcContinue[] __asm__("s_08287584");
extern const char msg_fcContinue[] __asm__("s_082875a4");
extern const char key_fcStop[] __asm__("s_08287618");
extern const char msg_fcStop[] __asm__("s_08287634");
extern const char key_ddLimit[] __asm__("s_082876a4");
extern const char msg_ddLimit[] __asm__("s_082876b4");
extern const char key_simuAddr[] __asm__("s_0828771c");
extern const char msg_simuAddr[] __asm__("s_0828772c");
extern const char key_cfgAt[] __asm__("s_08287790");
extern const char msg_cfgAtCount[] __asm__("s_08287798");
extern const char msg_cfgAt[] __asm__("s_082877f8");
extern const char key_cfgIrmc[] __asm__("s_08287844");
extern const char msg_cfgIrmcCount[] __asm__("s_0828784c");
extern const char msg_cfgIrmc[] __asm__("s_082878b0");
extern const char key_cfgPbftp[] __asm__("s_08287900");
extern const char msg_cfgPbftpCount[] __asm__("s_0828790c");
extern const char msg_cfgPbftp[] __asm__("s_08287970");
extern const char key_cfgFbus[] __asm__("s_082879c0");
extern const char msg_cfgFbusCount[] __asm__("s_082879c8");
extern const char msg_cfgFbus[] __asm__("s_08287a2c");
extern const char key_cfgSyncml[] __asm__("s_08287a7c");
extern const char msg_cfgSyncmlCount[] __asm__("s_08287a88");
extern const char msg_cfgSyncml[] __asm__("s_08287aec");
extern const char key_cfgAccAt[] __asm__("s_08287b3c");
extern const char msg_cfgAccAtCount[] __asm__("s_08287b48");
extern const char msg_cfgAccAt[] __asm__("s_08287bac");
extern const char key_supportSimuCs[] __asm__("s_08287bfc");
extern const char msg_supportSimuCs[] __asm__("s_08287c14");
extern const char key_simuCsLimit[] __asm__("s_08287c84");
extern const char msg_simuCsLimit[] __asm__("s_08287c98");
extern const char key_simDevice[] __asm__("s_08287d04");
extern const char msg_simDevice[] __asm__("s_08287d18");
extern const char msg_simDeviceLong[] __asm__("s_08287d80");
extern const char key_syncmlTimeout[] __asm__("s_08287dd0");
extern const char msg_syncmlTimeout[] __asm__("s_08287de4");
extern const char key_contactsLimit[] __asm__("s_08287e50");
extern const char msg_contactsLimit[] __asm__("s_08287e68");
extern const char key_irmcTimeout[] __asm__("s_08287ed8");
extern const char msg_irmcTimeout[] __asm__("s_08287eec");
extern const char key_pbftpTimeout[] __asm__("s_08287f58");
extern const char msg_pbftpTimeout[] __asm__("s_08287f70");
extern const char key_pbapTimeout[] __asm__("s_08287fdc");
extern const char msg_pbapTimeout[] __asm__("s_08287ff0");
extern const char key_serviceFallback[] __asm__("s_0828805c");
extern const char msg_serviceFallback[] __asm__("s_0828806c");
extern const char msg_getConfig[] __asm__("s_082880d4");
extern const char msg_oaCore[] __asm__("s_0828811c");
extern const char msg_oaCoreSimuCS[] __asm__("s_08288174");
extern const char str_msgMgrThread1[] __asm__("s_082881d4");
extern const char msg_gcfMsgMgr1[] __asm__("s_082881f4");
extern const char str_msgMgrThread2[] __asm__("s_08288230");
extern const char msg_gcfMsgMgr2[] __asm__("s_08288250");
extern const char msg_shm1[] __asm__("s_0828828c");
extern const char msg_shm2[] __asm__("s_082882d0");
extern const char msg_shm3[] __asm__("s_08288314");
extern const char msg_shm4[] __asm__("s_08288358");
extern const char msg_sysCallMgr[] __asm__("s_0828839c");
extern const char msg_eventMgr[] __asm__("s_082883d8");
extern const char msg_msgQueue[] __asm__("s_08288414");
extern const char msg_strArray[] __asm__("s_08288450");
extern const char msg_strArray2[] __asm__("s_08288490");
extern const char msg_regCb[] __asm__("s_082884d0");
extern const char msg_oaCb[] __asm__("s_08288518");
extern const char msg_oaCbSimuCS[] __asm__("s_0828856c");

int DeviceData_Init(struct DeviceData **pp, void *owner, void *cfg, struct DeviceDataInfo *info)
    __asm__("FUN_0807a6b4");

static __inline__ int sDeviceData_GetConfigParams(struct DeviceData *const m, void *cfg)
{
    int err = 0;
    char key[64];
    const char *value;
    unsigned int len;
    int val;
    enum Protocol proto;
    unsigned int i;

    value = 0;
    proto = 0;
    len = 0;
    val = 0;
    key[0] = str_zero[0];
    memset(key + 1, 0, sizeof(key) - 1);
    if (cfg == 0) {
        err = 1;
        CDispatcher_SendError2Router(m->owner, msg_noConfig);
    } else {
        if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_name, m->info->component, &value, &len) != 0) {
            err = 1;
            CDispatcher_SendError2Router(m->owner, msg_getName);
        } else if (len > 63) {
            err = 1;
            CDispatcher_SendError2Router(m->owner, msg_nameLong);
        } else
            StarRec_PAL_strncpy(m->name, value, len);
        if (err == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_database, str_defOadb, &value, &len) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_getDatabase);
            } else if ((m->database = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_calloc);
            } else {
                StarRec_PAL_memset(m->database, 0, 4);
                StarRec_PAL_strncpy(m->database, value, len);
            }
        }
        if (err == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_databaseSimuCS, str_defOadb, &value, &len)
                != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_getDatabaseSimuCS);
            } else if ((m->databaseSimuCS = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_calloc2);
            } else {
                StarRec_PAL_memset(m->databaseSimuCS, 0, 4);
                StarRec_PAL_strncpy(m->databaseSimuCS, value, len);
            }
        }
        if (err == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_dataAccess, str_empty, &value, &len) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_getDataAccess);
            } else if (len > 63) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_dataAccessLong);
            } else
                StarRec_PAL_strncpy(m->dataAccess, value, len);
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_dlIncStep, 0, 0, 0x7fffffff, 1, &val) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_dlTimeout);
            } else
                m->dlIncStep = val;
        }
        if (err == 0) {
            switch (ConfigMgr_GetArrayCount(cfg, m->info->component, key_svcOrder, &m->svcCount)) {
            case 9:
                m->svcCount = 1;
                if ((m->svcOrder = internStarRec_PAL_calloc(1, sizeof(int))) == 0) {
                    m->svcCount = 0;
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_calloc);
                } else
                    m->svcOrder[0] = 1;
                break;
            case 0:
                if ((m->svcOrder = internStarRec_PAL_calloc(m->svcCount, sizeof(int))) == 0) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_calloc);
                } else {
                    for (i = 0; (i < m->svcCount) & !err; i++) {
                        if (ConfigMgr_GetValueStringElem(cfg, m->info->component, key_svcOrder, i, &value, &len) != 0) {
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_getSvcOrder);
                        } else if (len == 0) {
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_svcOrderEmpty);
                        } else {
                            StarRec_PAL_memset(key, 0, sizeof(key));
                            StarRec_PAL_strncpy(key, value, len);
                            if (Protocol_fromStr(key, &proto) == 1) {
                                err = 1;
                                CDispatcher_SendError2Router(m->owner, msg_svcType);
                            } else
                                m->svcOrder[i] = proto;
                        }
                    }
                    if (err == 1)
                        m->svcCount = m->svcOrder[0] = 1;
                }
                break;
            }
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_dlTimeout, 0, 1, 0x7fffffff, 100, &val) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_dlTimeout);
            } else
                m->dlTimeout = val;
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_blockSize, 0, 1, 0x400, 10, &m->blockSizeAT) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_blockSize);
            }
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_gcfQueue, 0, 1, 0x1000, 0x400, &val) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_gcfQueue);
            } else
                m->gcfQueueSize = val;
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_inQueue, 0, 0x80, 0x19000, 0x2800, &val) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_inQueue);
            } else
                m->inQueueSize = val;
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_fcContinue, 0, 0, 100, 40, &val) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_fcContinue);
            } else
                m->fcContinue = val * m->inQueueSize / 100;
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_fcStop, 0, 0, 100, 50, &val) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_fcStop);
            } else
                m->fcStop = val * m->inQueueSize / 100;
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_ddLimit, 0, 1, 10000, 10000, &m->ddLimit) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_ddLimit);
            }
        }
        if (err == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_simuAddr, str_empty, &value, &len) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_simuAddr);
            } else
                StarRec_PAL_strncpy(m->simuAddr, value, len);
        }
        if (err == 0) {
            unsigned int n;
            int v[6];

            n = 0;
            StarRec_PAL_memset(v, 0, sizeof(v));
            if (ConfigMgr_GetArrayCount(cfg, m->info->component, key_cfgAt, &n) == 0) {
                if (n != 6) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_cfgAtCount);
                } else {
                    for (i = 0; (i < n) & !err; i++)
                        if (Config_GetInt(cfg, m->info->component, key_cfgAt, i, 0, 0x400, 0, &v[i]) != 0) {
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_cfgAt);
                        }
                    if (err == 0) {
                        m->cfgAt[0] = v[0];
                        m->cfgAt[1] = v[1];
                        m->cfgAt[2] = v[2];
                        m->cfgAt[3] = v[3];
                        m->cfgAt[4] = v[4];
                        m->cfgAt[5] = v[5];
                    }
                }
            }
        }
        if (err == 0) {
            unsigned int n;
            int v[2];

            n = 0;
            StarRec_PAL_memset(v, 0, sizeof(v));
            if (ConfigMgr_GetArrayCount(cfg, m->info->component, key_cfgIrmc, &n) == 0) {
                if (n != 2) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_cfgIrmcCount);
                } else {
                    for (i = 0; (i < n) & !err; i++)
                        if (Config_GetInt(cfg, m->info->component, key_cfgIrmc, i, 0, 0x400, 0, &v[i]) != 0) {
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_cfgIrmc);
                        }
                    if (err == 0) {
                        m->cfgIrmc[0] = v[0];
                        m->cfgIrmc[1] = v[1];
                    }
                }
            }
        }
        if (err == 0) {
            unsigned int n;
            int v[2];

            n = 0;
            StarRec_PAL_memset(v, 0, sizeof(v));
            if (ConfigMgr_GetArrayCount(cfg, m->info->component, key_cfgPbftp, &n) == 0) {
                if (n != 2) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_cfgPbftpCount);
                } else {
                    for (i = 0; (i < n) & !err; i++)
                        if (Config_GetInt(cfg, m->info->component, key_cfgPbftp, i, 0, 0x400, 0, &v[i]) != 0) {
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_cfgPbftp);
                        }
                    if (err == 0) {
                        m->cfgPbftp[0] = v[0];
                        m->cfgPbftp[1] = v[1];
                    }
                }
            }
        }
        if (err == 0) {
            unsigned int n;
            int v[2];

            n = 0;
            StarRec_PAL_memset(v, 0, sizeof(v));
            if (ConfigMgr_GetArrayCount(cfg, m->info->component, key_cfgFbus, &n) == 0) {
                if (n != 2) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_cfgFbusCount);
                } else {
                    for (i = 0; (i < n) & !err; i++)
                        if (Config_GetInt(cfg, m->info->component, key_cfgFbus, i, 0, 0x400, 0, &v[i]) != 0) {
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_cfgFbus);
                        }
                    if (err == 0) {
                        m->cfgFbus[0] = v[0];
                        m->cfgFbus[1] = v[1];
                    }
                }
            }
        }
        if (err == 0) {
            unsigned int n;
            int v[2];

            n = 0;
            StarRec_PAL_memset(v, 0, sizeof(v));
            switch (ConfigMgr_GetArrayCount(cfg, m->info->component, key_cfgSyncml, &n)) {
            case 9:
                m->cfgSyncml[0] = 3;
                m->cfgSyncml[1] = 30;
                break;
            case 0:
                if (n != 2) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_cfgSyncmlCount);
                } else {
                    for (i = 0; (i < n) & !err; i++)
                        if (Config_GetInt(cfg, m->info->component, key_cfgSyncml, i, 0, 0x400, 0, &v[i]) != 0) {
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_cfgSyncml);
                        }
                    if (err == 0) {
                        m->cfgSyncml[0] = v[0];
                        m->cfgSyncml[1] = v[1];
                    }
                }
                break;
            }
        }
        if (err == 0) {
            unsigned int n;
            int v[2];

            n = 0;
            StarRec_PAL_memset(v, 0, sizeof(v));
            if (ConfigMgr_GetArrayCount(cfg, m->info->component, key_cfgAccAt, &n) == 0) {
                if (n != 2) {
                    err = 1;
                    CDispatcher_SendError2Router(m->owner, msg_cfgAccAtCount);
                } else {
                    for (i = 0; (i < n) & !err; i++)
                        if (Config_GetInt(cfg, m->info->component, key_cfgAccAt, i, 0, 0x400, 0, &v[i]) != 0) {
                            err = 1;
                            CDispatcher_SendError2Router(m->owner, msg_cfgAccAt);
                        }
                    if (err == 0) {
                        m->cfgAccAt[0] = v[0];
                        m->cfgAccAt[1] = v[1];
                    }
                }
            }
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_supportSimuCs, 0, 0, 1, 0, &val) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_supportSimuCs);
            } else
                m->supportSimuCs = val;
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_simuCsLimit, 0, 1, 100, 100, &val) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_simuCsLimit);
            } else
                m->simuCsLimit = val;
        }
        if (err == 0) {
            if (ConfigMgr_GetValueStringDef(cfg, m->info->component, key_simDevice, str_empty, &value, &len) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_simDevice);
            } else if (len > 63) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_simDeviceLong);
            } else
                StarRec_PAL_strncpy(m->simDevice, value, len);
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_syncmlTimeout, 0, 0, 0x7fffffff, 90, &val) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_syncmlTimeout);
            } else
                m->syncmlTimeout = val;
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_contactsLimit, 0, 0, 100000, 100000, &m->contactsLimit)
                != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_contactsLimit);
            }
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_irmcTimeout, 0, 0, 0x7fffffff, 90, &val) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_irmcTimeout);
            } else
                m->irmcTimeout = val;
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_pbftpTimeout, 0, 0, 0x7fffffff, 90, &val) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_pbftpTimeout);
            } else
                m->pbftpTimeout = val;
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_pbapTimeout, 0, 0, 0x7fffffff, 720, &val) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_pbapTimeout);
            } else
                m->pbapTimeout = val;
        }
        if (err == 0) {
            if (Config_GetInt(cfg, m->info->component, key_serviceFallback, 0, 0, 1, 0, &val) != 0) {
                err = 1;
                CDispatcher_SendError2Router(m->owner, msg_serviceFallback);
            } else
                m->serviceFallback = val;
        }
    }
    return err;
}

int DeviceData_Init(struct DeviceData **pp, void *owner, void *cfg, struct DeviceDataInfo *info)
{
    int ret = 0;
    struct DeviceData *m;

    if (pp == 0 || owner == 0 || cfg == 0 || info == 0)
        ret = 1;
    else if ((m = internStarRec_PAL_calloc(1, sizeof(struct DeviceData))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(owner, msg_malloc);
    } else {
        m->info = info;
        m->owner = owner;
        StarRec_PAL_strcpy(m->region, str_europe);
        m->f84 = m->f80 = 0;
        if (m->info->service == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_service);
        } else if (m->info->component == 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_component);
        } else if (sDeviceData_GetConfigParams(m, cfg) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_getConfig);
        } else if (DataAccess_GetBuf(m->database, &m->oaMgr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_oaCore);
        } else if (DataAccess_GetBuf(m->databaseSimuCS, &m->oaMgrSimuCS) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_oaCoreSimuCS);
        } else if (GCFMsgMgr_Init(&m->gcfMsgMgr, m->gcfQueueSize, str_msgMgrThread1, 1) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_gcfMsgMgr1);
        } else if (GCFMsgMgr_Init(&m->gcfMsgMgr2, 16, str_msgMgrThread2, 1) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_gcfMsgMgr2);
        } else if (SharedMemAccess_Create(&m->shm2, 4, 0) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_shm1);
        } else if (SharedMemAccess_Create(&m->shm3, 4, 0) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_shm2);
        } else if (SharedMemAccess_Create(&m->shm1, 4, 0) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_shm3);
        } else if (SharedMemAccess_Create(&m->shm4, 8, 0) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_shm4);
        } else if (SysCallMgr_Init(&m->sysCallMgr, owner, 4, 1000, 1) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_sysCallMgr);
        } else if (EventMgr_Init(&m->eventMgr, owner) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_eventMgr);
        } else if (MsgQueue_Init(&m->msgQueue, m->inQueueSize) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_msgQueue);
        } else if (GCFStrArray_Init(&m->strArray) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_strArray);
        } else if (GCFStrArray_Init(&m->strArray2) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_strArray2);
        } else if (DeviceData_RegisterCallbacks(m) == 1) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_regCb);
        } else if (ObjectAccessCore_AddCallback(m->oaMgr, DeviceData_EvtObjectAccessOpenedCB, m) != 1) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_oaCb);
        } else if (ObjectAccessCore_AddCallback(m->oaMgrSimuCS, DeviceData_EvtObjectAccessSimuCSOpenedCB, m) != 1) {
            ret = 1;
            CDispatcher_SendError2Router(owner, msg_oaCbSimuCS);
        } else
            *pp = m;
        if (ret != 0)
            DeviceData_DeInit(pp);
    }
    return ret;
}
