/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    char pad4[8];
    void *gcfMsgMgr;
};

struct MediaPlayer_playStatus {
    struct MediaPlayer *m;
    int pad4;
    int status;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int MPlayer_BssAvrcpMediaState_fromStr(const char *s, int *out) __asm__("FUN_081fd33c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void sMediaPlayer_AvrcpPlayStatusEvent(void) __asm__("FUN_0822e31c");

extern const char msg_noEvnt[] __asm__("s_0838d528");
extern const char str_playStatus[] __asm__("s_0838d578");
extern const char msg_playStatus[] __asm__("s_0838d584");
extern const char msg_statusId[] __asm__("s_0838d5ec");
extern const char msg_mallocFailed[] __asm__("s_0838d640");
extern const char msg_insertFailed[] __asm__("s_0838d688");

int sMediaPlayer_EvntAvrcpPlayStatusChanged(struct MediaPlayer *m, void *ev) __asm__("FUN_081fe1f4");

int sMediaPlayer_EvntAvrcpPlayStatusChanged(struct MediaPlayer *m, void *ev)
{
    int ret = 0;
    const char *statusStr = 0;
    int status = 0;
    struct MediaPlayer_playStatus *ps;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (GCFStruct_GetIdentifier(ev, str_playStatus, &statusStr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_playStatus);
    } else if (MPlayer_BssAvrcpMediaState_fromStr(statusStr, &status) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_statusId);
    } else {
        ps = internStarRec_PAL_malloc(sizeof(*ps));
        if (ps == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            ps->m = m;
            ps->status = status;
            if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, ps, sMediaPlayer_AvrcpPlayStatusEvent) != 0) {
                internStarRec_PAL_free(ps);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
    }
    return ret;
}
