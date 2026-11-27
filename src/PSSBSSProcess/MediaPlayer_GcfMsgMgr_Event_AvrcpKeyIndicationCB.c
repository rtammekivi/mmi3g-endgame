/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
};

struct KeyIndication_evt {
    struct MediaPlayer *mp;
};

int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sMediaPlayer_ProcessKey(struct MediaPlayer *mp, struct KeyIndication_evt *evt) __asm__("FUN_0822ebc4");
void MediaPlayer_GcfMsgMgr_Event_AvrcpKeyIndicationCB(void *arg, int ok) __asm__("FUN_0822ed60");

extern const char msg_aborted[] __asm__("s_083988e4");

void MediaPlayer_GcfMsgMgr_Event_AvrcpKeyIndicationCB(void *arg, int ok)
{
    struct KeyIndication_evt *evt = arg;

    if (evt == 0)
        return;
    if (evt->mp != 0) {
        if (ok == 1)
            sMediaPlayer_ProcessKey(evt->mp, evt);
        else
            CDispatcher_SendInfo2Router(evt->mp->owner, msg_aborted);
    }
    internStarRec_PAL_free(evt);
}
