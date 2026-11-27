/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    char pad4[0x18c - 4];
    char eventDest[128];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");

extern const char msg_noEvnt[] __asm__("s_0838d6d4");
extern const char str_evTrackChanged[] __asm__("s_0838d720");
extern const char msg_createFailed[] __asm__("s_0838d738");
extern const char msg_sendFailed[] __asm__("s_0838d77c");

int sMediaPlayer_EvntAvrcpTrackChanged(struct MediaPlayer *m, void *ev) __asm__("FUN_081fe2c8");

int sMediaPlayer_EvntAvrcpTrackChanged(struct MediaPlayer *m, void *ev)
{
    int ret = 0;
    void *evt = 0;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (GCFStruct_CreateEvnt(m->eventDest, str_evTrackChanged, &evt) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_createFailed);
    } else if (CDispatcher_SendGCFStruct2Router(m->owner, evt) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(evt);
        CDispatcher_SendError2Router(m->owner, msg_sendFailed);
    }
    return ret;
}
