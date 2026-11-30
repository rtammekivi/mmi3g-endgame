/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    void **dispatcher;
    char pad08[0x14 - 0x08];
    char **names;
    int nameCount;
    char pad1c[0x98 - 0x1c];
    char *name;
};

struct DataAccess_cb {
    const char *msg;
    const char *a;
    const char *b;
    void (*call)(void);
    void (*abrt)(void);
};

int CDispatcher_AddRespMsgListenerSrc(void *owner, void *dispatcher, const char *src, void (*cb)(void), void *ctx)
    __asm__("FUN_08047270");
int CDispatcher_AddCallMsgListener(void *owner, void *dispatcher, const char *msg, const char *a, const char *b,
                                   void (*cb)(void), void *ctx) __asm__("FUN_080481c0");
int CDispatcher_AddAbrtMsgListener(void *owner, void *dispatcher, const char *msg, void (*cb)(void), void *ctx)
    __asm__("FUN_08048e54");
int CDispatcher_AddEvntMsgListener(void *owner, void *dispatcher, const char *src, void (*cb)(void), void *ctx)
    __asm__("FUN_080473a4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");

void sDataAccess_DummyCallback(void) __asm__("FUN_080677c4");
void sDataAccess_Common_RespCB(void) __asm__("FUN_08064738");
void sDataAccess_Common_EvntCB(void) __asm__("FUN_08067868");

extern struct DataAccess_cb DataAccess_callbacks[] __asm__("d_0826cbf6+2");

extern const char str_resultArgs[] __asm__("s_08267e90");
extern const char str_empty[] __asm__("d_0826761b+1");
extern const char msg_ctrlFailed[] __asm__("s_082681e4");
extern const char msg_calloc1Failed[] __asm__("s_08268230");
extern const char msg_calloc2Failed[] __asm__("s_08268270");
extern const char msg_callFailed[] __asm__("s_082682b0");
extern const char msg_abrtFailed[] __asm__("s_082682fc");
extern const char msg_respFailed[] __asm__("s_08268348");
extern const char msg_evntFailed[] __asm__("s_08268398");

int sDataAccess_RegisterCallbacks(struct DataAccess *m) __asm__("FUN_080644cc");

int sDataAccess_RegisterCallbacks(struct DataAccess *m)
{
    int fail = 0;
    struct DataAccess_cb *cb;
    int i;
    int len;

    if (m == 0)
        fail = 1;
    else if (CDispatcher_AddCallMsgListener(m->owner, *m->dispatcher, m->name, str_empty, str_resultArgs,
                                            sDataAccess_DummyCallback, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_ctrlFailed);
    } else {
        cb = DataAccess_callbacks;
        if ((m->names = internStarRec_PAL_calloc(16, 4)) == 0) {
            fail = 1;
            CDispatcher_SendError2Router(m->owner, msg_calloc1Failed);
        } else {
            StarRec_PAL_memset(m->names, 0, 64);
            m->nameCount = 16;
            i = 0;
            while ((cb->msg != 0) & !fail) {
                len = StarRec_PAL_strlen(m->name);
                len += StarRec_PAL_strlen(cb->msg);
                m->names[i] = internStarRec_PAL_calloc(len + 1, 1);
                if (m->names[i] == 0) {
                    fail = 1;
                    CDispatcher_SendError2Router(m->owner, msg_calloc2Failed);
                } else {
                    StarRec_PAL_strcpy(m->names[i], m->name);
                    StarRec_PAL_strcat(m->names[i], cb->msg);
                    if (CDispatcher_AddCallMsgListener(m->owner, *m->dispatcher, m->names[i], cb->a, cb->b, cb->call, m)
                        != 0) {
                        fail = 1;
                        CDispatcher_SendError2Router(m->owner, msg_callFailed);
                    } else if (CDispatcher_AddAbrtMsgListener(m->owner, *m->dispatcher, m->names[i], cb->abrt, m)
                               != 0) {
                        fail = 1;
                        CDispatcher_SendError2Router(m->owner, msg_abrtFailed);
                    } else {
                        i++;
                        cb++;
                    }
                }
            }
        }
    }
    if (fail == 0) {
        if (CDispatcher_AddRespMsgListenerSrc(m->owner, *m->dispatcher, m->name, sDataAccess_Common_RespCB, m) != 0) {
            fail = 1;
            CDispatcher_SendError2Router(m->owner, msg_respFailed);
        }
    }
    if (CDispatcher_AddEvntMsgListener(m->owner, *m->dispatcher, m->name, sDataAccess_Common_EvntCB, m) != 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_evntFailed);
    }
    return fail;
}
