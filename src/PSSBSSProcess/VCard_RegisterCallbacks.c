/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    void **dispatcher;
    char pad8[0x18 - 8];
    char name[0xf4 - 0x18];
    void *strArray;
};

struct VCard_cb {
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

void sVCard_Reset_CtrlCB(void) __asm__("FUN_08050584");
void sVCard_VCard_SysCallCB(void) __asm__("FUN_0805046c");
void sVCard_Common_RespCB(void) __asm__("FUN_08051764");
void sVCard_Common_EvntCB(void) __asm__("FUN_080504b4");

extern struct VCard_cb VCard_callbacks[] __asm__("s_0824a940");

extern const char str_empty[] __asm__("s_08247ac8");
extern const char msg_ctrlFailed[] __asm__("s_08247d68");
extern const char msg_callFailed[] __asm__("s_08247dac");
extern const char msg_respFailed[] __asm__("s_08247df0");
extern const char msg_allocFailed[] __asm__("s_08247e38");
extern const char msg_abrtFailed[] __asm__("s_08247e84");
extern const char msg_evntFailed[] __asm__("s_08247ec8");

int VCard_RegisterCallbacks(struct VCard *m) __asm__("FUN_0804ff5c");

int VCard_RegisterCallbacks(struct VCard *m)
{
    int fail = 0;
    char *full = 0;
    struct VCard_cb *cb;
    int len;

    if (m == 0) {
        fail = 1;
        goto out;
    }
    if (CDispatcher_AddCtrlMsgListener(m->owner, *m->dispatcher, 12, sVCard_Reset_CtrlCB, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_ctrlFailed);
    }
    if (CDispatcher_AddCallMsgListener(m->owner, *m->dispatcher, m->name, str_empty, str_empty, sVCard_VCard_SysCallCB, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_callFailed);
    }
    if (CDispatcher_AddRespMsgListenerSrc(m->owner, *m->dispatcher, m->name, sVCard_Common_RespCB, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    }
    cb = VCard_callbacks;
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
    if (CDispatcher_AddEvntMsgListener(m->owner, *m->dispatcher, m->name, sVCard_Common_EvntCB, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_evntFailed);
    }
out:
    return fail;
}
