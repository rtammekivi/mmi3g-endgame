/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA_disp {
    void *dispatcher;
    const char *name;
};

struct ObjectAccess {
    void *owner;
    struct OA_disp *disp;
};

struct OA_callDef;

int CDispatcher_AddCtrlMsgListener(void *owner, void *dispatcher, int msg, void (*cb)(void), void *ctx) __asm__("FUN_0804808c");
int CDispatcher_AddRespMsgListenerSrc(void *owner, void *dispatcher, const char *src, void (*cb)(void), void *ctx) __asm__("FUN_08047270");
int CDispatcher_AddCallMsgListener(void *owner, void *dispatcher, const char *msg, const char *a, const char *b, void (*cb)(void), void *ctx) __asm__("FUN_080481c0");
int CDispatcher_AddEvntMsgListener(void *owner, void *dispatcher, const char *src, void (*cb)(void), void *ctx) __asm__("FUN_080473a4");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int ObjectAccess_RegisterSysCalls(struct ObjectAccess *m, struct OA_callDef *pCallDefs) __asm__("FUN_0806b3b0");

void sObjectAccess_Reset_CtrlCB(void) __asm__("FUN_0806b0e8");
void sObjectAccess_ObjectAccess_SysCallCB(void) __asm__("FUN_0806b144");
void sObjectAccess_Common_RespCB(void) __asm__("FUN_0806b228");
void sObjectAccess_Common_EvntCB(void) __asm__("FUN_0806c4f0");

extern const char d_0826feaf[] __asm__("d_0826feaf");
extern struct OA_callDef d_082731dc[] __asm__("d_082731dc");
extern const char d_08275106[] __asm__("d_08275106");
extern struct OA_callDef d_08276910[] __asm__("d_08276910");
extern struct OA_callDef d_08278c4c[] __asm__("d_08278c4c");
extern const char d_082741fe[] __asm__("d_082741fe");
extern const char d_082811be[] __asm__("d_082811be");
extern const char d_08279cbb[] __asm__("d_08279cbb");
extern struct OA_callDef d_0827c984[] __asm__("d_0827c984");

extern const char msg_ctrlFailed[] __asm__("s_08270b74");
extern const char msg_callFailed[] __asm__("s_08270bd0");
extern const char msg_respFailed[] __asm__("s_08270c2c");
extern const char msg_evntFailed[] __asm__("s_08270c88");

int ObjectAccess_RegisterCallbacks(struct ObjectAccess *m) __asm__("FUN_0806b4d8");

int ObjectAccess_RegisterCallbacks(struct ObjectAccess *m)
{
    int fail = 0;

    if (m == 0)
        fail = 1;
    else {
        if (CDispatcher_AddCtrlMsgListener(m->owner, m->disp->dispatcher, 12, sObjectAccess_Reset_CtrlCB, m) != 0) {
            fail = 1;
            CDispatcher_SendError2Router(m->owner, msg_ctrlFailed);
        }
        if (CDispatcher_AddCallMsgListener(m->owner, m->disp->dispatcher, m->disp->name, d_0826feaf + 1, d_0826feaf + 1,
                                           sObjectAccess_ObjectAccess_SysCallCB, m) != 0) {
            fail = 1;
            CDispatcher_SendError2Router(m->owner, msg_callFailed);
        }
        if (CDispatcher_AddRespMsgListenerSrc(m->owner, m->disp->dispatcher, m->disp->name, sObjectAccess_Common_RespCB, m) != 0) {
            fail = 1;
            CDispatcher_SendError2Router(m->owner, msg_respFailed);
        }
        if (fail == 0) {
            fail = ObjectAccess_RegisterSysCalls(m, d_082731dc);
            if (fail == 0)
                fail = ObjectAccess_RegisterSysCalls(m, (struct OA_callDef *)(d_08275106 + 2));
            if (fail == 0)
                fail = ObjectAccess_RegisterSysCalls(m, d_08276910);
            if (fail == 0)
                fail = ObjectAccess_RegisterSysCalls(m, d_08278c4c);
            if (fail == 0)
                fail = ObjectAccess_RegisterSysCalls(m, (struct OA_callDef *)(d_082741fe + 2));
            if (fail == 0)
                fail = ObjectAccess_RegisterSysCalls(m, (struct OA_callDef *)(d_082811be + 2));
            if (fail == 0)
                fail = ObjectAccess_RegisterSysCalls(m, (struct OA_callDef *)(d_08279cbb + 1));
            if (fail == 0)
                fail = ObjectAccess_RegisterSysCalls(m, d_0827c984);
        }
        if (CDispatcher_AddEvntMsgListener(m->owner, m->disp->dispatcher, m->disp->name, sObjectAccess_Common_EvntCB, m) != 0) {
            fail = 1;
            CDispatcher_SendError2Router(m->owner, msg_evntFailed);
        }
    }
    return fail;
}
