/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaRm {
    void *owner;
    char pad4[0x260 - 4];
    int duration;
    int position;
    int valid;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void a2dp_dbg_conn(const char *tag, int a, int b, int c);
int a2dp_track_flush(int duration, int position, int *ref);
int MediaRm_ResMgr_StatusChange(struct MediaRm *m, int status) __asm__("FUN_081ffd38");

extern const char msg_noEvnt[] __asm__("s_0838f2fc");
extern const char msg_statusFailed[] __asm__("s_0838f344");

int sMediaRm_EvntMediaTrackChange(struct MediaRm *m, void *ev) __asm__("FUN_082004dc");

int sMediaRm_EvntMediaTrackChange(struct MediaRm *m, void *ev)
{
    int ret = 0;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else {
        int ref;
        int flush = a2dp_track_flush(m->duration, m->position, &ref);
        m->valid = 0;
        a2dp_dbg_conn("trackchg", ref, m->duration, flush);
        if (MediaRm_ResMgr_StatusChange(m, flush ? 16 | 256 : 16) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_statusFailed);
        }
    }
    return ret;
}
