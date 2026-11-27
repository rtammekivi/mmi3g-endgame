/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    char pad4[0x58 - 4];
    int notPlayer;
};

struct KeyIndication_evt {
    struct MediaPlayer *mp;
    int f4;
    unsigned int key;
    unsigned int action;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sMediaPlayer_SendCommand_Event(struct MediaPlayer *mp, int command) __asm__("FUN_0822f4dc");
int sMediaPlayer_ProcessKey(struct MediaPlayer *mp, struct KeyIndication_evt *evt) __asm__("FUN_0822ebc4");

extern const char msg_invalidEvtData[] __asm__("s_08398880");
extern const char msg_illegalKey[] __asm__("s_083988bc");

int sMediaPlayer_ProcessKey(struct MediaPlayer *mp, struct KeyIndication_evt *evt)
{
    int ret = 1;
    int cmd = 1;
    int skip = 0;

    if (mp == 0)
        ret = 5;
    else if (evt == 0) {
        CDispatcher_SendError2Router(mp->owner, msg_invalidEvtData);
        ret = 5;
    } else if (mp->notPlayer == 1) {
        switch (evt->key) {
        case 1:
            switch (evt->action) {
            case 0:
            case 2:
                cmd = 0;
                break;
            case 1:
            case 3:
                skip = 1;
                break;
            default:
                ret = 3;
                break;
            }
            break;
        case 2:
            switch (evt->action) {
            case 0:
            case 2:
                cmd = 1;
                break;
            case 1:
            case 3:
                skip = 1;
                break;
            default:
                ret = 3;
                break;
            }
            break;
        case 3:
            switch (evt->action) {
            case 0:
            case 2:
                cmd = 2;
                break;
            case 1:
            case 3:
                skip = 1;
                break;
            default:
                ret = 3;
                break;
            }
            break;
        case 4:
            switch (evt->action) {
            case 0:
            case 2:
                cmd = 3;
                break;
            case 1:
                cmd = 5;
            case 3:
                skip = 1;
                break;
            default:
                ret = 3;
                break;
            }
            break;
        case 5:
            switch (evt->action) {
            case 0:
            case 2:
                cmd = 4;
                break;
            case 1:
                cmd = 5;
            case 3:
                skip = 1;
                break;
            default:
                ret = 3;
                break;
            }
            break;
        case 6:
            switch (evt->action) {
            case 0:
            case 2:
                cmd = 6;
                break;
            case 1:
            case 3:
                skip = 1;
                break;
            default:
                ret = 3;
                break;
            }
            break;
        case 7:
            switch (evt->action) {
            case 0:
            case 2:
                cmd = 7;
                break;
            case 1:
            case 3:
                skip = 1;
                break;
            default:
                ret = 3;
                break;
            }
            break;
        case 8:
            switch (evt->action) {
            case 0:
            case 2:
                cmd = 8;
                break;
            case 1:
            case 3:
                skip = 1;
                break;
            default:
                ret = 3;
                break;
            }
            break;
        case 9:
            switch (evt->action) {
            case 0:
            case 2:
                cmd = 9;
                break;
            case 1:
            case 3:
                skip = 1;
                break;
            default:
                ret = 3;
                break;
            }
            break;
        default:
            CDispatcher_SendError2Router(mp->owner, msg_illegalKey);
            ret = 3;
            break;
        }
        if (ret == 1) {
            if (skip != 1)
                sMediaPlayer_SendCommand_Event(mp, cmd);
        }
    }
    return ret;
}
