/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    char pad4[8];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct MediaPlayer_sysCall {
    struct MediaPlayer *m;
    void *resp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int MediaPlayer_Common_SysCallResp(struct MediaPlayer *m, void *resp, const char *name, const char *value) __asm__("FUN_081fd524");
void sMediaPlayer_CloseDone(void) __asm__("FUN_0822e7d0");

extern const char msg_noCall[] __asm__("s_0838c824");
extern const char msg_badType[] __asm__("s_0838c868");
extern const char msg_respFailed[] __asm__("s_0838c8a0");
extern const char msg_mallocFailed[] __asm__("s_0838c8f4");
extern const char msg_insertFailed[] __asm__("s_0838c934");
extern const char str_result[] __asm__("s_0838c17c");
extern const char str_systemError[] __asm__("s_0838bfdc");
extern const char msg_sendFailed[] __asm__("s_0838c984");

int sMediaPlayer_Close_SysCallCB(struct MediaPlayer *m, void *call) __asm__("FUN_081fdb94");

int sMediaPlayer_Close_SysCallCB(struct MediaPlayer *m, void *call)
{
    int ret = 0;
    void *resp = 0;
    struct MediaPlayer_sysCall *sc;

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
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, ((int *)call)[2], sc, sMediaPlayer_CloseDone) != 0) {
                internStarRec_PAL_free(sc);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1) {
            if (MediaPlayer_Common_SysCallResp(m, resp, str_result, str_systemError) == 1) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}


