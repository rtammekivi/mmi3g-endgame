/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    char pad4[8];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct MediaPlayer_sendCmd {
    struct MediaPlayer *m;
    void *resp;
    int cmd;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int MediaPlayer_MediaPlayerCommandID(const char *s, int *out) __asm__("FUN_081fd1c8");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(struct gcfMsgMgr *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int MediaPlayer_Common_SysCallResp(struct MediaPlayer *m, void *resp, const char *name, const char *value) __asm__("FUN_081fd524");
void sMediaPlayer_SendCommandDone(void) __asm__("FUN_0822eae0");

extern const char str_parameterError[] __asm__("s_0838bdc0");
extern const char str_systemError[] __asm__("s_0838bfdc");
extern const char str_result[] __asm__("s_0838c17c");
extern const char msg_noCall[] __asm__("s_0838c590");
extern const char msg_badType[] __asm__("s_0838c5dc");
extern const char msg_respFailed[] __asm__("s_0838c618");
extern const char str_mediaCommand[] __asm__("s_0838c674");
extern const char msg_getCommand[] __asm__("s_0838c684");
extern const char msg_commandId[] __asm__("s_0838c6e8");
extern const char msg_mallocFailed[] __asm__("s_0838c738");
extern const char msg_insertFailed[] __asm__("s_0838c77c");
extern const char msg_sendFailed[] __asm__("s_0838c7c4");

int sMediaPlayer_SendCommand_SysCallCB(struct MediaPlayer *m, int *call) __asm__("FUN_081fda28");

int sMediaPlayer_SendCommand_SysCallCB(struct MediaPlayer *m, int *call)
{
    int ret = 0;
    const char *result = str_parameterError;
    void *resp = 0;
    const char *cmdStr = 0;
    int cmd = 0;
    struct MediaPlayer_sendCmd *sc;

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
        if (GCFStruct_GetIdentifier(call, str_mediaCommand, &cmdStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getCommand);
        } else if (MediaPlayer_MediaPlayerCommandID(cmdStr, &cmd) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_commandId);
        } else {
            sc = internStarRec_PAL_malloc(sizeof(*sc));
            if (sc == 0) {
                result = str_systemError;
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
            } else {
                StarRec_PAL_memset(sc, 0, sizeof(*sc));
                sc->cmd = cmd;
                sc->m = m;
                sc->resp = resp;
                if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, sMediaPlayer_SendCommandDone) != 0) {
                    internStarRec_PAL_free(sc);
                    result = str_systemError;
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_insertFailed);
                }
            }
        }
        if (ret == 1) {
            if (MediaPlayer_Common_SysCallResp(m, resp, str_result, result) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
