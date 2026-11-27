/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl_Inst {
    int f0;
    char name[0x40];
    int type;
    char pad48[0x54 - 0x48];
    char phoneName[0x20];
    char pad74[0xb8 - 0x74];
    int *service;
    char padbc[0xdc - 0xbc];
    int powerMode;
    int power;
    char pade4[0xf8 - 0xe4];
    int opened;
    char padfc[0x100 - 0xfc];
    int model;
    int gapHandle;
    char pad108[0x14c - 0x108];
};

struct PCtrl {
    void *owner;
    char pad4[0x14 - 4];
    unsigned int count;
    struct PCtrl_Inst *inst;
    char pad1c[0x58 - 0x1c];
    int f58;
};

struct PCtrl_NADPowerEvent {
    struct PCtrl *pc;
    int state;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sPCtrl_GetInstBySvcType(struct PCtrl *pc, int type, struct PCtrl_Inst **pp) __asm__("FUN_0814032c");
int PCtrl_PhoneDisconnected_Event(struct PCtrl *pc, struct PCtrl_Inst *inst) __asm__("FUN_08146ba0");
int sPCtrl_Disconnect(struct PCtrl *pc, struct PCtrl_Inst *inst, int type, int *out) __asm__("FUN_08140394");
int PCtrl_BSSServiceDisconnected_Call(struct PCtrl *pc, int handle, int reason, int ok) __asm__("FUN_0814525c");
int PCtrl_PhoneSelectModel_Call(struct PCtrl *pc, struct PCtrl_Inst *inst, const char *model) __asm__("FUN_08144aec");
int PCtrl_PhoneDeSelectModel_Call(struct PCtrl *pc, struct PCtrl_Inst *inst) __asm__("FUN_0814774c");
int PCtrl_NetAccessSetPhonePower_Call(struct PCtrl *pc, const char *state) __asm__("FUN_081475dc");
void PCtrlDump(struct PCtrl *pc) __asm__("FUN_081414bc");
void PCtrl_GcfMsgMgr_Event_NADPowerCB(void *pEvt, int cmd) __asm__("FUN_08143450");

extern const char str_on[] __asm__("d_08339c3b+1");
extern const char msg_npServiceCfg[] __asm__("s_08339b14");
extern const char msg_npPhoneDisc[] __asm__("s_08339b64");
extern const char msg_npDisconnect[] __asm__("s_08339bb0");
extern const char msg_npPhoneDisc2[] __asm__("s_08339bf0");
extern const char msg_npNotOpened[] __asm__("s_08339c40");
extern const char msg_npNoNad[] __asm__("s_08339cbc");
extern const char msg_npAborted[] __asm__("s_08339d3c");
extern const char msg_npDiscarded[] __asm__("s_08339d8c");

void PCtrl_GcfMsgMgr_Event_NADPowerCB(void *pEvt, int cmd)
{
    struct PCtrl_NADPowerEvent *e = pEvt;
    int ret = 0;
    struct PCtrl_Inst *nad = 0;
    struct PCtrl_Inst *inst = 0;
    int out = 0;
    unsigned int i = 0;
    int handle;

    if (pEvt == 0)
        return;
    if (e->pc != 0) {
        if (cmd == 1) {
            if (e->pc->inst != 0) {
                for (i = 0; i < e->pc->count; i++) {
                    if (e->pc->inst[i].service != 0 && e->pc->inst[i].f0 == 0 && e->pc->inst[i].type == 1) {
                        nad = &e->pc->inst[i];
                        i = e->pc->count;
                    }
                }
            }
            if (nad != 0) {
                if (nad->opened == -1) {
                    if ((nad->powerMode == 3 || nad->powerMode == 0) && e->state == 2) {
                        if (PCtrl_PhoneSelectModel_Call(e->pc, nad, nad->phoneName) == 0) {
                            nad->powerMode = 2;
                            nad->model = -1;
                        }
                    } else if (nad->powerMode == 2 && (e->state == 3 || e->state == 4)) {
                        if (e->state == 4)
                            nad->power = -1;
                        if (nad->model == -1)
                            ret = PCtrl_PhoneDeSelectModel_Call(e->pc, nad);
                        if (ret == 0) {
                            nad->model = 0;
                            nad->powerMode = 3;
                            sPCtrl_GetInstBySvcType(e->pc, 3, &inst);
                            if (inst != 0) {
                                if (inst->service == 0) {
                                    CDispatcher_SendError2Router(e->pc->owner, msg_npServiceCfg);
                                    PCtrlDump(e->pc);
                                } else {
                                    handle = inst->gapHandle;
                                    if (PCtrl_PhoneDisconnected_Event(e->pc, inst) != 0)
                                        CDispatcher_SendError2Router(e->pc->owner, msg_npPhoneDisc);
                                    ret = sPCtrl_Disconnect(e->pc, inst, 3, &out);
                                    if (ret != 0)
                                        CDispatcher_SendError2Router(e->pc->owner, msg_npDisconnect);
                                    if (PCtrl_BSSServiceDisconnected_Call(e->pc, handle, 4, ret == 0) == 0)
                                        inst->gapHandle = -1;
                                }
                            }
                            sPCtrl_GetInstBySvcType(e->pc, 6, &inst);
                            if (inst != 0) {
                                if (inst->service == 0) {
                                    CDispatcher_SendError2Router(e->pc->owner, msg_npServiceCfg);
                                    PCtrlDump(e->pc);
                                } else {
                                    handle = inst->gapHandle;
                                    if (PCtrl_PhoneDisconnected_Event(e->pc, inst) != 0)
                                        CDispatcher_SendError2Router(e->pc->owner, msg_npPhoneDisc2);
                                    ret = sPCtrl_Disconnect(e->pc, inst, 6, &out);
                                    if (ret != 0)
                                        CDispatcher_SendError2Router(e->pc->owner, msg_npDisconnect);
                                    if (PCtrl_BSSServiceDisconnected_Call(e->pc, handle, 4, ret == 0) == 0)
                                        inst->gapHandle = -1;
                                }
                            }
                            if (nad->power == -1)
                                PCtrl_NetAccessSetPhonePower_Call(e->pc, str_on);
                            e->pc->f58 = 0;
                        }
                    }
                } else
                    CDispatcher_SendInfo2Router(e->pc->owner, msg_npNotOpened);
                nad->power = 0;
            } else
                CDispatcher_SendInfo2Router(e->pc->owner, msg_npNoNad);
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(e->pc->owner, msg_npAborted);
        else
            CDispatcher_SendInfo2Router(e->pc->owner, msg_npDiscarded);
    }
    internStarRec_PAL_free(e);
}
