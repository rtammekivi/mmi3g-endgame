/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
    char pad4[8];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct DeviceData_sysCall {
    struct DeviceData *m;
    void *resp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int DeviceData_Common_SysCallResp(struct DeviceData *m, void *resp, const char *name, const char *value) __asm__("FUN_0808a3b8");
int DeviceData_GetControlMode(struct DeviceData *m) __asm__("FUN_0807ba30");
int DeviceData_SetControlMode(struct DeviceData *m, int mode) __asm__("FUN_0807ba70");
void DD_GcfMsgMgr_Call_CloseCB(void) __asm__("FUN_0807babc");

extern const char str_systemError[] __asm__("s_0829bce8");
extern const char msg_noCall[] __asm__("s_0829bdf8");
extern const char msg_badType[] __asm__("s_0829be3c");
extern const char msg_respFailed[] __asm__("s_0829be74");
extern const char str_notAllowed[] __asm__("s_0829bec8");
extern const char msg_notOpen[] __asm__("s_0829bee0");
extern const char msg_mallocFailed[] __asm__("s_0829bf20");
extern const char msg_setModeFailed[] __asm__("s_0829bf6c");
extern const char msg_insertFailed[] __asm__("s_0829bfc0");
extern const char str_result[] __asm__("s_0829bd9c");
extern const char msg_sendFailed[] __asm__("s_0829c010");

int sDeviceData_Close_SysCallCB(struct DeviceData *m, int *call) __asm__("FUN_0808a64c");

int sDeviceData_Close_SysCallCB(struct DeviceData *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *result = str_systemError;
    struct DeviceData_sysCall *sc;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (call[0] != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        if (DeviceData_GetControlMode(m) != 2) {
            ret = 1;
            result = str_notAllowed;
            CDispatcher_SendError2Router(m->owner, msg_notOpen);
        } else if ((sc = internStarRec_PAL_malloc(sizeof(*sc))) == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            StarRec_PAL_memset(sc, 0, sizeof(*sc));
            sc->m = m;
            sc->resp = resp;
            if (DeviceData_SetControlMode(m, 1) != 1) {
                internStarRec_PAL_free(sc);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_setModeFailed);
            } else if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, DD_GcfMsgMgr_Call_CloseCB) != 0) {
                internStarRec_PAL_free(sc);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1) {
            if (DeviceData_Common_SysCallResp(m, resp, str_result, result) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
