/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaRm {
    void *owner;
    char pad4[0x22c - 4];
    void *dev;
    char pad230[0x264 - 0x230];
    int position;
    int valid;
};

#include "mediarm_ext.h"

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int MediaRm_ResMgr_StatusChange(struct MediaRm *m, int status) __asm__("FUN_081ffd38");

extern const char msg_noEvnt[] __asm__("s_0838f2fc");
extern const char msg_statusFailed[] __asm__("s_0838f344");

int sMediaRm_EvntMediaTrackChange(struct MediaRm *m, void *ev) __asm__("FUN_082004dc");

int sMediaRm_EvntMediaTrackChange(struct MediaRm *m, void *ev)
{
    int ret = 0;
    struct MediaRm_ext *st;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else {
        m->valid = 0;
        m->position = 0;
        if (m->dev != 0 && (st = MediaRm_Ext(m->dev)) != 0) {
            st->failed = 0;
            st->reports++;
            st->stale = st->fetch;
        }
        if (MediaRm_ResMgr_StatusChange(m, 16) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_statusFailed);
        }
    }
    return ret;
}
