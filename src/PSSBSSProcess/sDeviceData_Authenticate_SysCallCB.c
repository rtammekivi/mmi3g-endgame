/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
    char pad04[0x10 - 0x04];
    void *gcfMsgMgr;
};

struct DD_authenticateCall {
    struct DeviceData *m;
    void *resp;
    int service;
    char pin[128];
    char userid[128];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int Protocol_fromStr(const char *s, int *out) __asm__("FUN_08089cf8");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int DeviceData_Authenticate_SysCallResp(struct DeviceData *m, void *resp, int service, int result)
    __asm__("FUN_0808dc68");
void DD_GcfMsgMgr_Call_AuthenticateCB(void) __asm__("FUN_0807fa68");

extern const char msg_noCall[] __asm__("s_082a2274");
extern const char msg_badType[] __asm__("s_082a22c0");
extern const char msg_respFailed[] __asm__("s_082a22fc");
extern const char key_service[] __asm__("s_0829bc3c");
extern const char msg_service[] __asm__("s_082a2354");
extern const char msg_serviceType[] __asm__("s_082a23b4");
extern const char key_pin[] __asm__("d_082a2403+1");
extern const char msg_pin[] __asm__("s_082a2408");
extern const char key_userid[] __asm__("s_082a2460");
extern const char msg_userid[] __asm__("s_082a2468");
extern const char msg_tooLong[] __asm__("s_082a24c0");
extern const char msg_mallocFailed[] __asm__("s_082a2504");
extern const char msg_insertFailed[] __asm__("s_082a2558");
extern const char msg_sendFailed[] __asm__("s_082a25b0");

int sDeviceData_Authenticate_SysCallCB(struct DeviceData *m, int *call) __asm__("FUN_0808dd58");

int sDeviceData_Authenticate_SysCallCB(struct DeviceData *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    int result = 4;
    const char *serviceStr = 0;
    const char *pin = 0;
    const char *userid = 0;
    int service = 0;
    struct DD_authenticateCall *sc;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (*call != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        if (GCFStruct_GetIdentifier(call, key_service, &serviceStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_service);
        } else if (Protocol_fromStr(serviceStr, &service) == 1) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_serviceType);
        } else if (GCFStruct_GetString(call, key_pin, &pin) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_pin);
        } else if (StarRec_PAL_strlen(pin) > 127) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        } else if (GCFStruct_GetString(call, key_userid, &userid) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_userid);
        } else if (StarRec_PAL_strlen(userid) > 127) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_tooLong);
        } else if ((sc = internStarRec_PAL_calloc(1, sizeof(*sc))) == 0) {
            result = 5;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            sc->m = m;
            sc->resp = resp;
            sc->service = service;
            StarRec_PAL_strncpy(sc->pin, pin, 127);
            StarRec_PAL_strncpy(sc->userid, userid, 127);
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, DD_GcfMsgMgr_Call_AuthenticateCB) != 0) {
                internStarRec_PAL_free(sc);
                ret = 1;
                result = 5;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1) {
            if (DeviceData_Authenticate_SysCallResp(m, resp, 0, result) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
