/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl_Owner {
    void *router;
};

struct PCtrl_Inst {
    int f0;
    char pad4[0xb8 - 4];
    int *service;
    char padbc[0xe4 - 0xbc];
    int dunHfp;
    int fe8;
    int dunSpp;
    char padf0[0x104 - 0xf0];
    int handle;
};

struct PCtrl_DunEvent {
    struct PCtrl_Owner *owner;
    int svcHandle;
    int reason;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sPCtrl_GetInstBySvcHandle(struct PCtrl_Owner *o, int type, int svc, struct PCtrl_Inst **inst) __asm__("FUN_08140840");
int PCtrl_PhoneDisconnected_Event(struct PCtrl_Owner *o, struct PCtrl_Inst *inst) __asm__("FUN_08146ba0");
int sPCtrl_Disconnect(struct PCtrl_Owner *o, struct PCtrl_Inst *inst, int type, int *out) __asm__("FUN_08140394");
int PCtrl_BSSServiceDisconnected_Call(struct PCtrl_Owner *o, int handle, int reason, int ok) __asm__("FUN_0814525c");
void PCtrlDump(struct PCtrl_Owner *o) __asm__("FUN_081414bc");
void PCtrl_GcfMsgMgr_Event_DunDisconnectedCB(void *pEvt, int type) __asm__("FUN_081416a0");

extern const char msg_ddGetInst[] __asm__("s_0833783c");
extern const char msg_ddService[] __asm__("s_083378d8");
extern const char msg_ddType[] __asm__("s_08337930");
extern const char msg_ddPhoneDisc[] __asm__("s_08337984");
extern const char msg_ddDisconnect[] __asm__("s_083379d8");
extern const char msg_ddAborted[] __asm__("s_08337a30");
extern const char msg_ddDiscarded[] __asm__("s_08337a80");

void PCtrl_GcfMsgMgr_Event_DunDisconnectedCB(void *pEvt, int type)
{
    struct PCtrl_DunEvent *e = pEvt;
    struct PCtrl_Inst *inst = 0;
    int handle = 0;
    int out = 0;
    int err = 0;
    int reason = 0;

    if (pEvt == 0)
        return;
    if (e->owner != 0) {
        if (type == 1) {
            if (sPCtrl_GetInstBySvcHandle(e->owner, 5, e->svcHandle, &inst) != 0)
                if (sPCtrl_GetInstBySvcHandle(e->owner, 6, e->svcHandle, &inst) != 0)
                    inst = 0;
            if (inst == 0) {
                CDispatcher_SendError2Router(e->owner->router, msg_ddGetInst);
                PCtrlDump(e->owner);
            } else if (inst->service == 0) {
                CDispatcher_SendError2Router(e->owner->router, msg_ddService);
                PCtrlDump(e->owner);
            } else if (*inst->service < 5 || *inst->service > 6) {
                CDispatcher_SendError2Router(e->owner->router, msg_ddType);
                PCtrlDump(e->owner);
            } else {
                if (inst->f0 == 0)
                    if (PCtrl_PhoneDisconnected_Event(e->owner, inst) != 0)
                        CDispatcher_SendError2Router(e->owner->router, msg_ddPhoneDisc);
                if (*inst->service == 5) {
                    reason = e->reason;
                    inst->dunHfp = 0;
                    handle = inst->handle;
                    err = sPCtrl_Disconnect(e->owner, inst, 5, &out);
                    if (err != 0)
                        CDispatcher_SendError2Router(e->owner->router, msg_ddDisconnect);
                } else if (*inst->service == 6) {
                    reason = e->reason;
                    inst->dunSpp = 0;
                    handle = inst->handle;
                    err = sPCtrl_Disconnect(e->owner, inst, 6, &out);
                    if (err != 0)
                        CDispatcher_SendError2Router(e->owner->router, msg_ddDisconnect);
                }
                if (PCtrl_BSSServiceDisconnected_Call(e->owner, handle, reason, err == 0) == 0)
                    inst->handle = -1;
            }
        } else if (type == 2)
            CDispatcher_SendInfo2Router(e->owner->router, msg_ddAborted);
        else
            CDispatcher_SendInfo2Router(e->owner->router, msg_ddDiscarded);
    }
    internStarRec_PAL_free(e);
}
