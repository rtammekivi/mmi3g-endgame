/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl_Owner {
    void *router;
};

struct PCtrl_Inst {
    char pad0[0xb8];
    int *service;
    char padbc[0xd4 - 0xbc];
    int connected;
    char padd8[0x104 - 0xd8];
    int handle;
};

struct PCtrl_SapEvent {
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

void PCtrl_GcfMsgMgr_Event_SapDisconnectedCB(void *pEvt, int type) __asm__("FUN_08140c34");

extern const char msg_getInst[] __asm__("s_083366c8");
extern const char msg_invalidService[] __asm__("s_08336718");
extern const char msg_invalidType[] __asm__("s_08336754");
extern const char msg_phoneDisc[] __asm__("s_08336798");
extern const char msg_disconnect[] __asm__("s_083367ec");
extern const char msg_aborted[] __asm__("s_08336834");
extern const char msg_discarded[] __asm__("s_08336884");

void PCtrl_GcfMsgMgr_Event_SapDisconnectedCB(void *pEvt, int type)
{
    struct PCtrl_SapEvent *e = pEvt;
    struct PCtrl_Inst *inst = 0;
    int handle = 0;
    int out = 0;
    int reason = 0;
    int err;

    if (pEvt == 0)
        return;
    if (e->owner != 0) {
        if (type == 1) {
            if (sPCtrl_GetInstBySvcHandle(e->owner, 3, e->svcHandle, &inst) != 0)
                CDispatcher_SendError2Router(e->owner->router, msg_getInst);
            else if (inst->service == 0)
                CDispatcher_SendError2Router(e->owner->router, msg_invalidService);
            else if (*inst->service != 3)
                CDispatcher_SendError2Router(e->owner->router, msg_invalidType);
            else {
                if (PCtrl_PhoneDisconnected_Event(e->owner, inst) != 0)
                    CDispatcher_SendError2Router(e->owner->router, msg_phoneDisc);
                inst->connected = 0;
                reason = e->reason;
                handle = inst->handle;
                err = sPCtrl_Disconnect(e->owner, inst, 3, &out);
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
