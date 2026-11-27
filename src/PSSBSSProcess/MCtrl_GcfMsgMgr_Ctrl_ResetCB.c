/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MCtrl_inst {
    char pad0[0x154];
    void *f154;
    int streaming;
    void *f15c;
    void *f160;
    long f164;
    long f168;
    long f16c;
    long f170;
    char pad174[0x1a0 - 0x174];
};

struct MCtrl_evData {
    struct MCtrl *m;
    int handle;
};

struct MCtrl {
    void *owner;
    int pad4;
    int busy;
    void *mutex;
    unsigned long count;
    struct MCtrl_inst *inst;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
int CDispatcher_SendWarning2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sMCtrl_GetInstBySvcHandle(struct MCtrl *m, int type, int handle, struct MCtrl_inst **out) __asm__("FUN_08229fdc");
int MCtrl_BssA2dpStartAccept_Call(struct MCtrl *m, struct MCtrl_inst *inst) __asm__("FUN_0822be9c");
void MCtrl_GcfMsgMgr_Ctrl_ResetCB(struct MCtrl *m, unsigned int execType) __asm__("FUN_0822a548");
void MCtrl_GcfMsgMgr_Event_A2dpStartRequest(void *arg, int status) __asm__("FUN_0822a5e8");

extern const char msg_badExecType[] __asm__("s_0839188c");
extern const char msg_waitFailed[] __asm__("s_083918cc");
extern const char msg_signalFailed[] __asm__("s_0839191c");
extern const char msg_startNoInst[] __asm__("s_0839196c");
extern const char msg_startAcceptFailed[] __asm__("s_083919bc");
extern const char msg_startAborted[] __asm__("s_08391a1c");

void MCtrl_GcfMsgMgr_Ctrl_ResetCB(struct MCtrl *m, unsigned int execType)
{
    unsigned int i = 0;

    if (m == 0)
        return;
    if (execType > 2) {
        CDispatcher_SendError2Router(m->owner, msg_badExecType);
        return;
    }
    for (; i < m->count; i++) {
        m->inst[i].f16c = -1;
        m->inst[i].f170 = -1;
        m->inst[i].f164 = -1;
        m->inst[i].f168 = -1;
        m->inst[i].f160 = 0;
        m->inst[i].f154 = 0;
        m->inst[i].streaming = 0;
        m->inst[i].f15c = 0;
    }
    if (StarRec_PAL_MutexWait(m->mutex) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_waitFailed);
        return;
    }
    m->busy = 0;
    if (StarRec_PAL_MutexSignal(m->mutex) != 0)
        CDispatcher_SendError2Router(m->owner, msg_signalFailed);
}

void MCtrl_GcfMsgMgr_Event_A2dpStartRequest(void *arg, int status)
{
    struct MCtrl_evData *d = arg;
    struct MCtrl_inst *inst = 0;

    if (d == 0)
        return;
    if (d->m != 0) {
        if (status == 1) {
            if (sMCtrl_GetInstBySvcHandle(d->m, 1, d->handle, &inst) != 0)
                CDispatcher_SendError2Router(d->m->owner, msg_startNoInst);
            else if (MCtrl_BssA2dpStartAccept_Call(d->m, inst) != 0)
                CDispatcher_SendError2Router(d->m->owner, msg_startAcceptFailed);
            else
                inst->streaming = 1;
        } else
            CDispatcher_SendWarning2Router(d->m->owner, msg_startAborted);
    }
    internStarRec_PAL_free(d);
}
