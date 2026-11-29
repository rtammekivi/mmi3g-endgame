/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    char pad4[0x14 - 4];
    void *eventMgr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");

extern const char msg_noEvnt[] __asm__("s_0838d6d4");
extern const char str_evTrackChanged[] __asm__("s_0838d720");
extern const char msg_sendFailed[] __asm__("s_0838d77c");

int sMediaPlayer_EvntAvrcpTrackChanged(struct MediaPlayer *m, void *ev) __asm__("FUN_081fe2c8");

static int sMediaPlayer_TrackChanged_eventDataComposeFunc(void *gcf, struct MediaPlayer *m)
{
    return gcf == 0 || m == 0 ? 2 : 0;
}

int sMediaPlayer_EvntAvrcpTrackChanged(struct MediaPlayer *m, void *ev)
{
    int ret = 0;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (EventMgr_Send(m->eventMgr, str_evTrackChanged, m,
                             sMediaPlayer_TrackChanged_eventDataComposeFunc) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_sendFailed);
    }
    return ret;
}
