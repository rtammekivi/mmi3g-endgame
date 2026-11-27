/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[8];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct SMS_openCall {
    struct SMS *m;
    void *resp;
    char device[64];
    char address[18];
    char service[66];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
unsigned StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int SMS_Common_SysCallResp(struct SMS *m, void *resp, const char *name, const char *value) __asm__("FUN_08097df0");
void SMS_GcfMsgMgr_Call_OpenCB(void) __asm__("FUN_08092c28");

extern const char str_paramError[] __asm__("s_082aea54");
extern const char msg_noCall[] __asm__("s_082aedf0");
extern const char msg_badType[] __asm__("s_082aee2c");
extern const char msg_respFailed[] __asm__("s_082aee5c");
extern const char key_device[] __asm__("s_082aeea8");
extern const char msg_getDeviceFailed[] __asm__("s_082aeeb8");
extern const char key_address[] __asm__("s_082aef0c");
extern const char msg_getAddressFailed[] __asm__("s_082aef14");
extern const char msg_deviceTooLong[] __asm__("s_082aef60");
extern const char key_service[] __asm__("s_082aefa4");
extern const char msg_getServiceFailed[] __asm__("s_082aefac");
extern const char msg_serviceTooLong[] __asm__("s_082aeff8");
extern const char str_systemError[] __asm__("s_082aec5c");
extern const char msg_mallocFailed[] __asm__("s_082af040");
extern const char msg_insertFailed[] __asm__("s_082af074");
extern const char str_result[] __asm__("s_082aed98");
extern const char msg_sendFailed[] __asm__("s_082af0ac");

int sSMS_Open_SysCallCB(struct SMS *m, int *call) __asm__("FUN_08098080");

int sSMS_Open_SysCallCB(struct SMS *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *device = 0;
    const char *address = 0;
    const char *result = str_paramError;
    const char *service = 0;
    struct SMS_openCall *sc;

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
        if (GCFStruct_GetString(call, key_device, &device) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getDeviceFailed);
        } else if (StarRec_PAL_strlen(device) > 63) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deviceTooLong);
        } else if (GCFStruct_GetString(call, key_address, &address) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getAddressFailed);
        } else if (StarRec_PAL_strlen(address) > 17) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deviceTooLong);
        } else if (GCFStruct_GetString(call, key_service, &service) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getServiceFailed);
        } else if (StarRec_PAL_strlen(service) > 63) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_serviceTooLong);
        } else if ((sc = internStarRec_PAL_malloc(sizeof(*sc))) == 0) {
            result = str_systemError;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            StarRec_PAL_memset(sc, 0, sizeof(*sc));
            sc->m = m;
            sc->resp = resp;
            StarRec_PAL_strcpy(sc->device, device);
            StarRec_PAL_strcpy(sc->address, address);
            StarRec_PAL_strcpy(sc->service, service);
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, SMS_GcfMsgMgr_Call_OpenCB) != 0) {
                internStarRec_PAL_free(sc);
                result = str_systemError;
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1) {
            if (SMS_Common_SysCallResp(m, resp, str_result, result) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
