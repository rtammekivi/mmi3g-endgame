/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DmlMgr {
    void *owner;
    char pad04[0x14 - 0x04];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct DmlMgr_serviceCall {
    struct DmlMgr *m;
    void *resp;
    char address[18];
    char service[16];
    char syscall[64];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int DmlMgr_Common_SysCallResp(struct DmlMgr *m, void *resp, const char *name, const char *value) __asm__("FUN_0804bb1c");
void DmlMgr_GcfMsgMgr_Call_RegisterDmlServiceCB(void) __asm__("FUN_0804a364");

extern const char msg_noCall[] __asm__("s_08240e3c");
extern const char msg_badType[] __asm__("s_08240e88");
extern const char key_address[] __asm__("s_08240ec8");
extern const char msg_address[] __asm__("s_08240ed0");
extern const char msg_tooLong[] __asm__("s_08240f30");
extern const char key_service[] __asm__("s_08240f74");
extern const char msg_service[] __asm__("s_08240f7c");
extern const char msg_serviceLong[] __asm__("s_08240fdc");
extern const char key_syscall[] __asm__("s_0824101c");
extern const char msg_syscall[] __asm__("s_08241024");
extern const char msg_syscallLong[] __asm__("s_08241084");
extern const char msg_respFailed[] __asm__("s_082410cc");
extern const char msg_mallocFailed[] __asm__("s_08241128");
extern const char msg_insertFailed[] __asm__("s_0824117c");
extern const char str_result[] __asm__("s_082411c8");
extern const char str_error[] __asm__("s_082411d0");
extern const char msg_sendFailed[] __asm__("s_082411e0");

int sDmlMgr_RegisterDmlService_SysCallCB(struct DmlMgr *m, int *call) __asm__("FUN_0804bbb8");

int sDmlMgr_RegisterDmlService_SysCallCB(struct DmlMgr *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *address = 0;
    const char *service = 0;
    const char *syscall = 0;
    struct DmlMgr_serviceCall *sc;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (call[0] != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_GetString(call, key_address, &address) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_address);
    } else if (StarRec_PAL_strlen(address) > 17) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_tooLong);
    } else if (GCFStruct_GetString(call, key_service, &service) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_service);
    } else if (StarRec_PAL_strlen(service) > 15) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_serviceLong);
    } else if (GCFStruct_GetString(call, key_syscall, &syscall) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_syscall);
    } else if (StarRec_PAL_strlen(syscall) > 63) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_syscallLong);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        sc = internStarRec_PAL_malloc(sizeof(*sc));
        if (sc == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            sc->m = m;
            StarRec_PAL_strcpy(sc->address, address);
            StarRec_PAL_strcpy(sc->service, service);
            StarRec_PAL_strcpy(sc->syscall, syscall);
            sc->resp = resp;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, DmlMgr_GcfMsgMgr_Call_RegisterDmlServiceCB) != 0) {
                internStarRec_PAL_free(sc);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret != 0) {
            if (DmlMgr_Common_SysCallResp(m, resp, str_result, str_error) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
