#include "scp.h"

typedef struct HostAgentCbs {
    int (*open)(void **handle, void *arg);
    void (*close)(void **handle);
    int a8;
    void *arg;
} HostAgentCbs;

typedef struct HostAgentCfg {
    const char *section;
    HostAgentCbs *cbs;
    const char *path;
} HostAgentCfg;

typedef struct RegfItem {
    unsigned int count;
    char **svcs;
    char **calls;
    struct RegfItem *next;
} RegfItem;

typedef struct HostAgentConf {
    int a0;
    struct HostAgent *agent;
    void *mgr;
    RegfItem *regf;
    unsigned int msgQueueDepth;
    unsigned int msgListDepth;
    int ddsBufferSize;
    int decMemBlockSize;
    int decMaxNumBlocks;
    char **regMsgList;
    char **runMsgList;
    char **rackMsgList;
    int a112;
} HostAgentConf;

typedef struct HostAgentData {
    int a0;
    void *parser;
    void *handle;
    void *samHandle;
    StarRec_PAL_Thread ddsReceive;
    StarRec_PAL_Thread ddsSend;
    StarRec_PAL_Thread timeout;
    StarRec_PAL_Thread msgList;
    StarRec_PAL_Mutex mutex;
    void *pool;
    MsgQueue *queue;
    int a44;
    int a48;
    StarRec_PAL_Sema sema;
    HostAgentCfg *cfg;
    int a60;
    HostAgentConf conf;
} HostAgentData;

typedef struct HostAgent {
    void *fn[4];
    HostAgentData *data;
} HostAgent;

int SSSConfigMgr_Request(const char *path, void **c);
int SSSConfigMgr_Free(void **c);
int ConfigMgr_GetValueIntegerElem(void *c, const char *section, const char *key, int index, void *value);
int ConfigMgr_GetValueArrayEx(void *c, const char *section, const char *key, char ***out);
int ConfigMgr_GetValueArray(void *c, const char *section, const char *key, char ***out);
int ConfigMgr_GetNumValueElems(void *c, const char *section, const char *key, unsigned int *count);
int dynstring_init(char ***pds);
int dynstring_reset(char **ds);
int dynstring_append(char **ds, const char *format, ...);
int dynstring_deInit(char ***pds);
int sDecOuter_SetCb(void) __asm__("FUN_000162b4") __attribute__((visibility("hidden")));
int sHostAgent_Fn1(void) __asm__("FUN_000162d8") __attribute__((visibility("hidden")));
int sHostAgent_Fn2(void) __asm__("FUN_0001644c") __attribute__((visibility("hidden")));
int sHostAgent_Fn3(void) __asm__("FUN_00016584") __attribute__((visibility("hidden")));
int sMsgData_Free(HostAgentData *o, RegfItem **pp) __asm__("FUN_0001603c");
int sCfgOwner_Drain(HostAgentData *o) __asm__("FUN_000160c4");
int sItemPool_Init(void **pp, unsigned int size) __asm__("FUN_0001768c");
int sLocked_Free(void **h) __asm__("FUN_000179c0");
int sCfgOwner_Free(HostAgentData *o) __asm__("FUN_00016138");

int HostAgent_DeInit(HostAgent **pp)
{
    int ret = 0;
    HostAgentData *t;
    HostAgentData *d;

    if (pp == NULL || *pp == NULL || (t = (*pp)->data) == NULL) {
        ret = 2;
        goto out;
    }
    d = t;
    if (d->sema != NULL) {
        if (StarRec_PAL_SemaDeInit(&d->sema) != 0) {
            ret = 4;
        }
    }
    if (ret != 0) {
out:
        return ret;
    }
    if (d->mutex != NULL) {
        if (StarRec_PAL_MutexDeInit(&d->mutex) != 0) {
            ret = 4;
        }
    }
    if (ret != 0) {
        goto out;
    }
    if (d->queue != NULL) {
        if (MsgQueue_DeInit(&d->queue) != 0) {
            ret = 4;
        }
    }
    if (ret != 0) {
        goto out;
    }
    if (d->pool != NULL) {
        if (sLocked_Free(&d->pool) != 0) {
            ret = 4;
        }
    }
    if (ret != 0) {
        return ret;
    }
    if (d->ddsReceive != NULL) {
        if (StarRec_PAL_ThreadDeInit(&d->ddsReceive) != 0) {
            ret = 4;
        }
    }
    if (ret != 0) {
        return ret;
    }
    if (d->ddsSend != NULL) {
        if (StarRec_PAL_ThreadDeInit(&d->ddsSend) != 0) {
            ret = 4;
        }
    }
    if (ret != 0) {
        return ret;
    }
    if (d->timeout != NULL) {
        if (StarRec_PAL_ThreadDeInit(&d->timeout) != 0) {
            ret = 4;
        }
    }
    if (ret != 0) {
        return ret;
    }
    if (d->msgList != NULL) {
        if (StarRec_PAL_ThreadDeInit(&d->msgList) != 0) {
            ret = 4;
        }
    }
    if (ret != 0) {
        return ret;
    }
    if (d->handle != NULL && d->cfg->cbs->close != NULL) {
        d->cfg->cbs->close(&d->handle);
    }
    if (ret != 0) {
        return ret;
    }
    if (d->conf.mgr != NULL) {
        if (sCfgOwner_Free(d) != 0) {
            ret = 4;
        }
    }
    if (ret != 0) {
        return ret;
    }
    if (d->conf.mgr != NULL) {
        if (SSSConfigMgr_Free(&d->conf.mgr) != 0) {
            ret = 4;
        }
    }
    if (ret != 0) {
        return ret;
    }
    if (d->parser != NULL) {
        if (GCFParse_DeInit(&d->parser) != 0) {
            ret = 4;
        }
    }
    if (ret == 0) {
        internStarRec_PAL_free(d);
        internStarRec_PAL_free(*pp);
        *pp = NULL;
    }
    return ret;
}

static inline int sHostAgent_ReadRegf(HostAgentData *d)
{
    int ret = 0;
    char **ds = NULL;
    RegfItem *item = NULL;
    int done = 0;
    unsigned int count = 0;
    int n;
    int rc;

    if (d == NULL) {
        ret = 1;
    } else if (dynstring_init(&ds) != 0) {
        ret = 4;
    } else {
        n = 0;
        do {
            if (dynstring_reset(ds) != 0) {
                ret = 4;
            } else if (dynstring_append(ds, "%s_%d", "RegfSvcList", n + 1) != 0) {
                ret = 4;
            } else {
                rc = ConfigMgr_GetNumValueElems(d->conf.mgr, d->cfg->section, *ds, &count);
                switch (rc) {
                case 0:
                    if (count != 0) {
                        item = internStarRec_PAL_calloc(1, 16);
                        if (item == NULL) {
                            ret = 2;
                        } else {
                            item->count = count;
                        }
                    } else {
                        ret = 4;
                    }
                    break;
                case 9:
                    done = 1;
                    break;
                default:
                    ret = 4;
                    break;
                }
                if (ret == 0 && rc == 0 && item != NULL) {
                    if (ConfigMgr_GetValueArray(d->conf.mgr, d->cfg->section, *ds, &item->svcs) != 0) {
                        ret = 4;
                    } else if (dynstring_reset(ds) != 0) {
                        ret = 4;
                    } else if (dynstring_append(ds, "%s_%d", "RegfCall", n + 1) != 0) {
                        ret = 4;
                    } else if (ConfigMgr_GetValueArrayEx(d->conf.mgr, d->cfg->section, *ds, &item->calls) != 0) {
                        ret = 4;
                    } else {
                        item->next = d->conf.regf;
                        d->conf.regf = item;
                        item = NULL;
                    }
                }
            }
            n++;
        } while (ret == 0 && done != 1);
        if (dynstring_deInit(&ds) != 0) {
            ret = 4;
        }
        if (ret != 0) {
            if (item != NULL) {
                register RegfItem **pi __asm__ ("r5") = &item;
                sMsgData_Free(d, pi);
            }
            sCfgOwner_Drain(d);
        }
    }
    return ret;
}

static inline int sHostAgent_ReadConfig(HostAgentData *d)
{
    int ret = 0;
    int rc;

    if (d == NULL) {
        ret = 1;
    } else if (d->cfg == NULL) {
        ret = 1;
    } else if (d->cfg->path == NULL) {
        ret = 1;
    } else if (*d->cfg->path == 0) {
        ret = 1;
    } else {
        if (ConfigMgr_GetValueIntegerElem(d->conf.mgr, d->cfg->section, "MsgQueueDepth", 0, &d->conf.msgQueueDepth) != 0) {
            ret = 4;
        } else if (ConfigMgr_GetValueIntegerElem(d->conf.mgr, d->cfg->section, "MsgListDepth", 0, &d->conf.msgListDepth) != 0) {
            ret = 4;
        } else if (ConfigMgr_GetValueIntegerElem(d->conf.mgr, d->cfg->section, "DDSBufferSize", 0, &d->conf.ddsBufferSize) != 0) {
            ret = 4;
        } else {
            rc = ConfigMgr_GetValueIntegerElem(d->conf.mgr, d->cfg->section, "DecMemBlockSize", 0, &d->conf.decMemBlockSize);
            if (rc != 0 && rc != 9) {
                ret = 4;
            } else {
                rc = ConfigMgr_GetValueIntegerElem(d->conf.mgr, d->cfg->section, "DecMaxNumBlocks", 0, &d->conf.decMaxNumBlocks);
                if (rc != 0 && rc != 9) {
                    ret = 4;
                } else {
                    rc = ConfigMgr_GetValueArrayEx(d->conf.mgr, d->cfg->section, "RunMsgList", &d->conf.runMsgList);
                    if (rc != 0 && rc != 9) {
                        ret = 4;
                    } else {
                        rc = ConfigMgr_GetValueArrayEx(d->conf.mgr, d->cfg->section, "RegMsgList", &d->conf.regMsgList);
                        if (rc != 0 && rc != 9) {
                            ret = 4;
                        } else {
                            rc = ConfigMgr_GetValueArrayEx(d->conf.mgr, d->cfg->section, "RackMsgList", &d->conf.rackMsgList);
                            if (rc != 0 && rc != 9) {
                                ret = 4;
                            } else if (sHostAgent_ReadRegf(d) != 0) {
                                ret = 4;
                            }
                        }
                    }
                }
            }
        }
        if (ret != 0) {
            sCfgOwner_Free(d);
        }
    }
    return ret;
}

int HostAgent_Init(HostAgent **pp, HostAgentCfg *cfg)
{
    int ret = 0;
    HostAgentData *d;
    HostAgent *a;
    HostAgentCbs *cbs;

    if (pp == NULL) {
        ret = 2;
    } else if (*pp != NULL) {
        ret = 2;
    } else if (cfg == NULL) {
        ret = 2;
    } else {
        *pp = internStarRec_PAL_calloc(1, 20);
        if (*pp == NULL) {
            ret = 3;
        } else {
            d = internStarRec_PAL_calloc(1, 116);
            if (d == NULL) {
                ret = 3;
            } else {
                a = *pp;
                d->cfg = cfg;
                a->fn[1] = (void *)sHostAgent_Fn1;
                a->data = d;
                d->a44 = 0;
                a->fn[3] = (void *)sHostAgent_Fn3;
                d->a60 = 0;
                d->conf.a0 = 0;
                a->fn[0] = (void *)sDecOuter_SetCb;
                d->conf.a112 = 0;
                d->conf.agent = a;
                a->fn[2] = (void *)sHostAgent_Fn2;
                d->a48 = 1;
                if (GCFParse_Init(&d->parser) != 0) {
                    ret = 4;
                } else if (SSSConfigMgr_Request(d->cfg->path, &d->conf.mgr) != 0) {
                    ret = 4;
                } else if (sHostAgent_ReadConfig(d) != 0) {
                    ret = 4;
                } else {
                    cbs = d->cfg->cbs;
                    if (cbs != NULL) {
                        if (cbs->open == NULL || cbs->close == NULL || cbs->arg == NULL) {
                            ret = 2;
                        } else if (cbs->open(&d->handle, cbs->arg) != 0) {
                            ret = 4;
                        } else if (StarRec_PAL_SemaInit(&d->sema, 0) != 0) {
                            ret = 4;
                        } else if (StarRec_PAL_MutexInit(&d->mutex) != 0) {
                            ret = 4;
                        } else if (StarRec_PAL_ThreadInit(&d->ddsReceive, "sHostAgent_ThreadDDSReceive", 3) != 0) {
                            ret = 4;
                        } else if (StarRec_PAL_ThreadInit(&d->ddsSend, "sHostAgent_ThreadDDSSend", 3) != 0) {
                            ret = 4;
                        } else if (StarRec_PAL_ThreadInit(&d->timeout, "sHostAgent_ThreadTimeout", 3) != 0) {
                            ret = 4;
                        }
                    }
                    if (StarRec_PAL_ThreadInit(&d->msgList, "sHostAgent_ThreadMsgList", 3) != 0) {
                        ret = 4;
                    }
                    if (sItemPool_Init(&d->pool, d->conf.msgListDepth) != 0) {
                        ret = 4;
                    } else if (MsgQueue_Init(&d->queue, d->conf.msgQueueDepth) != 0) {
                        ret = 4;
                    }
                }
            }
            if (ret != 0) {
                HostAgent_DeInit(pp);
            }
        }
    }
    return ret;
}
