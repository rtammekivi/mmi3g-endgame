/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Dun {
    void *owner;
    void **dispatcher;
    char name[64];
    void *strArray;
};

struct Dun_cb {
    const char *msg;
    const char *a;
    const char *b;
    void (*call)(void);
    void (*abrt)(void);
};

int CDispatcher_AddRespMsgListenerSrc(void *owner, void *dispatcher, const char *src, void (*cb)(void), void *ctx) __asm__("FUN_08047270");
int CDispatcher_AddCallMsgListener(void *owner, void *dispatcher, const char *msg, const char *a, const char *b, void (*cb)(void), void *ctx) __asm__("FUN_080481c0");
int CDispatcher_AddAbrtMsgListener(void *owner, void *dispatcher, const char *msg, void (*cb)(void), void *ctx) __asm__("FUN_08048e54");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int GCFStrArray_AllocateNew(void *arr, int size, char **out) __asm__("FUN_080467f0");

void sDun_Dun_SysCallCB(void) __asm__("FUN_081669a8");
void sDun_Common_RespCB(void) __asm__("FUN_081671bc");

extern struct Dun_cb Dun_callbacks[] __asm__("d_08354f79+3");

extern const char str_empty[] __asm__("d_083541b7+1");
extern const char msg_callFailed[] __asm__("s_083541bc");
extern const char msg_respFailed[] __asm__("s_08354200");
extern const char msg_allocFailed[] __asm__("s_08354248");
extern const char msg_abrtFailed[] __asm__("s_08354294");

int Dun_RegisterCallbacks(struct Dun *m) __asm__("FUN_08166640");

int Dun_RegisterCallbacks(struct Dun *m)
{
    int fail = 0;
    char *full = 0;
    struct Dun_cb *cb;
    int len;

    if (m == 0) {
        fail = 1;
        goto out;
    }
    if (CDispatcher_AddCallMsgListener(m->owner, *m->dispatcher, m->name, str_empty, str_empty, sDun_Dun_SysCallCB, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_callFailed);
    }
    if (CDispatcher_AddRespMsgListenerSrc(m->owner, *m->dispatcher, m->name, sDun_Common_RespCB, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    }
    cb = Dun_callbacks;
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
out:
    return fail;
}
