/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DdDeviceProperties {
    char data[68];
};

struct DD {
    void *owner;
    char pad004[0x34 - 0x04];
    char assignedDevice[0x74 - 0x34];
    int simReady;
    int lockState;
    int simState;
    int btAvailable;
    int devAvailable;
    char pad088[0x8c - 0x88];
    unsigned int flags;
    char address[0xa4 - 0x90];
    struct DdDeviceProperties deviceProperties;
    unsigned int numProtocols;
    char pad0ec[0xf0 - 0xec];
    char strF0[64];
    char str130[64];
    char str170[64];
    char pad1b0[0x410 - 0x1b0];
    int simServiceUsed;
    int isNAD;
    char pad418[0x42c - 0x418];
    char data42c[0x16c];
    char pad598[0x688 - 0x598];
    int *protocols;
    char pad68c[0x6f0 - 0x68c];
    char simServiceDevice[1];
};

struct DD_openCtx {
    struct DD *m;
    void *req;
    char assignedDevice[64];
    char service[64];
    char address[1];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
char *StarRec_PAL_strncat(char *dst, const char *src, int n) __asm__("FUN_0804840c");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_RemoveAll(void *a) __asm__("FUN_080473dc");
int DeviceData_GetControlMode(struct DD *m) __asm__("FUN_0807ba30");
int DeviceData_SetControlMode(struct DD *m, int mode) __asm__("FUN_0807ba70");
int sDeviceData_CheckAvailability(struct DD *m, int btAvail, int devAvail, int simReady, int phoneAvail)
    __asm__("FUN_0807c114");
int DD_PhoneGetSimStateV2_Call(struct DD *m, const char *device, int *pSimState) __asm__("FUN_080847e4");
int DD_PhoneGetLockStateV2_Call(struct DD *m, const char *device, int *pLockState) __asm__("FUN_0808499c");
int DD_DmlMgrGetDeviceProperties_Call(struct DD *p, const char *address, const char *service,
    struct DdDeviceProperties *props) __asm__("FUN_08085afc");
int DD_PhoneRegisterEvents_Call(struct DD *m, const char *device, void *events) __asm__("FUN_08087bf8");
int DD_PhoneSimServiceRegisterEvents_Call(struct DD *m, void *events) __asm__("FUN_080887a4");
int DdResult_toStr(int result, const char **out) __asm__("FUN_08089b00");
int Protocol_toStr(int v, const char **out) __asm__("FUN_08089d14");
int DeviceData_Common_SysCallResp(struct DD *m, void *req, const char *ident, const char *value)
    __asm__("FUN_0808a3b8");

extern const char str_systemError[] __asm__("s_082887bc");
extern const char id_result[] __asm__("s_08288824");
extern const char str_aborted[] __asm__("s_08288880");
extern const char msg_version[] __asm__("s_0828c198");
extern const char msg_badAssignedDevice[] __asm__("s_0828c200");
extern const char msg_badAddress[] __asm__("s_0828c23c");
extern const char msg_badService[] __asm__("s_0828c270");
extern const char msg_notIdle[] __asm__("s_0828c2a4");
extern const char msg_serviceOrder[] __asm__("s_0828c2f4");
extern const char str_arrow[] __asm__("s_0828c31c");
extern const char msg_initEventsFailed[] __asm__("s_0828c324");
extern const char str_PHONE_EV_PHONEBOOK_ENTRY[] __asm__("s_0828c364");
extern const char msg_addEntryFailed[] __asm__("s_0828c380");
extern const char str_PHONE_EV_SIMSTATE[] __asm__("s_0828c3d4");
extern const char msg_addSimStateFailed[] __asm__("s_0828c3e8");
extern const char str_PHONE_EV_LOCKSTATE[] __asm__("s_0828c438");
extern const char msg_addLockStateFailed[] __asm__("s_0828c44c");
extern const char str_PHONE_EV_CALLLIST[] __asm__("s_0828c49c");
extern const char msg_addCallListFailed[] __asm__("s_0828c4b0");
extern const char str_PHONE_EV_SUPPSERVICE[] __asm__("s_0828c500");
extern const char msg_addSuppServiceFailed[] __asm__("s_0828c518");
extern const char str_NAD[] __asm__("s_0828c56c");
extern const char msg_nadWithoutSim[] __asm__("s_0828c570");
extern const char msg_removeAllFailed[] __asm__("s_0828c5b0");
extern const char str_SIMSERVICE_EV_CONNECTED[] __asm__("s_0828c5f4");
extern const char msg_addConnectedFailed[] __asm__("s_0828c60c");
extern const char str_SIMSERVICE_EV_DISCONNECTED[] __asm__("s_0828c660");
extern const char msg_addDisconnectedFailed[] __asm__("s_0828c67c");
extern const char str_SIMSERVICE_EV_ERROR[] __asm__("s_0828c6d4");
extern const char msg_addErrorFailed[] __asm__("s_0828c6e8");
extern const char msg_checkAvailFailed[] __asm__("s_0828c738");
extern const char msg_setOpenFailed[] __asm__("s_0828c784");
extern const char msg_resultStringFailed[] __asm__("s_0828c7c4");
extern const char msg_sysCallRespFailed[] __asm__("s_0828c814");
extern const char msg_aborted[] __asm__("s_0828c868");
extern const char msg_discarded[] __asm__("s_0828c8ac");

void DD_GcfMsgMgr_Call_OpenCB(void *arg, int status) __asm__("FUN_0807eb84");

static int sDeviceData_Open(struct DD *const m, const char *pAssignedDevice, const char *pAddress,
    const char *pService)
{
    char buf[512];
    const char *protocol;
    void *pEvents = 0;
    int lockState;
    int simState;
    unsigned int i;
    int ret = 1;
    int state = 1;

    simState = 0;
    lockState = 0;

    if (m == 0)
        ret = 5;
    else if (pAssignedDevice == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_badAssignedDevice);
    } else if (pAddress == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_badAddress);
    } else if (pService == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_badService);
    } else {
        do {
            if (DeviceData_GetControlMode(m) != 0) {
                state = 0;
                ret = 3;
                CDispatcher_SendError2Router(m->owner, msg_notIdle);
            }
            switch (state) {
            case 1:
                StarRec_PAL_memset(&m->deviceProperties, 0, sizeof(m->deviceProperties));
                StarRec_PAL_memset(m->strF0, 0, sizeof(m->strF0));
                StarRec_PAL_memset(m->str170, 0, sizeof(m->str170));
                StarRec_PAL_memset(m->str130, 0, sizeof(m->str130));
                StarRec_PAL_strcpy(m->assignedDevice, pAssignedDevice);
                StarRec_PAL_memset(m->data42c, 0, sizeof(m->data42c));
                StarRec_PAL_strcpy(m->address, pAddress);
                m->flags &= ~2;
                m->flags &= ~1;
                m->isNAD = 0;
                m->simReady = 0;
                m->lockState = 0;
                m->simState = 3;
                m->simServiceUsed = 0;
                i = 0;
                protocol = 0;
                if (m != 0) {
                    StarRec_PAL_sprintf(buf, msg_serviceOrder);
                    for (; i < m->numProtocols; i++) {
                        if (Protocol_toStr(m->protocols[i], &protocol) == 0) {
                            StarRec_PAL_strncat(buf, protocol, 0x1ff - StarRec_PAL_strlen(buf));
                            if (i < m->numProtocols - 1)
                                StarRec_PAL_strncat(buf, str_arrow, 0x1ff - StarRec_PAL_strlen(buf));
                        }
                    }
                    CDispatcher_SendInfo2Router(m->owner, buf);
                }
                state = 2;
                if (GCFStrArray_Init(&pEvents) != 0) {
                    state = 0;
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_initEventsFailed);
                }
                break;
            case 2:
                if (GCFStrArray_Add(pEvents, str_PHONE_EV_PHONEBOOK_ENTRY) != 0) {
                    state = 0;
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_addEntryFailed);
                } else if (GCFStrArray_Add(pEvents, str_PHONE_EV_SIMSTATE) != 0) {
                    state = 0;
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_addSimStateFailed);
                } else if (GCFStrArray_Add(pEvents, str_PHONE_EV_LOCKSTATE) != 0) {
                    state = 0;
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_addLockStateFailed);
                } else if (GCFStrArray_Add(pEvents, str_PHONE_EV_CALLLIST) != 0) {
                    state = 0;
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_addCallListFailed);
                } else if (GCFStrArray_Add(pEvents, str_PHONE_EV_SUPPSERVICE) != 0) {
                    state = 0;
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_addSuppServiceFailed);
                } else {
                    if (DD_PhoneRegisterEvents_Call(m, pAssignedDevice, pEvents) != 0) {
                        ret = 5;
                        state = 0;
                    } else
                        state = 3;
                }
                break;
            case 3:
                if (StarRec_PAL_strcmp(str_NAD, pService) == 0)
                    m->isNAD = 1;
                if (m->isNAD == 0)
                    state = 6;
                else if (StarRec_PAL_strlen(m->simServiceDevice) == 0) {
                    CDispatcher_SendInfo2Router(m->owner, msg_nadWithoutSim);
                    state = 5;
                } else if (GCFStrArray_RemoveAll(pEvents) != 0) {
                    state = 0;
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_removeAllFailed);
                } else if (GCFStrArray_Add(pEvents, str_SIMSERVICE_EV_CONNECTED) != 0) {
                    state = 0;
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_addConnectedFailed);
                } else if (GCFStrArray_Add(pEvents, str_SIMSERVICE_EV_DISCONNECTED) != 0) {
                    state = 0;
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_addDisconnectedFailed);
                } else if (GCFStrArray_Add(pEvents, str_SIMSERVICE_EV_ERROR) != 0) {
                    state = 0;
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_addErrorFailed);
                } else {
                    if (DD_PhoneSimServiceRegisterEvents_Call(m, pEvents) != 0) {
                        ret = 5;
                        state = 0;
                    } else
                        state = 5;
                }
                break;
            case 6:
                if (DD_DmlMgrGetDeviceProperties_Call(m, pAddress, pService, &m->deviceProperties) != 0) {
                    ret = 5;
                    state = 0;
                } else
                    state = 5;
                break;
            case 5:
                if (DD_PhoneGetLockStateV2_Call(m, pAssignedDevice, &lockState) == 0) {
                    if (sDeviceData_CheckAvailability(m, m->btAvailable, m->devAvailable, m->simReady,
                            lockState == 1) != 1)
                        CDispatcher_SendError2Router(m->owner, msg_checkAvailFailed);
                    state = 4;
                } else {
                    ret = 5;
                    state = 0;
                }
                break;
            case 4:
                if (DD_PhoneGetSimStateV2_Call(m, pAssignedDevice, &simState) == 0) {
                    if (simState == 3) {
                        if (sDeviceData_CheckAvailability(m, m->btAvailable, m->devAvailable, 1, m->lockState)
                            != 1)
                            CDispatcher_SendError2Router(m->owner, msg_checkAvailFailed);
                    }
                    state = 7;
                } else {
                    ret = 5;
                    state = 0;
                }
                break;
            case 7:
                if (DeviceData_SetControlMode(m, 2) != 1) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_setOpenFailed);
                }
                state = 0;
                break;
            default:
                state = 0;
                break;
            }
        } while (state != 0);
    }
    if (pEvents != 0)
        GCFStrArray_DeInit(&pEvents);
    return ret;
}

void DD_GcfMsgMgr_Call_OpenCB(void *arg, int status)
{
    struct DD_openCtx *ctx = arg;
    const char *result = str_systemError;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_version);
            if (DdResult_toStr(sDeviceData_Open(ctx->m, ctx->assignedDevice, ctx->address, ctx->service),
                    &result) == 1)
                CDispatcher_SendError2Router(ctx->m->owner, msg_resultStringFailed);
            if (DeviceData_Common_SysCallResp(ctx->m, ctx->req, id_result, result) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sysCallRespFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (DeviceData_Common_SysCallResp(ctx->m, ctx->req, id_result, str_aborted) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sysCallRespFailed);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    StarRec_PAL_MemFree(ctx);
}
