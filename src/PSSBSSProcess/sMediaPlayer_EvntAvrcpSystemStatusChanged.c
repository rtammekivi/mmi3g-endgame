/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    char pad4[0x18c - 4];
    char eventDest[128];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendIntFV(void *resp, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *resp, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");

extern const char str_evSysStatus[] __asm__("s_0838ba28");
extern const char msg_noEvnt[] __asm__("s_0838dbcc");
extern const char str_handle[] __asm__("s_0838da5c");
extern const char str_systemStatus[] __asm__("s_0838dc20");
extern const char msg_getFailed[] __asm__("s_0838dc30");
extern const char msg_createFailed[] __asm__("s_0838dc98");
extern const char msg_appendFailed[] __asm__("s_0838dce4");
extern const char msg_sendFailed[] __asm__("s_0838dd30");

int sMediaPlayer_EvntAvrcpSystemStatusChanged(struct MediaPlayer *m, void *ev) __asm__("FUN_081fe5a4");

int sMediaPlayer_EvntAvrcpSystemStatusChanged(struct MediaPlayer *m, void *ev)
{
    int ret = 0;
    int *handle;
    const char *status;
    void *evt = 0;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (GCFStruct_GetInteger(ev, str_handle, &handle) != 0 || GCFStruct_GetIdentifier(ev, str_systemStatus, &status) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_getFailed);
    } else if (GCFStruct_CreateEvnt(m->eventDest, str_evSysStatus, &evt) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_createFailed);
    } else if (GCFStruct_AppendIntFV(evt, str_handle, *handle) != 0 || GCFStruct_AppendIdentFV(evt, str_systemStatus, status) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_appendFailed);
    } else if (CDispatcher_SendGCFStruct2Router(m->owner, evt) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(evt);
        CDispatcher_SendError2Router(m->owner, msg_sendFailed);
    }
    return ret;
}
