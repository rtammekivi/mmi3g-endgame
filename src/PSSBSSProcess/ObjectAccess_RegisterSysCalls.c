/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA_disp {
    void *dispatcher;
    const char *name;
};

struct ObjectAccess {
    void *owner;
    struct OA_disp *disp;
    char pad8[0x40 - 8];
    void *strArray;
};

struct OA_callDef {
    const char *msg;
    const char *a;
    const char *b;
    void (*call)(void);
    void (*abrt)(void);
};

int CDispatcher_AddCallMsgListener(void *owner, void *dispatcher, const char *msg, const char *a, const char *b, void (*cb)(void), void *ctx) __asm__("FUN_080481c0");
int CDispatcher_AddAbrtMsgListener(void *owner, void *dispatcher, const char *msg, void (*cb)(void), void *ctx) __asm__("FUN_08048e54");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int GCFStrArray_AllocateNew(void *arr, int size, char **out) __asm__("FUN_080467f0");

extern const char msg_badCallDefs[] __asm__("s_08270a30");
extern const char msg_allocFailed[] __asm__("s_08270a70");
extern const char msg_callFailed[] __asm__("s_08270ac4");
extern const char msg_abrtFailed[] __asm__("s_08270b1c");

int ObjectAccess_RegisterSysCalls(struct ObjectAccess *m, struct OA_callDef *pCallDefs) __asm__("FUN_0806b3b0");

int ObjectAccess_RegisterSysCalls(struct ObjectAccess *m, struct OA_callDef *pCallDefs)
{
    int fail = 0;
    char *full = 0;
    int len;

    if (m == 0)
        fail = 1;
    else if (pCallDefs == 0) {
        fail = 1;
        CDispatcher_SendError2Router(m->owner, msg_badCallDefs);
    } else {
        while (pCallDefs->msg != 0 && !fail) {
            len = StarRec_PAL_strlen(m->disp->name);
            len += StarRec_PAL_strlen(pCallDefs->msg);
            if (GCFStrArray_AllocateNew(m->strArray, len + 1, &full) != 0) {
                fail = 1;
                CDispatcher_SendError2Router(m->owner, msg_allocFailed);
            } else {
                StarRec_PAL_strcpy(full, m->disp->name);
                StarRec_PAL_strcat(full, pCallDefs->msg);
                if (CDispatcher_AddCallMsgListener(m->owner, m->disp->dispatcher, full, pCallDefs->a, pCallDefs->b, pCallDefs->call, m) != 0) {
                    fail = 1;
                    CDispatcher_SendError2Router(m->owner, msg_callFailed);
                } else if (CDispatcher_AddAbrtMsgListener(m->owner, m->disp->dispatcher, full, pCallDefs->abrt, m) != 0) {
                    fail = 1;
                    CDispatcher_SendError2Router(m->owner, msg_abrtFailed);
                } else
                    pCallDefs++;
            }
        }
    }
    return fail;
}
