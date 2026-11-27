/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl_Owner {
    void *router;
};

struct PCtrl_Inst {
    char pad0[0xb8];
    int *service;
    char padbc[0xcc - 0xbc];
    int connected;
    char padd0[0x104 - 0xd0];
    int handle;
};

struct PCtrl_SppEvent {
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
void PCtrl_GcfMsgMgr_Event_SppDisconnectedCB(void *pEvt, int type) __asm__("FUN_081428a0");

extern const char msg_getInst[] __asm__("s_08338a90");
extern const char msg_invalidService[] __asm__("s_08338ae0");
extern const char msg_phoneDisc[] __asm__("s_08338b1c");
extern const char msg_disconnect[] __asm__("s_08338b70");
extern const char msg_aborted[] __asm__("s_08338bb8");
extern const char msg_discarded[] __asm__("s_08338c0c");

void PCtrl_GcfMsgMgr_Event_SppDisconnectedCB(void *pEvt, int type)
{
    struct PCtrl_SppEvent *e = pEvt;
    struct PCtrl_Inst *inst = 0;
    int handle = 0;
    int out = 0;
    int reason = 0;
    int err;

    if (pEvt == 0)
        return;
    if (e->owner != 0) {
        if (type == 1) {
            if (sPCtrl_GetInstBySvcHandle(e->owner, 2, e->svcHandle, &inst) != 0) {
                CDispatcher_SendError2Router(e->owner->router, msg_getInst);
                PCtrlDump(e->owner);
            } else if (inst->service == 0) {
                CDispatcher_SendError2Router(e->owner->router, msg_invalidService);
                PCtrlDump(e->owner);
            } else {
                if (PCtrl_PhoneDisconnected_Event(e->owner, inst) != 0)
                    CDispatcher_SendError2Router(e->owner->router, msg_phoneDisc);
                inst->connected = 0;
                reason = e->reason;
                handle = inst->handle;
                err = sPCtrl_Disconnect(e->owner, inst, 2, &out);
                if (err != 0)
                    CDispatcher_SendError2Router(e->owner->router, msg_disconnect);
                if (PCtrl_BSSServiceDisconnected_Call(e->owner, handle, reason, err == 0) == 0)
                    inst->handle = -1;
            }
        } else if (type == 2)
            CDispatcher_SendInfo2Router(e->owner->router, msg_aborted);
        else
            CDispatcher_SendInfo2Router(e->owner->router, msg_discarded);
    }
    internStarRec_PAL_free(e);
}
