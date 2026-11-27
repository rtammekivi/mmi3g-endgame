/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MCtrl_inst {
    char pad0[0x164];
    int gapHandle1;
    int gapHandle2;
    char pad16c[0x188 - 0x16c];
    int f188;
    char pad18c[0x1a0 - 0x18c];
};

struct MCtrl {
    void *owner;
    char pad4[0x10 - 4];
    unsigned int count;
    struct MCtrl_inst *inst;
};

struct MCtrl_evData {
    struct MCtrl *m;
    int handle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendWarning2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void MCtrlDump(struct MCtrl *m) __asm__("FUN_0822a9c8");
int sMCtrl_Disconnect(struct MCtrl *m, struct MCtrl_inst *inst, int which) __asm__("FUN_08229da4");
void MCtrl_GcfMsgMgr_Event_ServiceDisconnectCB(void *arg, int status) __asm__("FUN_0822ab2c");

extern const char msg_noInst[] __asm__("s_08392154");
extern const char msg_discFailed[] __asm__("s_083921a8");
extern const char msg_aborted[] __asm__("s_08392200");
extern const char msg_discarded[] __asm__("s_08392258");

extern const char msg_badOut[] __asm__("s_08390f64");

static int sMCtrl_GetInstByGapHandle(struct MCtrl *m, int handle, struct MCtrl_inst **out, int *which)
{
    unsigned int i;
    int ret = 1;

    if (m != 0) {
        if (out == 0)
            CDispatcher_SendError2Router(m->owner, msg_badOut);
        else {
            register int b __asm__("r2"), c __asm__("r3");
            *out = 0;
            __asm__ ("" : "=r" (i), "+r" (c) : "0" (0), "r" (b), "r" (m->count));
            for (; i < m->count; i++) {
                if (m->inst[i].gapHandle1 == handle) {
                    *out = &m->inst[i];
                    i = m->count;
                    *which = 0;
                    ret = 0;
                } else if (m->inst[i].gapHandle2 == handle) {
                    *out = &m->inst[i];
                    i = m->count;
                    *which = 1;
                    ret = 0;
                }
            }
        }
    }
    return ret;
}

void MCtrl_GcfMsgMgr_Event_ServiceDisconnectCB(void *arg, int status)
{
    struct MCtrl_evData *d = arg;
    struct MCtrl_inst *inst = 0;
    int which = 0;

    if (d == 0)
        return;
    if (d->m != 0) {
        if (status == 1) {
            register int b __asm__("r2"), c __asm__("r3");
            __asm__ ("" : "=r" (b), "=r" (c));
            if (sMCtrl_GetInstByGapHandle(d->m, d->handle, &inst, &which) != 0) {
                CDispatcher_SendError2Router(d->m->owner, msg_noInst);
                MCtrlDump(d->m);
            } else {
                inst->f188 = 0;
                if (sMCtrl_Disconnect(d->m, inst, which) != 0)
                    CDispatcher_SendError2Router(d->m->owner, msg_discFailed);
            }
        } else if (status == 2)
            CDispatcher_SendWarning2Router(d->m->owner, msg_aborted);
        else
            CDispatcher_SendWarning2Router(d->m->owner, msg_discarded);
    }
    internStarRec_PAL_free(arg);
}
