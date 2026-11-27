/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    char pad4[8];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct MediaPlayer_update {
    struct MediaPlayer *m;
    void *resp;
    int stream;
    int rc;
    char device[128];
    int codec;
    int output;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int MPlayer_MediaCoding_fromStr(const char *s, int *out) __asm__("FUN_081fd2e8");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
int GCFMsgMgr_InsertSysCall(struct gcfMsgMgr *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int MediaPlayer_Common_SysCallResp(struct MediaPlayer *m, void *resp, const char *name, const char *value) __asm__("FUN_081fd524");
void sMediaPlayer_UpdateDone(void) __asm__("FUN_0822e53c");

extern const char str_parameterError[] __asm__("s_0838bdc0");
extern const char str_systemError[] __asm__("s_0838bfdc");
extern const char str_result[] __asm__("s_0838c17c");
extern const char msg_noCall[] __asm__("s_0838c1dc");
extern const char msg_badType[] __asm__("s_0838c224");
extern const char msg_respFailed[] __asm__("s_0838c25c");
extern const char str_streamHandle[] __asm__("s_0838beb0");
extern const char msg_streamHandle[] __asm__("s_0838c2b0");
extern const char str_rcHandle[] __asm__("s_0838bf1c");
extern const char msg_rcHandle[] __asm__("s_0838c30c");
extern const char str_device[] __asm__("s_0838bf80");
extern const char msg_device[] __asm__("s_0838c364");
extern const char msg_mallocFailed[] __asm__("s_0838c3b8");
extern const char str_codecType[] __asm__("s_0838c034");
extern const char msg_codecType[] __asm__("s_0838c3f8");
extern const char str_output[] __asm__("s_0838c098");
extern const char msg_output[] __asm__("s_0838c450");
extern const char msg_outputId[] __asm__("s_0838c4a8");
extern const char msg_insertFailed[] __asm__("s_0838c4f4");
extern const char msg_sendFailed[] __asm__("s_0838c538");

int sMediaPlayer_Update_SysCallCB(struct MediaPlayer *m, int *call) __asm__("FUN_081fd7f4");

int sMediaPlayer_Update_SysCallCB(struct MediaPlayer *m, int *call)
{
    int ret = 0;
    const char *result = str_parameterError;
    struct MediaPlayer_update *sc = 0;
    void *resp = 0;
    int *stream = 0;
    int *rc = 0;
    int *codec = 0;
    const char *device = 0;
    const char *outputStr = 0;
    int output;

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
        if (GCFStruct_GetInteger(call, str_streamHandle, &stream) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_streamHandle);
        }
        if (GCFStruct_GetInteger(call, str_rcHandle, &rc) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_rcHandle);
        }
        if (GCFStruct_GetString(call, str_device, &device) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_device);
        } else {
            sc = internStarRec_PAL_malloc(sizeof(*sc));
            if (sc == 0) {
                result = str_systemError;
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
            }
        }
        if (GCFStruct_GetInteger(call, str_codecType, &codec) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_codecType);
        }
        if (GCFStruct_GetIdentifier(call, str_output, &outputStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_output);
        } else if (MPlayer_MediaCoding_fromStr(outputStr, &output) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_outputId);
        } else {
            StarRec_PAL_memset(sc, 0, sizeof(*sc));
            sc->rc = *rc;
            sc->m = m;
            sc->stream = *stream;
            sc->codec = *codec;
            sc->output = output;
            StarRec_PAL_strncpy(sc->device, device, sizeof(sc->device) - 1);
            sc->resp = resp;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, sMediaPlayer_UpdateDone) != 0) {
                internStarRec_PAL_free(sc);
                result = str_systemError;
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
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
