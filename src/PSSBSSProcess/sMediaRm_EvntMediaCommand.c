/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaRm {
    void *owner;
    char pad4[8];
    void *gcfMsgMgr;
};

struct MediaRm_mediaCmd {
    struct MediaRm *m;
    int status;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int MediaRm_MediaPlayerCommandID(const char *s, int *out) __asm__("FUN_082310c0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void sMediaRm_MediaCommandEvent(void) __asm__("FUN_082301e0");

extern const char msg_noEvnt[] __asm__("s_0838f0ec");
extern const char str_command[] __asm__("s_0838f130");
extern const char msg_command[] __asm__("s_0838f138");
extern const char msg_statusId[] __asm__("s_0838f190");
extern const char msg_mallocFailed[] __asm__("s_0838f1d4");
extern const char msg_insertFailed[] __asm__("s_0838f210");

int sMediaRm_EvntMediaCommand(struct MediaRm *m, void *ev) __asm__("FUN_08200378");

int sMediaRm_EvntMediaCommand(struct MediaRm *m, void *ev)
{
    int ret = 0;
    const char *cmdStr = 0;
    int status = 2;
    struct MediaRm_mediaCmd *ps;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (GCFStruct_GetIdentifier(ev, str_command, &cmdStr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_command);
    } else if (MediaRm_MediaPlayerCommandID(cmdStr, &status) != 0) {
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
            if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, ps, sMediaRm_MediaCommandEvent) != 0) {
                internStarRec_PAL_free(ps);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
    }
    return ret;
}
