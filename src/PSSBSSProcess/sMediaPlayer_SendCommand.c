/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    char pad4[0x58 - 4];
    int notPlayer;
    char pad5c[0xf0 - 0x5c];
    unsigned int playStatus;
    unsigned int prevStatus;
    char padf8[0xfc - 0xf8];
    int lastKey;
    char pad100[0x108 - 0x100];
    int avrcpHandle;
};

struct MediaPlayer_cmdData {
    char pad0[8];
    unsigned int cmd;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int MediaPlayer_BssAvrcpSendKeyCmd_Call(struct MediaPlayer *mp, int key, int action, int *reason) __asm__("FUN_0822edb0");
int sMediaPlayer_SendMediaState(struct MediaPlayer *mp) __asm__("FUN_0822f404");
int sMediaPlayer_SendCommand(struct MediaPlayer *mp, struct MediaPlayer_cmdData *sc) __asm__("FUN_0822e8b8");

extern const char msg_invalidSCData[] __asm__("s_083985cc");
extern const char msg_notPlayer[] __asm__("s_08398608");
extern const char msg_noCmdInterface[] __asm__("s_0839863c");
extern const char msg_illegalCmd[] __asm__("s_08398684");
extern const char msg_sendKeyFailed[] __asm__("s_083986b0");

int sMediaPlayer_SendCommand(struct MediaPlayer *mp, struct MediaPlayer_cmdData *sc)
{
    int reason = 2;
    int action = 0;
    int key = 0;
    int ret = 1;
    int skip = 0;
    int old;
    int state;

    if (mp == 0)
        ret = 5;
    else if (sc == 0) {
        CDispatcher_SendError2Router(mp->owner, msg_invalidSCData);
        ret = 5;
    } else if (mp->notPlayer != 0) {
        CDispatcher_SendInfo2Router(mp->owner, msg_notPlayer);
        ret = 2;
    } else if (mp->avrcpHandle == -1) {
        CDispatcher_SendInfo2Router(mp->owner, msg_noCmdInterface);
        ret = 2;
    } else {
        old = mp->playStatus;
        state = old;
        switch (sc->cmd) {
        case 0:
            switch (mp->playStatus) {
            case 0:
            case 2:
            case 3:
                key = 1;
                action = 2;
                state = 1;
                break;
            case 1:
                skip = 1;
                break;
            default:
                ret = 3;
                break;
            }
            break;
        case 2:
            switch (mp->playStatus) {
            case 1:
                key = 3;
                action = 2;
                state = 2;
                break;
            case 0:
                key = 3;
                action = 2;
                state = 0;
                break;
            case 2:
                skip = 1;
                break;
            case 4:
            case 5:
                key = 3;
                action = 2;
                state = 2;
                break;
            default:
                ret = 3;
                break;
            }
            break;
        case 1:
            key = 2;
            action = 2;
            state = 3;
            break;
        case 6:
            switch (mp->playStatus) {
            case 0:
                key = 6;
                action = 2;
                state = 0;
                break;
            case 1:
                key = 6;
                action = 2;
                state = 1;
                break;
            case 2:
                key = 6;
                action = 2;
                state = 2;
                break;
            default:
                ret = 3;
                break;
            }
            break;
        case 7:
            switch (mp->playStatus) {
            case 0:
                key = 7;
                action = 2;
                state = 0;
                break;
            case 1:
                key = 7;
                action = 2;
                state = 1;
                break;
            case 2:
                key = 7;
                action = 2;
                state = 2;
                break;
            default:
                ret = 3;
                break;
            }
            break;
        case 3:
            if (mp->playStatus <= 2) {
                key = 4;
                action = 0;
                state = 5;
                mp->prevStatus = mp->playStatus;
            } else
                ret = 3;
            break;
        case 4:
            if (mp->playStatus <= 2) {
                key = 5;
                action = 0;
                state = 4;
                mp->prevStatus = mp->playStatus;
            } else
                ret = 3;
            break;
        case 5:
            if (mp->lastKey == 4 || mp->lastKey == 5) {
                key = mp->lastKey;
                action = 1;
                state = mp->playStatus == 4 || mp->playStatus == 5 ? mp->prevStatus : mp->playStatus;
                if (state == 2) {
                    key = 1;
                    action = 2;
                    state = 1;
                }
                break;
            }
            switch (mp->playStatus) {
            case 4:
                key = 5;
                action = 1;
                state = mp->prevStatus;
                break;
            case 5:
                key = 4;
                action = 1;
                state = mp->prevStatus;
                break;
            case 2:
                key = 1;
                action = 2;
                state = 1;
                break;
            case 1:
                skip = 1;
                break;
            default:
                ret = 3;
                break;
            }
            break;
        case 8:
            key = 8;
            action = 2;
            break;
        case 9:
            key = 9;
            action = 2;
            break;
        default:
            CDispatcher_SendError2Router(mp->owner, msg_illegalCmd);
            ret = 3;
            break;
        }
        if (ret == 1) {
            if (skip != 1) {
                if (MediaPlayer_BssAvrcpSendKeyCmd_Call(mp, key, action, &reason) != 0) {
                    ret = 2;
                    CDispatcher_SendError2Router(mp->owner, msg_sendKeyFailed);
                    if (reason != 6)
                        ret = 5;
                } else {
                    mp->lastKey = action == 1 ? 0 : key;
                    mp->playStatus = state;
                    if (state != old)
                        sMediaPlayer_SendMediaState(mp);
                }
            }
        }
    }
    return ret;
}
