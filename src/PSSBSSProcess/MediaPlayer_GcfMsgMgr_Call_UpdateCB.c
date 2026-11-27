/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
};

struct MediaPlayer_callCtx {
    struct MediaPlayer *mp;
    void *req;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int MediaPlayer_MediaPlayerResultString(int result, const char **out) __asm__("FUN_081fd190");
int MediaPlayer_Common_SysCallResp(struct MediaPlayer *mp, void *req, const char *ident, const char *value) __asm__("FUN_081fd524");
int sMediaPlayer_Open(struct MediaPlayer *mp, struct MediaPlayer_callCtx *ctx, int update) __asm__("FUN_0822e36c");
void MediaPlayer_GcfMsgMgr_Call_UpdateCB(void *arg, int status) __asm__("FUN_0822e53c");
void MediaPlayer_GcfMsgMgr_Call_OpenCB(void *arg, int status) __asm__("FUN_0822e624");

extern const char str_systemError[] __asm__("s_08398150");
extern const char id_result[] __asm__("s_083981d0");
extern const char str_aborted[] __asm__("s_08398238");
extern const char msg_discarded[] __asm__("s_083982a4");
extern const char msg_updateResultStringFailed[] __asm__("s_0839816c");
extern const char msg_updateSysCallRespFailed[] __asm__("s_083981d8");
extern const char msg_updateAborted[] __asm__("s_08398250");
extern const char msg_openResultStringFailed[] __asm__("s_083982f4");
extern const char msg_openSysCallRespFailed[] __asm__("s_08398358");
extern const char msg_openAborted[] __asm__("s_083983b4");

void MediaPlayer_GcfMsgMgr_Call_UpdateCB(void *arg, int status)
{
    struct MediaPlayer_callCtx *ctx = arg;
    const char *result = str_systemError;

    if (ctx == 0)
        return;
    if (ctx->mp != 0) {
        if (status == 1) {
            if (MediaPlayer_MediaPlayerResultString(sMediaPlayer_Open(ctx->mp, ctx, 1), &result) == 1)
                CDispatcher_SendError2Router(ctx->mp->owner, msg_updateResultStringFailed);
            if (MediaPlayer_Common_SysCallResp(ctx->mp, ctx->req, id_result, result) != 0)
                CDispatcher_SendError2Router(ctx->mp->owner, msg_updateSysCallRespFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (MediaPlayer_Common_SysCallResp(ctx->mp, ctx->req, id_result, str_aborted) != 0)
                CDispatcher_SendError2Router(ctx->mp->owner, msg_updateSysCallRespFailed);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->mp->owner, msg_updateAborted);
        } else
            CDispatcher_SendInfo2Router(ctx->mp->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    internStarRec_PAL_free(ctx);
}

void MediaPlayer_GcfMsgMgr_Call_OpenCB(void *arg, int status)
{
    struct MediaPlayer_callCtx *ctx = arg;
    const char *result = str_systemError;

    if (ctx == 0)
        return;
    if (ctx->mp != 0) {
        if (status == 1) {
            if (MediaPlayer_MediaPlayerResultString(sMediaPlayer_Open(ctx->mp, ctx, 0), &result) == 1)
                CDispatcher_SendError2Router(ctx->mp->owner, msg_openResultStringFailed);
            if (MediaPlayer_Common_SysCallResp(ctx->mp, ctx->req, id_result, result) != 0)
                CDispatcher_SendError2Router(ctx->mp->owner, msg_openSysCallRespFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (MediaPlayer_Common_SysCallResp(ctx->mp, ctx->req, id_result, str_aborted) != 0)
                CDispatcher_SendError2Router(ctx->mp->owner, msg_openSysCallRespFailed);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->mp->owner, msg_openAborted);
        } else
            CDispatcher_SendInfo2Router(ctx->mp->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    internStarRec_PAL_free(ctx);
}
