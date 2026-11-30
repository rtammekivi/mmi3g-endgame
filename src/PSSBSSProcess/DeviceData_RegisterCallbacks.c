/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
    void **dispatcher;
    char pad8[0x88 - 8];
    void *strArray;
    char pad8c[0x5b0 - 0x8c];
    char name[4];
};

struct DeviceData_cb {
    const char *msg;
    const char *a;
    const char *b;
    void (*call)(void);
    void (*abrt)(void);
};

int CDispatcher_AddCtrlMsgListener(void *owner, void *dispatcher, int msg, void (*cb)(void), void *ctx) __asm__("FUN_0804808c");
int CDispatcher_AddRespMsgListenerSrc(void *owner, void *dispatcher, const char *src, void (*cb)(void), void *ctx) __asm__("FUN_08047270");
int CDispatcher_AddCallMsgListener(void *owner, void *dispatcher, const char *msg, const char *a, const char *b, void (*cb)(void), void *ctx) __asm__("FUN_080481c0");
int CDispatcher_AddAbrtMsgListener(void *owner, void *dispatcher, const char *msg, void (*cb)(void), void *ctx) __asm__("FUN_08048e54");
int CDispatcher_AddEvntMsgListener(void *owner, void *dispatcher, const char *src, void (*cb)(void), void *ctx) __asm__("FUN_080473a4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int GCFStrArray_AllocateNew(void *arr, int size, char **out) __asm__("FUN_080467f0");

void sDeviceData_Reset_CtrlCB(void) __asm__("FUN_0808a9f0");
void sDeviceData_DeviceData_SysCallCB(void) __asm__("FUN_0808a8d4");
void sDeviceData_Common_RespCB(void) __asm__("FUN_0808bc7c");
void sDeviceData_Common_EvntCB(void) __asm__("FUN_0808a91c");

extern struct DeviceData_cb DeviceData_callbacks[] __asm__("s_082a26f0");

extern const char str_empty[] __asm__("s_0829a780");
extern const char msg_ctrlFailed[] __asm__("s_0829b6b8");
extern const char msg_callFailed[] __asm__("s_0829b710");
extern const char msg_respFailed[] __asm__("s_0829b768");
extern const char msg_allocFailed[] __asm__("s_0829b7c4");
extern const char msg_abrtFailed[] __asm__("s_0829b814");
extern const char msg_evntFailed[] __asm__("s_0829b86c");

int DeviceData_RegisterCallbacks(struct DeviceData *m) __asm__("FUN_0808a1e8");

int DeviceData_RegisterCallbacks(struct DeviceData *m)
{
    int fail = 0;
    char *full = 0;
    struct DeviceData_cb *cb;
    int len;

    if (m == 0) {
        fail = 1;
        goto out;
    }
    if (CDispatcher_AddCtrlMsgListener(m->owner, *m->dispatcher, 12, sDeviceData_Reset_CtrlCB, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_ctrlFailed);
    }
    if (CDispatcher_AddCallMsgListener(m->owner, *m->dispatcher, m->name, str_empty, str_empty, sDeviceData_DeviceData_SysCallCB, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_callFailed);
    }
    if (CDispatcher_AddRespMsgListenerSrc(m->owner, *m->dispatcher, m->name, sDeviceData_Common_RespCB, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    }
    cb = DeviceData_callbacks;
    while (cb->msg != 0 && !fail) {
        len = StarRec_PAL_strlen(m->name);
        len += StarRec_PAL_strlen(cb->msg);
        if (GCFStrArray_AllocateNew(m->strArray, len + 1, &full) != 0) {
            fail = 1;
            CDispatcher_SendError2Router(m->owner, msg_allocFailed);
        } else {
            StarRec_PAL_strcpy(full, m->name);
            StarRec_PAL_strcat(full, cb->msg);
            if (CDispatcher_AddCallMsgListener(m->owner, *m->dispatcher, full, cb->a, cb->b, cb->call, m) != 0) {
                fail = 1;
                CDispatcher_SendError2Router(m->owner, msg_callFailed);
            } else if (CDispatcher_AddAbrtMsgListener(m->owner, *m->dispatcher, full, cb->abrt, m) != 0) {
                fail = 1;
                CDispatcher_SendError2Router(m->owner, msg_abrtFailed);
            } else
                cb++;
        }
    }
    if (CDispatcher_AddEvntMsgListener(m->owner, *m->dispatcher, m->name, sDeviceData_Common_EvntCB, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_evntFailed);
    }
out:
    return fail;
}
