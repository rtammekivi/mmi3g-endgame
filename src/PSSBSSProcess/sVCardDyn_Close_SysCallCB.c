/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDyn {
    void *owner;
    char pad4[8];
    struct gcfMsgMgr *gcfMsgMgr;
    char pad10[24];
    unsigned int flags;
};

struct VCardDyn_sysCall {
    struct VCardDyn *m;
    void *resp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int VCardDyn_Common_SysCallResp(struct VCardDyn *m, void *resp, const char *name, const char *value) __asm__("FUN_080a0cc8");
void sVCardDyn_Close(void) __asm__("FUN_0809dae0");

extern const char msg_noCall[] __asm__("s_082bd42c");
extern const char msg_badType[] __asm__("s_082bd470");
extern const char msg_respFailed[] __asm__("s_082bd4a4");
extern const char msg_mallocFailed[] __asm__("s_082bd4f4");
extern const char msg_insertFailed[] __asm__("s_082bd53c");
extern const char str_result[] __asm__("s_082bd3d4");
extern const char str_error[] __asm__("s_082bd324");
extern const char msg_sendFailed[] __asm__("s_082bd58c");

int sVCardDyn_Close_SysCallCB(struct VCardDyn *m, int *call) __asm__("FUN_080a0ef0");

int sVCardDyn_Close_SysCallCB(struct VCardDyn *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    struct VCardDyn_sysCall *sc;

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
        sc = internStarRec_PAL_malloc(sizeof(*sc));
        if (sc == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            StarRec_PAL_memset(sc, 0, sizeof(*sc));
            sc->m = m;
            sc->resp = resp;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, sVCardDyn_Close) != 0) {
                internStarRec_PAL_free(sc);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            } else if ((m->flags & 0x1800) == 0)
                m->flags |= 0x2010;
        }
        if (ret == 1) {
            if (VCardDyn_Common_SysCallResp(m, resp, str_result, str_error) == 1) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
