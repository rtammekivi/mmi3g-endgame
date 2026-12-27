/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
/* asmtree-syms: memcpy=0x08047040 */
struct RcService {
    int type;
    char pad4[12 - 4];
};

struct RcModel {
    char manufacturer[32];
    char model[32];
    int id;
};

struct RcConnState {
    unsigned int opened : 1;
    unsigned int connected : 1;
    unsigned int sco : 1;
};

struct RcData {
    char pad0[0x40];
    int slotState;
    struct RcModel model;
    struct RcService *pService;
    struct RcConnState hsp;
    struct RcConnState hfp;
    struct RcConnState spp;
    struct RcConnState bths;
    struct RcConnState rc;
    int gapHandle;
    int svcHandle;
    char pada8[0xb0 - 0xa8];
    int reason;
    char address[24];
    int swdlActive;
};

struct RcConfig {
    int pad0;
    int pad4;
    struct RcService *services;
};

struct RcCtrl {
    void *owner;
    struct RcConfig *cfg;
    unsigned int mode;
    void *mutex;
};

struct RcServiceConnectEvt {
    struct RcCtrl *rc;
    char address[18];
    char service[64];
    char name[64];
    int gapHandle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int Profile_FromString(const char *s, int *value) __asm__("FUN_08102be8");
int RcCtrl_FindRemote(struct RcCtrl *rc, const char *name, struct RcData **remote) __asm__("FUN_0811b7b8");
int sRcCtrl_Disconnect(struct RcCtrl *rc, struct RcData *pRcData, int service) __asm__("FUN_0811b848");
int RcCtrl_SwDlFsm(struct RcCtrl *rc, struct RcData *slot, int cmd) __asm__("FUN_08104990");
int RcCtrl_RcOpen_Call(struct RcCtrl *rc, struct RcData *pRcData) __asm__("FUN_0811d26c");
int RcCtrl_BSSServiceConnected_Call(struct RcCtrl *rc, int handle, int connected) __asm__("FUN_0811d550");
int RcCtrl_BSSHSPConnect_Call(struct RcCtrl *rc, struct RcData *pRcData) __asm__("FUN_0811da40");
int RcCtrl_BSSHFPOpen_Call(struct RcCtrl *rc, int *pSvcHandle) __asm__("FUN_0811e0b8");
int RcCtrl_BSSHFPConnect_Call(struct RcCtrl *rc, struct RcData *pRcData) __asm__("FUN_0811e370");
int RcCtrl_BSSSPPOpen_Call(struct RcCtrl *rc, int *pSvcHandle) __asm__("FUN_0811e9f0");
int RcCtrl_BSSSPPConnect_Call(struct RcCtrl *rc, struct RcData *pRcData) __asm__("FUN_0811eca8");
int RcCtrl_BthsOpen_Call(struct RcCtrl *rc, int *pSvcHandle) __asm__("FUN_0811f344");
int RcCtrl_BthsConnect_Call(struct RcCtrl *rc, struct RcData *pRcData) __asm__("FUN_0811f5fc");
int RcCtrl_RcConnected_Event(struct RcCtrl *rc, struct RcData *pRcData) __asm__("FUN_0811fc88");
int RcCtrl_DmlMgrGetDeviceProperties_Call(struct RcCtrl *rc, const char *address, const char *service, struct RcModel *model, void *values, void *names) __asm__("FUN_0811ff70");

extern const struct RcModel rcModel_empty __asm__("d_08309530");
extern const char str_spp[] __asm__("s_0830979c");
extern const char msg_scMutexWait[] __asm__("s_08309574");
extern const char msg_scMode[] __asm__("s_083095d0");
extern const char msg_scMutexSignal[] __asm__("s_08309614");
extern const char msg_scFindRemote[] __asm__("s_08309670");
extern const char msg_scSlotState[] __asm__("s_08309710");
extern const char msg_gsServiceName[] __asm__("s_083097a0");
extern const char msg_gsServiceType[] __asm__("s_083097e8");
extern const char msg_scGetService[] __asm__("s_08309840");
extern const char msg_scAlreadyConnected[] __asm__("s_083098bc");
extern const char msg_scSwdlActive[] __asm__("s_08309934");
extern const char msg_scServiceConnected[] __asm__("s_08309998");
extern const char msg_scInvalidPointer[] __asm__("s_083099ec");
extern const char msg_scUnknownService[] __asm__("s_08309a60");
extern const char msg_scSwDlFsm[] __asm__("s_08309ab8");
extern const char msg_scCopyRcModel[] __asm__("s_08309afc");
extern const char msg_scInvalidRcData[] __asm__("s_08309b44");
extern const char msg_scArrayInit1[] __asm__("s_08309b9c");
extern const char msg_scArrayInit2[] __asm__("s_08309bf4");
extern const char msg_scArrayDeInit1[] __asm__("s_08309c4c");
extern const char msg_scArrayDeInit2[] __asm__("s_08309ca4");
extern const char msg_scRcConnected[] __asm__("s_08309cfc");
extern const char msg_scInvalidState[] __asm__("s_08309d58");
extern const char msg_scAborted[] __asm__("s_08309d94");
extern const char msg_scDiscarded[] __asm__("s_08309de8");

static __inline__ int sRcCtrl_GetServiceDataPtrByName(struct RcCtrl *rc, const char *name, struct RcService **ppService)
{
    int ret = 1;
    int type = 0;
    unsigned int i;
    struct RcConfig *cfg;

    if (rc != 0) {
        if (name == 0)
            CDispatcher_SendError2Router(rc->owner, msg_gsServiceName);
        else if (Profile_FromString(name, &type) == 1)
            CDispatcher_SendError2Router(rc->owner, msg_gsServiceType);
        else {
            cfg = rc->cfg;
            i = 0;
            *ppService = 0;
            while (cfg->services[i].type != 0 && ret == 1) {
                if (type == cfg->services[i].type) {
                    ret = 0;
                    *ppService = &cfg->services[i];
                } else
                    i++;
            }
        }
    }
    return ret;
}

static __inline__ int RcCtrl_CopyRcModel(struct RcModel *dst, const struct RcModel *src)
{
    int ret = 1;

    if (src == 0)
        ret = 0;
    else
        StarRec_PAL_memcpy(dst, src, sizeof(struct RcModel));
    return ret;
}

void RcCtrl_GcfMsgMgr_Event_ServiceConnectCB(void *pEvt, int cmd) __asm__("FUN_0811c974");

void RcCtrl_GcfMsgMgr_Event_ServiceConnectCB(void *pEvt, int cmd)
{
    struct RcServiceConnectEvt *e = pEvt;
    int err = 0;
    int state = 1;
    struct RcData *pRcData = 0;
    struct RcService *pService = 0;
    void *values = 0;
    void *names = 0;
    struct RcModel model = rcModel_empty;
    int renamed = 0;
    int type;

    if (e == 0)
        return;
    if (e->rc != 0) {
        if (cmd == 1) {
            do {
                if (StarRec_PAL_MutexWait(e->rc->mutex) != 0) {
                    err = 1;
                    CDispatcher_SendError2Router(e->rc->owner, msg_scMutexWait);
                } else {
                    switch (e->rc->mode) {
                    case 0:
                        break;
                    case 1:
                        state = 0;
                        break;
                    case 2:
                        state = 0;
                        break;
                    default:
                        state = 0;
                        CDispatcher_SendError2Router(e->rc->owner, msg_scMode);
                        break;
                    }
                    if (StarRec_PAL_MutexSignal(e->rc->mutex) != 0) {
                        err = 1;
                        CDispatcher_SendError2Router(e->rc->owner, msg_scMutexSignal);
                    }
                }
                switch (state) {
                case 0:
                    break;
                case 1:
                    if (RcCtrl_FindRemote(e->rc, e->name, &pRcData) != 0) {
                        state = 16;
                        err = 1;
                        CDispatcher_SendError2Router(e->rc->owner, msg_scFindRemote);
                    } else if (pRcData->slotState == 1)
                        state = 2;
                    else {
                        state = 16;
                        err = 1;
                        CDispatcher_SendError2Router(e->rc->owner, msg_scSlotState);
                    }
                    break;
                case 2:
                    type = 0;
                    if (Profile_FromString(e->service, &type) == 0 && type == 5) {
                        renamed = 1;
                        StarRec_PAL_strcpy(e->service, str_spp);
                    }
                    if (sRcCtrl_GetServiceDataPtrByName(e->rc, e->service, &pService) != 0) {
                        state = 16;
                        err = 1;
                        CDispatcher_SendError2Router(e->rc->owner, msg_scGetService);
                    } else
                        state = 3;
                    break;
                case 3:
                    if (pRcData->pService != 0) {
                        err = 1;
                        CDispatcher_SendError2Router(e->rc->owner, msg_scAlreadyConnected);
                        if (RcCtrl_BSSServiceConnected_Call(e->rc, e->gapHandle, 0) != 0)
                            CDispatcher_SendError2Router(e->rc->owner, msg_scServiceConnected);
                        state = 0;
                    } else if (pRcData->swdlActive != 0 && renamed == 0) {
                        err = 1;
                        CDispatcher_SendError2Router(e->rc->owner, msg_scSwdlActive);
                        if (RcCtrl_BSSServiceConnected_Call(e->rc, e->gapHandle, 0) != 0)
                            CDispatcher_SendError2Router(e->rc->owner, msg_scServiceConnected);
                        state = 0;
                    } else
                        state = 4;
                    break;
                case 4:
                    if (pRcData == 0 || pService == 0) {
                        state = 0;
                        err = 1;
                        CDispatcher_SendError2Router(e->rc->owner, msg_scInvalidPointer);
                    } else {
                        pRcData->gapHandle = e->gapHandle;
                        pRcData->pService = pService;
                        StarRec_PAL_strcpy(pRcData->address, e->address);
                        pRcData->reason = 0;
                        switch (pService->type) {
                        case 1:
                            state = 8;
                            break;
                        case 2:
                            state = 5;
                            break;
                        case 3:
                            state = 6;
                            break;
                        case 4:
                            state = 7;
                            break;
                        default:
                            state = 16;
                            err = 1;
                            CDispatcher_SendError2Router(e->rc->owner, msg_scUnknownService);
                            break;
                        }
                    }
                    break;
                case 5:
                    if (pRcData == 0) {
                        state = 0;
                        err = 1;
                        CDispatcher_SendError2Router(e->rc->owner, msg_scInvalidRcData);
                    } else if (RcCtrl_BSSHFPOpen_Call(e->rc, &pRcData->svcHandle) != 0) {
                        pRcData->hfp.opened = 0;
                        state = 16;
                        err = 1;
                    } else {
                        pRcData->hfp.opened = 1;
                        pRcData->hfp.sco = 0;
                        state = 9;
                    }
                    break;
                case 6:
                    if (pRcData == 0) {
                        state = 0;
                        err = 1;
                        CDispatcher_SendError2Router(e->rc->owner, msg_scInvalidRcData);
                    } else if (RcCtrl_BSSSPPOpen_Call(e->rc, &pRcData->svcHandle) != 0) {
                        pRcData->spp.opened = 0;
                        state = 16;
                        err = 1;
                        RcCtrl_SwDlFsm(e->rc, pRcData, 7);
                    } else {
                        pRcData->spp.opened = 1;
                        pRcData->spp.sco = 0;
                        state = 10;
                    }
                    break;
                case 7:
                    if (pRcData == 0) {
                        state = 0;
                        err = 1;
                        CDispatcher_SendError2Router(e->rc->owner, msg_scInvalidRcData);
                    } else if (RcCtrl_BthsOpen_Call(e->rc, &pRcData->svcHandle) != 0) {
                        pRcData->bths.opened = 0;
                        state = 16;
                        err = 1;
                    } else {
                        pRcData->bths.opened = 1;
                        pRcData->bths.sco = 0;
                        state = 11;
                    }
                    break;
                case 8:
                    if (pRcData == 0) {
                        state = 0;
                        err = 1;
                        CDispatcher_SendError2Router(e->rc->owner, msg_scInvalidRcData);
                    } else if (RcCtrl_BSSHSPConnect_Call(e->rc, pRcData) != 0) {
                        pRcData->hsp.opened = 0;
                        pRcData->hsp.connected = 0;
                        pRcData->hsp.sco = 0;
                        pRcData->pService = 0;
                        err = 1;
                        state = 16;
                    } else {
                        pRcData->hsp.opened = 1;
                        pRcData->hsp.connected = 1;
                        pRcData->hsp.sco = 0;
                        state = 12;
                    }
                    break;
                case 9:
                    if (pRcData == 0) {
                        state = 0;
                        err = 1;
                        CDispatcher_SendError2Router(e->rc->owner, msg_scInvalidRcData);
                    } else if (RcCtrl_BSSHFPConnect_Call(e->rc, pRcData) != 0) {
                        pRcData->hfp.connected = 0;
                        state = 16;
                        err = 1;
                    } else {
                        pRcData->hfp.connected = 1;
                        state = 12;
                    }
                    break;
                case 10:
                    if (pRcData == 0) {
                        state = 0;
                        err = 1;
                        CDispatcher_SendError2Router(e->rc->owner, msg_scInvalidRcData);
                    } else if (RcCtrl_BSSSPPConnect_Call(e->rc, pRcData) != 0) {
                        pRcData->spp.connected = 0;
                        state = 16;
                        err = 1;
                    } else {
                        pRcData->spp.connected = 1;
                        state = 12;
                    }
                    break;
                case 11:
                    if (pRcData == 0) {
                        state = 0;
                        err = 1;
                        CDispatcher_SendError2Router(e->rc->owner, msg_scInvalidRcData);
                    } else if (RcCtrl_BthsConnect_Call(e->rc, pRcData) != 0) {
                        pRcData->bths.connected = 0;
                        state = 16;
                        err = 1;
                    } else {
                        pRcData->bths.connected = 1;
                        state = 12;
                    }
                    break;
                case 12:
                    if (pRcData == 0) {
                        state = 0;
                        err = 1;
                        CDispatcher_SendError2Router(e->rc->owner, msg_scInvalidRcData);
                    } else {
                        if (RcCtrl_SwDlFsm(e->rc, pRcData, 6) != 0)
                            CDispatcher_SendError2Router(e->rc->owner, msg_scSwDlFsm);
                        if (RcCtrl_RcOpen_Call(e->rc, pRcData) != 0) {
                            pRcData->rc.opened = 0;
                            state = 16;
                            err = 1;
                        } else {
                            pRcData->rc.opened = 1;
                            state = 13;
                        }
                    }
                    break;
                case 13:
                    if (pRcData == 0) {
                        state = 0;
                        err = 1;
                        CDispatcher_SendError2Router(e->rc->owner, msg_scInvalidRcData);
                    } else {
                        unsigned int manufacturerLen = StarRec_PAL_strlen(pRcData->model.manufacturer);
                        unsigned int modelLen = StarRec_PAL_strlen(pRcData->model.model);

                        if (manufacturerLen != 0 && modelLen != 0) {
                            if (RcCtrl_CopyRcModel(&model, &pRcData->model) == 1)
                                state = 16;
                            else {
                                state = 16;
                                err = 1;
                                CDispatcher_SendError2Router(e->rc->owner, msg_scCopyRcModel);
                            }
                        } else
                            state = 15;
                    }
                    break;
                case 15:
                    if (pRcData == 0) {
                        state = 0;
                        err = 1;
                        CDispatcher_SendError2Router(e->rc->owner, msg_scInvalidRcData);
                    } else {
                        StarRec_PAL_memset(&model, 0, sizeof(model));
                        if (GCFStrArray_Init(&values) != 0) {
                            state = 16;
                            err = 1;
                            CDispatcher_SendError2Router(e->rc->owner, msg_scArrayInit1);
                        } else if (GCFStrArray_Init(&names) != 0) {
                            state = 16;
                            err = 1;
                            CDispatcher_SendError2Router(e->rc->owner, msg_scArrayInit2);
                        } else {
                            state = 16;
                            if (RcCtrl_DmlMgrGetDeviceProperties_Call(e->rc, e->address, e->service, &model, values, names) != 0)
                                err = 1;
                        }
                        if (values != 0) {
                            if (GCFStrArray_DeInit(&values) != 0) {
                                state = 16;
                                err = 1;
                                CDispatcher_SendError2Router(e->rc->owner, msg_scArrayDeInit1);
                            }
                        }
                        if (names != 0) {
                            if (GCFStrArray_DeInit(&names) != 0) {
                                state = 16;
                                err = 1;
                                CDispatcher_SendError2Router(e->rc->owner, msg_scArrayDeInit2);
                            }
                        }
                    }
                    break;
                case 16:
                    if (err != 0 && pService != 0)
                        sRcCtrl_Disconnect(e->rc, pRcData, pService->type);
                    if (RcCtrl_BSSServiceConnected_Call(e->rc, e->gapHandle, err ^ 1) != 0) {
                        err = 1;
                        CDispatcher_SendError2Router(e->rc->owner, msg_scServiceConnected);
                    }
                    if (err == 0) {
                        if (RcCtrl_RcConnected_Event(e->rc, pRcData) != 0) {
                            err = 1;
                            CDispatcher_SendError2Router(e->rc->owner, msg_scRcConnected);
                        }
                    }
                    state = 0;
                    break;
                default:
                    state = 0;
                    err = 1;
                    CDispatcher_SendError2Router(e->rc->owner, msg_scInvalidState);
                    break;
                }
            } while (state != 0);
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(e->rc->owner, msg_scAborted);
        else
            CDispatcher_SendInfo2Router(e->rc->owner, msg_scDiscarded);
    }
    internStarRec_PAL_free(e);
}
