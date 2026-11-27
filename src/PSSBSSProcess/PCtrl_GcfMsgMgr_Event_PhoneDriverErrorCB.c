/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl_Inst {
    int f0;
    char pad4[0x48 - 4];
    int disposition;
    char pad4c[0xb8 - 0x4c];
    int *service;
    char padbc[0xdc - 0xbc];
    int powerMode;
    int power;
    char pade4[0x100 - 0xe4];
    int model;
    int gapHandle;
    char pad108[0x138 - 0x108];
    char addr[0x14];
};

struct PCtrl {
    void *owner;
    char pad4[0x58 - 4];
    int f58;
};

struct PCtrl_DriverErrorEvent {
    struct PCtrl *pc;
    struct PCtrl_Inst *inst;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int sPCtrl_GetInstBySvcType(struct PCtrl *pc, int type, struct PCtrl_Inst **pp) __asm__("FUN_0814032c");
int PCtrl_PhoneDisconnected_Event(struct PCtrl *pc, struct PCtrl_Inst *inst) __asm__("FUN_08146ba0");
int sPCtrl_Disconnect(struct PCtrl *pc, struct PCtrl_Inst *inst, int type, int *out) __asm__("FUN_08140394");
int PCtrl_BSSServiceDisconnected_Call(struct PCtrl *pc, int handle, int reason, int ok) __asm__("FUN_0814525c");
int PCtrl_BssDeviceDisconnect_Call(struct PCtrl *pc, const char *addr) __asm__("FUN_08149384");
int PCtrl_PhoneDeSelectModel_Call(struct PCtrl *pc, struct PCtrl_Inst *inst) __asm__("FUN_0814774c");
int PCtrl_NetAccessSetPhonePower_Call(struct PCtrl *pc, const char *state) __asm__("FUN_081475dc");
void PCtrlDump(struct PCtrl *pc) __asm__("FUN_081414bc");
void PCtrl_GcfMsgMgr_Event_PhoneDriverErrorCB(void *pEvt, int cmd) __asm__("FUN_08142f14");

extern const char str_off[] __asm__("d_083395b8");
extern const char msg_deServiceCfg[] __asm__("s_083394c4");
extern const char msg_dePhoneDisc[] __asm__("s_0833951c");
extern const char msg_deDisconnect[] __asm__("s_08339570");
extern const char msg_deDisconnect2[] __asm__("s_083395bc");
extern const char msg_deAborted[] __asm__("s_08339614");
extern const char msg_deDiscarded[] __asm__("s_08339668");

void PCtrl_GcfMsgMgr_Event_PhoneDriverErrorCB(void *pEvt, int cmd)
{
    struct PCtrl_DriverErrorEvent *e = pEvt;
    char addr[20];
    int reason = 3;
    int err = 0;
    int handle = 0;
    struct PCtrl_Inst *inst = 0;
    int out = 0;
    int type;

    if (pEvt == 0)
        return;
    if (e->pc != 0) {
        if (cmd == 1) {
            if (e->inst->service == 0) {
                CDispatcher_SendError2Router(e->pc->owner, msg_deServiceCfg);
                PCtrlDump(e->pc);
            } else if (e->inst->disposition == 0) {
                if (*e->inst->service == 4) {
                    sPCtrl_GetInstBySvcType(e->pc, 3, &inst);
                    if (inst != 0) {
                        if (inst->service == 0) {
                            CDispatcher_SendError2Router(e->pc->owner, msg_deServiceCfg);
                            PCtrlDump(e->pc);
                        } else {
                            handle = inst->gapHandle;
                            reason = 4;
                            StarRec_PAL_strcpy(addr, inst->addr);
                            if (PCtrl_PhoneDisconnected_Event(e->pc, inst) != 0)
                                CDispatcher_SendError2Router(e->pc->owner, msg_dePhoneDisc);
                            err = sPCtrl_Disconnect(e->pc, inst, 3, &out);
                            if (err != 0) {
                                if (out == 1) {
                                    reason = 1;
                                    PCtrl_BssDeviceDisconnect_Call(e->pc, addr);
                                } else
                                    CDispatcher_SendError2Router(e->pc->owner, msg_deDisconnect);
                            }
                            if (PCtrl_BSSServiceDisconnected_Call(e->pc, handle, reason, err == 0) == 0)
                                inst->gapHandle = -1;
                        }
                    }
                    sPCtrl_GetInstBySvcType(e->pc, 6, &inst);
                    if (inst != 0) {
                        if (inst->service == 0) {
                            CDispatcher_SendError2Router(e->pc->owner, msg_deServiceCfg);
                            PCtrlDump(e->pc);
                        } else {
                            handle = inst->gapHandle;
                            if (PCtrl_PhoneDisconnected_Event(e->pc, inst) != 0)
                                CDispatcher_SendError2Router(e->pc->owner, msg_dePhoneDisc);
                            err = sPCtrl_Disconnect(e->pc, inst, 6, &out);
                            if (err != 0)
                                CDispatcher_SendError2Router(e->pc->owner, msg_deDisconnect);
                            if (PCtrl_BSSServiceDisconnected_Call(e->pc, handle, 4, err == 0) == 0)
                                inst->gapHandle = -1;
                        }
                    }
                    if (e->inst->model == -1) {
                        PCtrl_PhoneDeSelectModel_Call(e->pc, e->inst);
                        e->inst->model = 0;
                    }
                    if (e->inst->powerMode == 2) {
                        if (PCtrl_NetAccessSetPhonePower_Call(e->pc, str_off) != 0)
                            e->inst->power = 0;
                        else
                            e->inst->power = -1;
                    } else
                        e->inst->power = 0;
                    e->pc->f58 = 0;
                }
            } else {
                if (e->inst->f0 == 0)
                    if (PCtrl_PhoneDisconnected_Event(e->pc, e->inst) != 0)
                        CDispatcher_SendError2Router(e->pc->owner, msg_dePhoneDisc);
                handle = e->inst->gapHandle;
                type = *e->inst->service;
                StarRec_PAL_strcpy(addr, e->inst->addr);
                if (sPCtrl_Disconnect(e->pc, e->inst, type, &out) != 0) {
                    err = 1;
                    if (type == 1 && out == 1) {
                        reason = 1;
                        PCtrl_BssDeviceDisconnect_Call(e->pc, addr);
                    } else
                        CDispatcher_SendError2Router(e->pc->owner, msg_deDisconnect2);
                }
                PCtrl_BSSServiceDisconnected_Call(e->pc, handle, reason, err == 0);
                e->inst->gapHandle = -1;
            }
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(e->pc->owner, msg_deAborted);
        else
            CDispatcher_SendInfo2Router(e->pc->owner, msg_deDiscarded);
    }
    internStarRec_PAL_free(e);
}
