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
void a2dp_pos_restart(void);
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
        int end = m->duration > 0 && m->position >= 0 && m->duration - m->position <= 3000;
        m->valid = 0;
        a2dp_pos_restart();
        a2dp_dbg_conn("trackchg", m->position, m->duration, end);
        if (MediaRm_ResMgr_StatusChange(m, end ? 16 : 16 | 256) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_statusFailed);
        }
    }
    return ret;
}
