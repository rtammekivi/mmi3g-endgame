/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad4[8];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct VCard_acceptCall {
    struct VCard *m;
    void *resp;
    int accept;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int VcardRecvAccept_fromStr(const char *s, int *out) __asm__("FUN_0804fe44");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int VCard_Common_SysCallResp(struct VCard *m, void *resp, const char *name, const char *value) __asm__("FUN_08050128");
void VCard_GcfMsgMgr_Call_RecvAcceptCB(void) __asm__("FUN_0804e000");

extern const char str_paramError[] __asm__("s_0824806c");
extern const char msg_noCall[] __asm__("s_08248bc0");
extern const char msg_badType[] __asm__("s_08248c04");
extern const char msg_respFailed[] __asm__("s_08248c3c");
extern const char str_accept[] __asm__("s_08248c90");
extern const char msg_getFailed[] __asm__("s_08248c98");
extern const char str_systemError[] __asm__("s_082481f0");
extern const char msg_mallocFailed[] __asm__("s_08248cdc");
extern const char msg_insertFailed[] __asm__("s_08248d18");
extern const char str_result[] __asm__("s_08248298");
extern const char msg_sendFailed[] __asm__("s_08248d5c");

int sVCard_RecvAccept_SysCallCB(struct VCard *m, int *call) __asm__("FUN_080508a0");

int sVCard_RecvAccept_SysCallCB(struct VCard *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *result = str_paramError;
    const char *str = 0;
    int accept = 0;
    struct VCard_acceptCall *sc;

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
        if (GCFStruct_GetIdentifier(call, str_accept, &str) != 0 || VcardRecvAccept_fromStr(str, &accept) == 1) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getFailed);
        } else {
            sc = internStarRec_PAL_malloc(sizeof(*sc));
            if (sc == 0) {
                result = str_systemError;
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
            } else {
                StarRec_PAL_memset(sc, 0, sizeof(*sc));
                sc->resp = resp;
                sc->m = m;
                sc->accept = accept;
                if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, VCard_GcfMsgMgr_Call_RecvAcceptCB) != 0) {
                    internStarRec_PAL_free(sc);
                    result = str_systemError;
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_insertFailed);
                }
            }
        }
        if (ret == 1) {
            if (VCard_Common_SysCallResp(m, resp, str_result, result) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
