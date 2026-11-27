/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad4[8];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct VCard_sysCall {
    struct VCard *m;
    void *resp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int VCard_Common_SysCallResp(struct VCard *m, void *resp, const char *name, const char *value) __asm__("FUN_08050128");
void sVCard_CloseDone(void) __asm__("FUN_0804d14c");

extern const char msg_noCall[] __asm__("s_082482ec");
extern const char msg_badType[] __asm__("s_0824832c");
extern const char msg_respFailed[] __asm__("s_0824835c");
extern const char msg_mallocFailed[] __asm__("s_082483a8");
extern const char msg_insertFailed[] __asm__("s_082483e0");
extern const char str_result[] __asm__("s_08248298");
extern const char str_systemError[] __asm__("s_082481f0");
extern const char msg_sendFailed[] __asm__("s_08248428");

int sVCard_Close_SysCallCB(struct VCard *m, void *call) __asm__("FUN_08050350");

int sVCard_Close_SysCallCB(struct VCard *m, void *call)
{
    int ret = 0;
    void *resp = 0;
    struct VCard_sysCall *sc;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (*(int *)call != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        sc = internStarRec_PAL_malloc(sizeof(*sc));
        if (sc == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            StarRec_PAL_memset(sc, 0, sizeof(*sc));
            sc->m = m;
            sc->resp = resp;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, ((int *)call)[2], sc, sVCard_CloseDone) != 0) {
                StarRec_PAL_MemFree(sc);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1) {
            if (VCard_Common_SysCallResp(m, resp, str_result, str_systemError) == 1) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}


