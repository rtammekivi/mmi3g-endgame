/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad04[0x18 - 0x04];
    char sysCallHdr[0xfc - 0x18];
    char pad0fc[0x24];
    int pushPending;
    char pad124[4];
    int pushRequest;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int SysCallMgr_CreateAbrtHeader(void *hdr, const char *name, int request, void **out) __asm__("FUN_08046f98");
int VCard_Common_SysCallResp(struct VCard *m, void *resp, const char *name, const char *value) __asm__("FUN_08050128");

extern const char msg_noCall[] __asm__("s_082498ec");
extern const char msg_badType[] __asm__("s_08249930");
extern const char msg_respFailed[] __asm__("s_08249964");
extern const char str_notAllowed[] __asm__("s_082499b8");
extern const char str_push[] __asm__("s_082499d4");
extern const char str_systemError[] __asm__("s_082481f0");
extern const char msg_abrtFailed[] __asm__("s_082499e8");
extern const char str_ok[] __asm__("s_08248b5c");
extern const char msg_sendFailed[] __asm__("s_08249a3c");
extern const char str_result[] __asm__("s_08248298");
extern const char msg_sysCallRespFailed[] __asm__("s_08249a80");

int sVCard_SendAbort_SysCallCB(void *arg, int *call) __asm__("FUN_080510c4");

int sVCard_SendAbort_SysCallCB(void *arg, int *call)
{
    struct VCard *m = arg;
    int ret = 0;
    void *resp = 0;
    void *abrt;
    const char *result;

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
        result = str_notAllowed;
        if (m->pushPending != 0) {
            abrt = 0;
            if (SysCallMgr_CreateAbrtHeader(m->sysCallHdr, str_push, m->pushRequest, &abrt) != 0) {
                ret = 1;
                result = str_systemError;
                CDispatcher_SendError2Router(m->owner, msg_abrtFailed);
            } else if (CDispatcher_SendGCFStruct2Router(m->owner, abrt) != 0) {
                ret = 1;
                result = str_systemError;
                GCFStruct_FreeGCFStruct(abrt);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                result = str_ok;
        }
        if (VCard_Common_SysCallResp(m, resp, str_result, result) == 1) {
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(m->owner, msg_sysCallRespFailed);
        } else
            ret = 0;
    }
    return ret;
}
