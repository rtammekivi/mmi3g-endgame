/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaCtrl {
    void *owner;
    char pad4[0x1c - 4];
    void *gcfMsgMgr;
};

struct MediaCtrl_sysCall {
    struct MediaCtrl *m;
    void *resp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int MediaCtrl_SendGCFResp(struct MediaCtrl *m, void *resp, const char *name, const char *value) __asm__("FUN_081fbbc4");
void sMCtrl_GetMediaPlayersDone(void) __asm__("FUN_0822a2e0");

extern const char msg_noCall[] __asm__("s_08388d80");
extern const char msg_badType[] __asm__("s_08388dd0");
extern const char msg_respFailed[] __asm__("s_08388e10");
extern const char msg_mallocFailed[] __asm__("s_08388e6c");
extern const char msg_insertFailed[] __asm__("s_08388ec0");
extern const char str_result[] __asm__("s_08388f0c");
extern const char str_mediaCtrlError[] __asm__("s_08388f14");
extern const char msg_sendFailed[] __asm__("s_08388f28");

int sMCtrl_SysCallGetMediaPlayersCallback(struct MediaCtrl *m, int *call) __asm__("FUN_081fbc60");

int sMCtrl_SysCallGetMediaPlayersCallback(struct MediaCtrl *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    struct MediaCtrl_sysCall *sc;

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
        sc = internStarRec_PAL_malloc(8);
        if (sc == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            sc->m = m;
            sc->resp = resp;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, sMCtrl_GetMediaPlayersDone) != 0) {
                internStarRec_PAL_free(sc);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret != 0 && MediaCtrl_SendGCFResp(m, resp, str_result, str_mediaCtrlError) != 0) {
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
    }
    return ret;
}
