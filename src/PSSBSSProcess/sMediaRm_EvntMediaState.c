/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaRm {
    void *owner;
    char pad4[8];
    void *gcfMsgMgr;
};

struct MediaRm_mediaState {
    struct MediaRm *m;
    int status;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int MediaRm_MediaPlayerStateID(const char *s, int *out) __asm__("FUN_082310a4");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void sMediaRm_MediaStateEvent(void) __asm__("FUN_08230120");

extern const char msg_noEvnt[] __asm__("s_0838ef94");
extern const char str_mediaState[] __asm__("s_0838efd4");
extern const char msg_mediaState[] __asm__("s_0838efe0");
extern const char msg_statusId[] __asm__("s_0838f038");
extern const char msg_mallocFailed[] __asm__("s_0838f078");
extern const char msg_insertFailed[] __asm__("s_0838f0b0");

int sMediaRm_EvntMediaState(struct MediaRm *m, void *ev) __asm__("FUN_082002a4");

int sMediaRm_EvntMediaState(struct MediaRm *m, void *ev)
{
    int ret = 0;
    const char *stateStr = 0;
    int status = 0;
    struct MediaRm_mediaState *ps;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (GCFStruct_GetIdentifier(ev, str_mediaState, &stateStr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_mediaState);
    } else if (MediaRm_MediaPlayerStateID(stateStr, &status) != 0) {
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
            if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, ps, sMediaRm_MediaStateEvent) != 0) {
                internStarRec_PAL_free(ps);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
    }
    return ret;
}
