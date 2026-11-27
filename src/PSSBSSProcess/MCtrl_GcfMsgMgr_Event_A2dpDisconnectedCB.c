/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MCtrl_inst {
    char pad0[0x154];
    int f154;
    char pad158[0x16c - 0x158];
    int handle;
    char pad170[0x188 - 0x170];
    int f188;
};

struct MCtrl {
    void *owner;
};

struct MCtrl_discData {
    struct MCtrl *m;
    int handle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendWarning2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sMCtrl_GetInstBySvcHandle(struct MCtrl *m, int type, int handle, struct MCtrl_inst **out) __asm__("FUN_08229fdc");
int sMCtrl_Disconnect(struct MCtrl *m, struct MCtrl_inst *inst, int a) __asm__("FUN_08229da4");
void MCtrl_GcfMsgMgr_Event_A2dpDisconnectedCB(void *arg, int status) __asm__("FUN_0822a14c");

extern const char msg_noInst[] __asm__("s_083910c0");
extern const char msg_discFailed[] __asm__("s_08391154");
extern const char msg_aborted[] __asm__("s_083911ac");
extern const char msg_discarded[] __asm__("s_08391200");

void MCtrl_GcfMsgMgr_Event_A2dpDisconnectedCB(void *arg, int status)
{
    struct MCtrl_discData *d = arg;
    struct MCtrl_inst *inst = 0;

    if (d == 0)
        return;
    if (d->m != 0) {
        if (status == 1) {
            if (sMCtrl_GetInstBySvcHandle(d->m, 1, d->handle, &inst) != 0)
                CDispatcher_SendError2Router(d->m->owner, msg_noInst);
            else {
                register int m1 __asm__("r1") = -1;
                inst->f154 = 0;
                inst->handle = m1;
                inst->f188 = 1;
                if (sMCtrl_Disconnect(d->m, inst, 0) != 0)
                    CDispatcher_SendError2Router(d->m->owner, msg_discFailed);
            }
        } else if (status == 2)
            CDispatcher_SendWarning2Router(d->m->owner, msg_aborted);
        else
            CDispatcher_SendWarning2Router(d->m->owner, msg_discarded);
    }
    internStarRec_PAL_free(d);
}
