/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl_Inst {
    char pad0[0xb8];
    int *service;
    char padbc[0x104 - 0xbc];
    int gapHandle;
};

struct PCtrl {
    void *owner;
};

struct PCtrl_SimServiceRemoteDiscEvent {
    struct PCtrl *pc;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sPCtrl_GetInstBySvcType(struct PCtrl *pc, int type, struct PCtrl_Inst **pp) __asm__("FUN_0814032c");
int PCtrl_PhoneDisconnected_Event(struct PCtrl *pc, struct PCtrl_Inst *inst) __asm__("FUN_08146ba0");
int sPCtrl_Disconnect(struct PCtrl *pc, struct PCtrl_Inst *inst, int type, int *out) __asm__("FUN_08140394");
int PCtrl_BSSServiceDisconnected_Call(struct PCtrl *pc, int handle, int reason, int ok) __asm__("FUN_0814525c");
void PCtrlDump(struct PCtrl *pc) __asm__("FUN_081414bc");
void PCtrl_GcfMsgMgr_Event_SimServiceRemoteDiscCB(void *pEvt, int cmd) __asm__("FUN_08143338");

extern const char msg_srServiceCfg[] __asm__("s_083398d0");
extern const char msg_srPhoneDisc[] __asm__("s_0833992c");
extern const char msg_srDisconnect[] __asm__("s_08339984");
extern const char msg_srNoSap[] __asm__("s_083399d0");
extern const char msg_srAborted[] __asm__("s_08339a5c");
extern const char msg_srDiscarded[] __asm__("s_08339ab8");

void PCtrl_GcfMsgMgr_Event_SimServiceRemoteDiscCB(void *pEvt, int cmd)
{
    int err = 0;
    struct PCtrl_Inst *inst = 0;
    int handle = 0;
    int out = 0;
    struct PCtrl_SimServiceRemoteDiscEvent *e = pEvt;

    if (pEvt == 0)
        return;
    if (e->pc != 0) {
        if (cmd == 1) {
            sPCtrl_GetInstBySvcType(e->pc, 3, &inst);
            if (inst != 0) {
                if (inst->service == 0) {
                    CDispatcher_SendError2Router(e->pc->owner, msg_srServiceCfg);
                    PCtrlDump(e->pc);
                } else {
                    handle = inst->gapHandle;
                    if (PCtrl_PhoneDisconnected_Event(e->pc, inst) != 0)
                        CDispatcher_SendError2Router(e->pc->owner, msg_srPhoneDisc);
                    err = sPCtrl_Disconnect(e->pc, inst, 3, &out);
                    if (err != 0)
                        CDispatcher_SendError2Router(e->pc->owner, msg_srDisconnect);
                    if (PCtrl_BSSServiceDisconnected_Call(e->pc, handle, 1, err == 0) == 0)
                        inst->gapHandle = -1;
                }
            } else
                CDispatcher_SendInfo2Router(e->pc->owner, msg_srNoSap);
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(e->pc->owner, msg_srAborted);
        else
            CDispatcher_SendInfo2Router(e->pc->owner, msg_srDiscarded);
    }
    internStarRec_PAL_free(e);
}
