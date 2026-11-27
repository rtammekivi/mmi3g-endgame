/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    char pad4[0x58 - 4];
    int closing;
    char pad5c[0xf0 - 0x5c];
    int playStatus;
    char padf4[0x214 - 0xf4];
    int f214;
};

struct PlayStatus_evt {
    struct MediaPlayer *mp;
    int f4;
    int status;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sMediaPlayer_SendMediaState(struct MediaPlayer *mp) __asm__("FUN_0822f404");
int sMediaPlayer_ProcessPlayStatus(struct MediaPlayer *mp, struct PlayStatus_evt *evt) __asm__("FUN_0822e288");
void MediaPlayer_GcfMsgMgr_Event_AvrcpPlayStatusChangedCB(void *arg, int ok) __asm__("FUN_0822e31c");

extern const char msg_badEvtData[] __asm__("s_08397fa0");
extern const char msg_aborted[] __asm__("s_08397fe0");

int sMediaPlayer_ProcessPlayStatus(struct MediaPlayer *mp, struct PlayStatus_evt *evt)
{
    int ret = 1;

    if (mp == 0)
        ret = 5;
    else if (evt == 0) {
        CDispatcher_SendError2Router(mp->owner, msg_badEvtData);
        ret = 5;
    } else if (mp->closing == 0) {
        switch (evt->status) {
        case 0:
            mp->playStatus = 3;
            break;
        case 1:
            mp->playStatus = 1;
            break;
        case 2:
            mp->playStatus = 2;
            break;
        case 3:
            mp->playStatus = 4;
            break;
        case 4:
            mp->playStatus = 5;
            break;
        default:
            ret = 5;
        }
        if (ret == 1) {
            mp->f214 = 0;
            sMediaPlayer_SendMediaState(mp);
        }
    }
    return ret;
}

void MediaPlayer_GcfMsgMgr_Event_AvrcpPlayStatusChangedCB(void *arg, int ok)
{
    struct PlayStatus_evt *evt = arg;

    if (evt == 0)
        return;
    if (evt->mp != 0) {
        if (ok == 1)
            sMediaPlayer_ProcessPlayStatus(evt->mp, evt);
        else
            CDispatcher_SendInfo2Router(evt->mp->owner, msg_aborted);
    }
    internStarRec_PAL_free(evt);
}
