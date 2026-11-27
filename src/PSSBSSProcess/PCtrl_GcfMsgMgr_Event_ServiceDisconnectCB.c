/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl_Inst {
    int f0;
    char pad4[0x48 - 4];
    int disposition;
    char pad4c[0xb8 - 0x4c];
    int *service;
    char padbc[0x104 - 0xbc];
    int gapHandle;
    char pad108[0x134 - 0x108];
    int reason;
    char pad138[0x14c - 0x138];
};

struct PCtrl {
    void *owner;
    char pad4[0x14 - 4];
    unsigned int count;
    struct PCtrl_Inst *inst;
};

struct PCtrl_ServiceDisconnectEvent {
    struct PCtrl *pc;
    int gapHandle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int PCtrl_PhoneDisconnected_Event(struct PCtrl *pc, struct PCtrl_Inst *inst) __asm__("FUN_08146ba0");
int sPCtrl_Disconnect(struct PCtrl *pc, struct PCtrl_Inst *inst, int type, int *out) __asm__("FUN_08140394");
int PCtrl_BSSServiceDisconnected_Call(struct PCtrl *pc, int handle, int reason, int ok) __asm__("FUN_0814525c");
void PCtrlDump(struct PCtrl *pc) __asm__("FUN_081414bc");
void PCtrl_GcfMsgMgr_Event_ServiceDisconnectCB(void *pEvt, int cmd) __asm__("FUN_08142db8");

extern const char msg_sdGetInst[] __asm__("s_083392b0");
extern const char msg_sdServiceCfg[] __asm__("s_08339304");
extern const char msg_sdPhoneDisc[] __asm__("s_08339360");
extern const char msg_sdDisconnect[] __asm__("s_083393b8");
extern const char msg_sdAborted[] __asm__("s_08339410");
extern const char msg_sdDiscarded[] __asm__("s_08339468");

static int sPCtrl_GetInstByGapHandle(struct PCtrl *pc, int gapHandle, struct PCtrl_Inst **ppInst)
{
    int ret = 1;
    unsigned int i;

    if (ppInst != 0) {
        register int a __asm__("r1"), b __asm__("r2");
        __asm__ ("" : "=r" (a), "=r" (b));
        *ppInst = 0;
        __asm__ ("" : "=r" (i) : "0" (0), "r" (a), "r" (b), "r" (pc->count));
        for (; i < pc->count; i++) {
            if (pc->inst[i].gapHandle == gapHandle) {
                *ppInst = &pc->inst[i];
                i = pc->count;
                ret = 0;
            }
        }
    }
    return ret;
}

void PCtrl_GcfMsgMgr_Event_ServiceDisconnectCB(void *pEvt, int cmd)
{
    struct PCtrl_ServiceDisconnectEvent *e = pEvt;
    int err = 0;
    struct PCtrl_Inst *inst = 0;
    int out = 0;

    if (pEvt == 0)
        return;
    if (e->pc != 0) {
        if (cmd == 1) {
            if (sPCtrl_GetInstByGapHandle(e->pc, e->gapHandle, &inst) != 0) {
                CDispatcher_SendError2Router(e->pc->owner, msg_sdGetInst);
                PCtrlDump(e->pc);
            } else if (inst->service == 0) {
                CDispatcher_SendError2Router(e->pc->owner, msg_sdServiceCfg);
                PCtrlDump(e->pc);
            } else {
                if (inst->f0 == 0) {
                    if (PCtrl_PhoneDisconnected_Event(e->pc, inst) != 0) {
                        err = 1;
                        CDispatcher_SendError2Router(e->pc->owner, msg_sdPhoneDisc);
                    }
                }
                if (sPCtrl_Disconnect(e->pc, inst, *inst->service, &out) != 0) {
                    err = 1;
                    CDispatcher_SendError2Router(e->pc->owner, msg_sdDisconnect);
                }
                if (inst->disposition == 1)
                    PCtrl_BSSServiceDisconnected_Call(e->pc, e->gapHandle, inst->reason, !err);
            }
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(e->pc->owner, msg_sdAborted);
        else
            CDispatcher_SendInfo2Router(e->pc->owner, msg_sdDiscarded);
    }
    internStarRec_PAL_free(pEvt);
}
