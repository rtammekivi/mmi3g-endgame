/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaRm {
    void *owner;
    void **dispatcher;
    char pad8[0x18 - 8];
    char name[0x100 - 0x18];
    char pad100[0x224 - 0x100];
    void *strArray;
};

struct MediaRm_cb {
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

void sMediaRm_Reset_CtrlCB(void) __asm__("FUN_082000e8");
void sMediaRm_MediaRm_SysCallCB(void) __asm__("FUN_081fff74");
void sMediaRm_Common_RespCB(void) __asm__("FUN_0820008c");
void sMediaRm_Common_EvntCB(void) __asm__("FUN_081fffbc");

extern struct MediaRm_cb MediaRm_callbacks[] __asm__("d_0838e664");

extern const char str_empty[] __asm__("s_0838e78c");
extern const char msg_ctrlFailed[] __asm__("s_0838e744");
extern const char msg_callFailed[] __asm__("s_0838e790");
extern const char msg_respFailed[] __asm__("s_0838e7d8");
extern const char msg_allocFailed[] __asm__("s_0838e824");
extern const char msg_abrtFailed[] __asm__("s_0838e874");
extern const char msg_evntFailed[] __asm__("s_0838e8bc");

int MediaRm_RegisterCallbacks(struct MediaRm *m) __asm__("FUN_081ffda8");

int MediaRm_RegisterCallbacks(struct MediaRm *m)
{
    int fail = 0;
    char *full = 0;
    struct MediaRm_cb *cb;
    int len;

    if (m == 0) {
        fail = 1;
        goto out;
    }
    if (CDispatcher_AddCtrlMsgListener(m->owner, *m->dispatcher, 12, sMediaRm_Reset_CtrlCB, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_ctrlFailed);
    }
    if (CDispatcher_AddCallMsgListener(m->owner, *m->dispatcher, m->name, str_empty, str_empty, sMediaRm_MediaRm_SysCallCB, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_callFailed);
    }
    if (CDispatcher_AddRespMsgListenerSrc(m->owner, *m->dispatcher, m->name, sMediaRm_Common_RespCB, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    }
    cb = MediaRm_callbacks;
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
    if (CDispatcher_AddEvntMsgListener(m->owner, *m->dispatcher, m->name, sMediaRm_Common_EvntCB, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_evntFailed);
    }
out:
    return fail;
}
