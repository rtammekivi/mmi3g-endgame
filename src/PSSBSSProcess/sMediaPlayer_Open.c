/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    char pad4[0x58 - 4];
    int playStatusSupported;
    char pad5c[0xf0 - 0x5c];
    int f0f0;
    char padf4[0xf8 - 0xf4];
    int connected;
    int lastKey;
    char pad100[0x104 - 0x100];
    int svcHandle;
    int avrcpHandle;
    char name[0x80];
    char pad18c[0x20c - 0x18c];
    int f20c;
    int f210;
    int f214;
};

struct MediaPlayer_scData {
    char pad0[8];
    int svcHandle;
    int avrcpHandle;
    char name[0x90 - 16];
    int f90;
    int f94;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int MediaPlayer_BssAvrcpSetEventDestination_Call(struct MediaPlayer *mp) __asm__("FUN_0822f054");
int sMediaPlayer_SendConnectionState(struct MediaPlayer *mp) __asm__("FUN_0822f284");
int sMediaPlayer_SendMediaState(struct MediaPlayer *mp) __asm__("FUN_0822f404");
int sMediaPlayer_Open(struct MediaPlayer *mp, struct MediaPlayer_scData *sc, int update) __asm__("FUN_0822e36c");

extern const char msg_invalidSCData[] __asm__("s_08398044");
extern const char msg_alreadyConnected[] __asm__("s_08398078");
extern const char msg_notConnected[] __asm__("s_083980b0");
extern const char msg_setEventDestFailed[] __asm__("s_083980e4");
extern const char msg_invalidState[] __asm__("s_0839812c");

int sMediaPlayer_Open(struct MediaPlayer *mp, struct MediaPlayer_scData *sc, int update)
{
    int ret = 5;
    int state = 1;
    int oldHandle = -1;

    if (mp == 0)
        ;
    else if (sc == 0)
        CDispatcher_SendError2Router(mp->owner, msg_invalidSCData);
    else while (state != 0) {
        switch (state) {
        case 1:
            state = 2;
            if (update != 0) {
                state = 3;
                oldHandle = mp->avrcpHandle;
            }
            break;
        case 2:
            if (mp->connected == 1) {
                CDispatcher_SendError2Router(mp->owner, msg_alreadyConnected);
                ret = 3;
                state = 0;
            } else {
                mp->svcHandle = sc->svcHandle;
                mp->avrcpHandle = sc->avrcpHandle;
                StarRec_PAL_strcpy(mp->name, sc->name);
                mp->f20c = sc->f90;
                mp->f210 = sc->f94;
                mp->connected = 1;
                mp->f0f0 = 0;
                mp->lastKey = 0;
                mp->f214 = 1;
                state = 4;
            }
            break;
        case 3:
            if (mp->connected != 1) {
                CDispatcher_SendError2Router(mp->owner, msg_notConnected);
                ret = 3;
                state = 0;
            } else {
                mp->svcHandle = sc->svcHandle;
                mp->avrcpHandle = sc->avrcpHandle;
                StarRec_PAL_strcpy(mp->name, sc->name);
                mp->f20c = sc->f90;
                mp->f210 = sc->f94;
                state = 4;
            }
            break;
        case 4:
            ret = 1;
            if (mp->avrcpHandle == -1)
                state = 5;
            else if (oldHandle == mp->avrcpHandle)
                state = 5;
            else if (MediaPlayer_BssAvrcpSetEventDestination_Call(mp) == 0)
                state = 5;
            else {
                CDispatcher_SendError2Router(mp->owner, msg_setEventDestFailed);
                ret = 5;
                state = 0;
            }
            break;
        case 5:
            sMediaPlayer_SendConnectionState(mp);
            ret = 1;
            if (mp->playStatusSupported == 0)
                state = 6;
            else
                state = 0;
            break;
        case 6:
            sMediaPlayer_SendMediaState(mp);
            ret = 1;
            state = 0;
            break;
        case 7:
            mp->svcHandle = -1;
            mp->avrcpHandle = -1;
            StarRec_PAL_memset(mp->name, 0, sizeof(mp->name));
            mp->connected = 0;
            mp->f0f0 = 0;
            ret = 5;
            state = 0;
            break;
        default:
            CDispatcher_SendError2Router(mp->owner, msg_invalidState);
            state = 0;
            break;
        }
    }
    return ret;
}
