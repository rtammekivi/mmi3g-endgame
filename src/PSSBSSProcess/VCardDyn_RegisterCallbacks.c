/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDyn {
    void *owner;
    void **dispatcher;
    char pad8[0x14 - 8];
    void *strArray;
    char pad18[0xbc - 0x18];
    char name[0x100];
};

struct VCardDyn_cb {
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

void sVCardDyn_Reset_CtrlCB(void) __asm__("FUN_080a1198");
void sVCardDyn_VCard_SysCallCB(void) __asm__("FUN_080a1020");
void sVCardDyn_Common_RespCB(void) __asm__("FUN_080a113c");
void sVCardDyn_Common_EvntCB(void) __asm__("FUN_080a1068");

extern struct VCardDyn_cb VCardDyn_callbacks[] __asm__("d_082bfbac");

extern const char str_empty[] __asm__("s_082bcb14");
extern const char msg_ctrlFailed[] __asm__("s_082bce24");
extern const char msg_callFailed[] __asm__("s_082bce7c");
extern const char msg_respFailed[] __asm__("s_082bced4");
extern const char msg_allocFailed[] __asm__("s_082bcf2c");
extern const char msg_abrtFailed[] __asm__("s_082bcf7c");
extern const char msg_evntFailed[] __asm__("s_082bcfd4");

int VCardDyn_RegisterCallbacks(struct VCardDyn *m) __asm__("FUN_080a0afc");

int VCardDyn_RegisterCallbacks(struct VCardDyn *m)
{
    int fail = 0;
    char *full = 0;
    struct VCardDyn_cb *cb;
    int len;

    if (m == 0) {
        fail = 1;
        goto out;
    }
    if (CDispatcher_AddCtrlMsgListener(m->owner, *m->dispatcher, 12, sVCardDyn_Reset_CtrlCB, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_ctrlFailed);
    }
    if (CDispatcher_AddCallMsgListener(m->owner, *m->dispatcher, m->name, str_empty, str_empty, sVCardDyn_VCard_SysCallCB, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_callFailed);
    }
    if (CDispatcher_AddRespMsgListenerSrc(m->owner, *m->dispatcher, m->name, sVCardDyn_Common_RespCB, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    }
    cb = VCardDyn_callbacks;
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
    if (CDispatcher_AddEvntMsgListener(m->owner, *m->dispatcher, m->name, sVCardDyn_Common_EvntCB, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_evntFailed);
    }
out:
    return fail;
}
