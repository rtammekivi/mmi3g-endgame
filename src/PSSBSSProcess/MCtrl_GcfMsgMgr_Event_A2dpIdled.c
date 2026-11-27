/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MCtrl_inst {
    char pad0[0x158];
    int streaming;
};

struct MCtrl {
    void *owner;
};

struct MCtrl_evData {
    struct MCtrl *m;
    int handle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendWarning2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sMCtrl_GetInstBySvcHandle(struct MCtrl *m, int type, int handle, struct MCtrl_inst **out) __asm__("FUN_08229fdc");
int MCtrl_BssA2dpReconfigureAccept_Call(struct MCtrl *m, struct MCtrl_inst *inst) __asm__("FUN_0822c360");
int MCtrl_BssA2dpReopenAccept_Call(struct MCtrl *m, struct MCtrl_inst *inst) __asm__("FUN_0822c5a8");
int MCtrl_BssA2dpInitialize_Call(struct MCtrl *m) __asm__("FUN_0822ca38");
int MCtrl_BssAvrcpInitialize_Call(struct MCtrl *m) __asm__("FUN_0822cc34");
void MCtrl_GcfMsgMgr_Event_A2dpIdled(void *arg, int status) __asm__("FUN_0822a684");
void MCtrl_GcfMsgMgr_Event_A2dpSuspended(void *arg, int status) __asm__("FUN_0822a6fc");
void MCtrl_GcfMsgMgr_Event_A2dpReconfigureRequest(void *arg, int status) __asm__("FUN_0822a774");
void MCtrl_GcfMsgMgr_Event_A2dpReopenRequest(void *arg, int status) __asm__("FUN_0822a7ec");
void MCtrl_GcfMsgMgr_Event_StartupCB(void *arg, int status) __asm__("FUN_0822a864");

extern const char msg_idledNoInst[] __asm__("s_08391a6c");
extern const char msg_idledAborted[] __asm__("s_08391ab4");
extern const char msg_suspNoInst[] __asm__("s_08391afc");
extern const char msg_suspAborted[] __asm__("s_08391b48");
extern const char msg_reconfNoInst[] __asm__("s_08391b98");
extern const char msg_reconfAborted[] __asm__("s_08391bec");
extern const char msg_reopenNoInst[] __asm__("s_08391c48");
extern const char msg_reopenAborted[] __asm__("s_08391c98");
extern const char msg_revision[] __asm__("s_08391cec");
extern const char msg_startupAborted[] __asm__("s_08391d30");
extern const char msg_startupDiscarded[] __asm__("s_08391d6c");

void MCtrl_GcfMsgMgr_Event_A2dpIdled(void *arg, int status)
{
    struct MCtrl_evData *d = arg;
    struct MCtrl_inst *inst = 0;
    int r;

    if (d == 0)
        return;
    if (d->m != 0) {
        if (status == 1) {
            r = sMCtrl_GetInstBySvcHandle(d->m, 1, d->handle, &inst);
            if (r != 0)
                CDispatcher_SendError2Router(d->m->owner, msg_idledNoInst);
            else
                inst->streaming = r;
        } else
            CDispatcher_SendWarning2Router(d->m->owner, msg_idledAborted);
    }
    internStarRec_PAL_free(d);
}

void MCtrl_GcfMsgMgr_Event_A2dpSuspended(void *arg, int status)
{
    struct MCtrl_evData *d = arg;
    struct MCtrl_inst *inst = 0;
    int r;

    if (d == 0)
        return;
    if (d->m != 0) {
        if (status == 1) {
            r = sMCtrl_GetInstBySvcHandle(d->m, 1, d->handle, &inst);
            if (r != 0)
                CDispatcher_SendError2Router(d->m->owner, msg_suspNoInst);
            else
                inst->streaming = r;
        } else
            CDispatcher_SendWarning2Router(d->m->owner, msg_suspAborted);
    }
    internStarRec_PAL_free(d);
}

void MCtrl_GcfMsgMgr_Event_A2dpReconfigureRequest(void *arg, int status)
{
    struct MCtrl_evData *d = arg;
    struct MCtrl_inst *inst = 0;

    if (d == 0)
        return;
    if (d->m != 0) {
        if (status == 1) {
            if (sMCtrl_GetInstBySvcHandle(d->m, 1, d->handle, &inst) != 0)
                CDispatcher_SendError2Router(d->m->owner, msg_reconfNoInst);
            else
                MCtrl_BssA2dpReconfigureAccept_Call(d->m, inst);
        } else
            CDispatcher_SendWarning2Router(d->m->owner, msg_reconfAborted);
    }
    internStarRec_PAL_free(d);
}

void MCtrl_GcfMsgMgr_Event_A2dpReopenRequest(void *arg, int status)
{
    struct MCtrl_evData *d = arg;
    struct MCtrl_inst *inst = 0;

    if (d == 0)
        return;
    if (d->m != 0) {
        if (status == 1) {
            if (sMCtrl_GetInstBySvcHandle(d->m, 1, d->handle, &inst) != 0)
                CDispatcher_SendError2Router(d->m->owner, msg_reopenNoInst);
            else
                MCtrl_BssA2dpReopenAccept_Call(d->m, inst);
        } else
            CDispatcher_SendWarning2Router(d->m->owner, msg_reopenAborted);
    }
    internStarRec_PAL_free(d);
}

void MCtrl_GcfMsgMgr_Event_StartupCB(void *arg, int status)
{
    struct MCtrl_evData *d = arg;

    if (d == 0)
        return;
    if (d->m != 0) {
        if (status == 1) {
            CDispatcher_SendWarning2Router(d->m->owner, msg_revision);
            MCtrl_BssA2dpInitialize_Call(d->m);
            MCtrl_BssAvrcpInitialize_Call(d->m);
        } else if (status == 2)
            CDispatcher_SendWarning2Router(d->m->owner, msg_startupAborted);
        else
            CDispatcher_SendWarning2Router(d->m->owner, msg_startupDiscarded);
    }
    internStarRec_PAL_free(d);
}
