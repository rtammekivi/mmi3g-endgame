/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad004[0x68 - 0x004];
    char address[0x80 - 0x68];
    int isNad;
    char pad084[0xc4 - 0x084];
    char assignedPhone[0x104 - 0x0c4];
    int simReady;
    int phoneAvail;
    int avail;
    int btAvail;
    char pad114[0x170 - 0x114];
    char imei[0x20];
    char simId[0x20];
    char imsi[0x20];
    int storage;
};

struct SMS_openCtx {
    struct SMS *m;
    void *req;
    char assignedPhone[64];
    char address[18];
    char service[1];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08047040");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int SMS_GetControlMode(struct SMS *m) __asm__("FUN_080918e8");
int SMS_SetControlMode(struct SMS *m, int mode) __asm__("FUN_08091c18");
int sSMS_CheckAvailability(struct SMS *m, int btAvail, int simReady, int phoneAvail) __asm__("FUN_0809298c");
int SMS_PhoneRegisterEvents_Call(struct SMS *m, const char *device, const char **events, int count)
    __asm__("FUN_08095b08");
int SMS_PhoneGetSimState_Call(struct SMS *m, const char *device, int *pSimState) __asm__("FUN_08095d7c");
int SMS_PhoneGetLockState_Call(struct SMS *m, const char *device, int *pLockState) __asm__("FUN_08095f30");
int SmsResult_toStr(int result, const char **out) __asm__("FUN_080979d8");
int SMS_Common_SysCallResp(struct SMS *m, void *req, const char *ident, const char *value) __asm__("FUN_08097df0");

extern const char str_systemError[] __asm__("s_082a73f0");
extern const char id_result[] __asm__("s_082a7454");
extern const char str_aborted[] __asm__("s_082a74ac");
extern const char msg_version[] __asm__("s_082a8420");
extern const char *const open_events[6] __asm__("d_082a84ec");
extern const char msg_badAssignedPhone[] __asm__("s_082a8504");
extern const char msg_badAddress[] __asm__("s_082a8538");
extern const char msg_badService[] __asm__("s_082a8564");
extern const char msg_notIdle[] __asm__("s_082a8590");
extern const char str_NAD[] __asm__("s_082a85c8");
extern const char msg_availFailed[] __asm__("s_082a85cc");
extern const char msg_setOpenFailed[] __asm__("s_082a8608");
extern const char msg_resultStringFailed[] __asm__("s_082a863c");
extern const char msg_sysCallRespFailed[] __asm__("s_082a8688");
extern const char msg_aborted[] __asm__("s_082a86d4");
extern const char msg_discarded[] __asm__("s_082a8714");

void SMS_GcfMsgMgr_Call_OpenCB(void *arg, int status) __asm__("FUN_08092c28");

static int sSMS_Open(struct SMS *const m, const char *pAssignedPhone, const char *pAddress, const char *pService)
{
    int simState = 0;
    int lockState = 0;
    const char *events[6];
    int ret = 1;
    int state = 1;

    StarRec_PAL_memcpy(events, open_events, sizeof(events));
    if (m == 0)
        ret = 5;
    else if (pAssignedPhone == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_badAssignedPhone);
    } else if (pAddress == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_badAddress);
    } else if (pService == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_badService);
    } else {
        do {
            if (SMS_GetControlMode(m) != 0) {
                state = 0;
                ret = 3;
                CDispatcher_SendError2Router(m->owner, msg_notIdle);
            }
            switch (state) {
            case 1:
                StarRec_PAL_memset(m->imei, 0, sizeof(m->imei));
                StarRec_PAL_memset(m->imsi, 0, sizeof(m->imsi));
                StarRec_PAL_memset(m->simId, 0, sizeof(m->simId));
                StarRec_PAL_strcpy(m->assignedPhone, pAssignedPhone);
                StarRec_PAL_strcpy(m->address, pAddress);
                m->simReady = 0;
                m->phoneAvail = 0;
                m->avail = 3;
                m->storage = 0;
                m->isNad = StarRec_PAL_strcmp(str_NAD, pService) == 0;
                state = 2;
                break;
            case 2:
                state = 4;
                if (SMS_PhoneRegisterEvents_Call(m, pAssignedPhone, events, 6) != 0) {
                    ret = 5;
                    state = 0;
                }
                break;
            case 4:
                if (SMS_PhoneGetLockState_Call(m, pAssignedPhone, &lockState) != 0) {
                    ret = 5;
                    state = 0;
                } else {
                    if (sSMS_CheckAvailability(m, m->btAvail, m->simReady, lockState == 1) != 1)
                        CDispatcher_SendError2Router(m->owner, msg_availFailed);
                    state = 3;
                }
                break;
            case 3:
                if (SMS_PhoneGetSimState_Call(m, pAssignedPhone, &simState) == 0) {
                    if (simState == 3 && sSMS_CheckAvailability(m, m->btAvail, 1, m->phoneAvail) != 1)
                        CDispatcher_SendError2Router(m->owner, msg_availFailed);
                    state = 5;
                } else {
                    ret = 5;
                    state = 0;
                }
                break;
            case 5:
                if (SMS_SetControlMode(m, 2) != 1) {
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
    return ret;
}

void SMS_GcfMsgMgr_Call_OpenCB(void *arg, int status)
{
    struct SMS_openCtx *ctx = arg;
    const char *result = str_systemError;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_version);
            if (SmsResult_toStr(sSMS_Open(ctx->m, ctx->assignedPhone, ctx->address, ctx->service), &result) == 1)
                CDispatcher_SendError2Router(ctx->m->owner, msg_resultStringFailed);
            if (SMS_Common_SysCallResp(ctx->m, ctx->req, id_result, result) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sysCallRespFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (SMS_Common_SysCallResp(ctx->m, ctx->req, id_result, str_aborted) != 0)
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
