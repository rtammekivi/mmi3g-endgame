/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    char pad4[0x14 - 4];
    void *eventMgr;
};

struct BatteryStatus_evt {
    void *owner;
    int handle;
    const char *status;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_AppendIntFV(void *resp, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *resp, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");

extern const char str_evBattStatus[] __asm__("s_0838ba08");
extern const char msg_noEvnt[] __asm__("s_0838da08");
extern const char str_handle[] __asm__("s_0838da5c");
extern const char str_batteryStatus[] __asm__("s_0838da64");
extern const char msg_getFailed[] __asm__("s_0838da74");
extern const char msg_appendFailed[] __asm__("s_0838db28");
extern const char msg_sendFailed[] __asm__("s_0838db74");

int sMediaPlayer_EvntAvrcpBatteryStatusChanged(struct MediaPlayer *m, void *ev) __asm__("FUN_081fe494");

static int sMediaPlayer_BatteryStatus_eventDataComposeFunc(void *gcf, struct BatteryStatus_evt *evt)
{
    int ret = 0;

    if (gcf == 0 || evt == 0)
        ret = 2;
    else if (GCFStruct_AppendIntFV(gcf, str_handle, evt->handle) != 0 ||
             GCFStruct_AppendIdentFV(gcf, str_batteryStatus, evt->status) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(evt->owner, msg_appendFailed);
    }
    return ret;
}

int sMediaPlayer_EvntAvrcpBatteryStatusChanged(struct MediaPlayer *m, void *ev)
{
    int ret = 0;
    int *handle;
    const char *status;
    struct BatteryStatus_evt evt;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (GCFStruct_GetInteger(ev, str_handle, &handle) != 0 || GCFStruct_GetIdentifier(ev, str_batteryStatus, &status) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_getFailed);
    } else {
        evt.owner = m->owner;
        evt.handle = *handle;
        evt.status = status;
        if (EventMgr_Send(m->eventMgr, str_evBattStatus, &evt, sMediaPlayer_BatteryStatus_eventDataComposeFunc) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
    }
    return ret;
}
