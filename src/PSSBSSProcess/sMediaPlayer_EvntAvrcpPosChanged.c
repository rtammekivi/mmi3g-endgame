/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    char pad4[0x14 - 4];
    void *eventMgr;
};

struct Position_evt {
    void *owner;
    int position;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_AppendIntFV(void *resp, const char *ident, int value) __asm__("FUN_080470b0");

extern const char msg_noEvnt[] __asm__("s_0838d86c");
extern const char str_position[] __asm__("s_0838d8b4");
extern const char msg_position[] __asm__("s_0838d8c0");
extern const char str_evPosChanged[] __asm__("s_0838d91c");
extern const char msg_appendFailed[] __asm__("s_0838d978");
extern const char msg_sendFailed[] __asm__("s_0838d9bc");

int sMediaPlayer_EvntAvrcpPosChanged(struct MediaPlayer *m, void *ev) __asm__("FUN_081fe3bc");

static int sMediaPlayer_PosChanged_eventDataComposeFunc(void *gcf, struct Position_evt *evt)
{
    int ret = 0;

    if (gcf == 0 || evt == 0)
        ret = 2;
    else if (GCFStruct_AppendIntFV(gcf, str_position, evt->position) != 0 ||
             GCFStruct_AppendIntFV(gcf, "track_position", evt->position) != 0 ||
             GCFStruct_AppendIntFV(gcf, "track_length", 0) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(evt->owner, msg_appendFailed);
    }
    return ret;
}

int sMediaPlayer_EvntAvrcpPosChanged(struct MediaPlayer *m, void *ev)
{
    int ret = 0;
    int *pos;
    struct Position_evt evt;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (GCFStruct_GetInteger(ev, str_position, &pos) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_position);
    } else {
        evt.owner = m->owner;
        evt.position = *pos;
        if (EventMgr_Send(m->eventMgr, str_evPosChanged, &evt, sMediaPlayer_PosChanged_eventDataComposeFunc) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
    }
    return ret;
}
