/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    char pad4[0x18c - 4];
    char eventDest[128];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendIntFV(void *resp, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");

extern const char msg_noEvnt[] __asm__("s_0838d86c");
extern const char str_position[] __asm__("s_0838d8b4");
extern const char msg_position[] __asm__("s_0838d8c0");
extern const char str_evPosChanged[] __asm__("s_0838d91c");
extern const char msg_createFailed[] __asm__("s_0838d938");
extern const char msg_appendFailed[] __asm__("s_0838d978");
extern const char msg_sendFailed[] __asm__("s_0838d9bc");

int sMediaPlayer_EvntAvrcpPosChanged(struct MediaPlayer *m, void *ev) __asm__("FUN_081fe3bc");

int sMediaPlayer_EvntAvrcpPosChanged(struct MediaPlayer *m, void *ev)
{
    int ret = 0;
    int *pos;
    void *evt = 0;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (GCFStruct_GetInteger(ev, str_position, &pos) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_position);
    } else if (GCFStruct_CreateEvnt(m->eventDest, str_evPosChanged, &evt) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_createFailed);
    } else if (GCFStruct_AppendIntFV(evt, str_position, *pos) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_appendFailed);
    } else if (CDispatcher_SendGCFStruct2Router(m->owner, evt) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(evt);
        CDispatcher_SendError2Router(m->owner, msg_sendFailed);
    }
    return ret;
}
