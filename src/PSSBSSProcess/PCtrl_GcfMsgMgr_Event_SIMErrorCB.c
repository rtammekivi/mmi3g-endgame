/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl_Inst {
    int f0;
    char name[0x40];
    int type;
    char pad48[0xb8 - 0x48];
    int *service;
    char padbc[0xdc - 0xbc];
    int powerMode;
    int power;
    char pade4[0xf8 - 0xe4];
    int opened;
    char padfc[0x100 - 0xfc];
    int model;
    int gapHandle;
    char pad108[0x138 - 0x108];
    char addr[0x14];
};

struct PCtrl {
    void *owner;
    char pad4[0x14 - 4];
    unsigned int count;
    struct PCtrl_Inst *inst;
    char pad1c[0x58 - 0x1c];
    int simError;
};

struct PCtrl_SIMErrorEvent {
    struct PCtrl *pc;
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
void PCtrl_GcfMsgMgr_Event_SIMErrorCB(void *pEvt, int cmd) __asm__("FUN_08143728");

extern const char str_off[] __asm__("d_083395b8");
extern const char msg_smServiceCfg[] __asm__("s_08339ddc");
extern const char msg_smPhoneDisc[] __asm__("s_08339e2c");
extern const char msg_smDisconnect[] __asm__("s_08339e78");
extern const char msg_smNotOpen[] __asm__("s_08339eb8");
extern const char msg_smNoNad[] __asm__("s_08339f2c");
extern const char msg_smCleared[] __asm__("s_08339fa4");
extern const char msg_smAborted[] __asm__("s_0833a018");
extern const char msg_smDiscarded[] __asm__("s_0833a068");

void PCtrl_GcfMsgMgr_Event_SIMErrorCB(void *pEvt, int cmd)
{
    struct PCtrl_SIMErrorEvent *e = pEvt;
    char addr[20];
    struct PCtrl_Inst *nad = 0;
    struct PCtrl_Inst *inst = 0;
    int out = 0;
    unsigned int i = 0;
    int err;
    int handle;
    int reason;

    if (pEvt == 0)
        return;
    if (e->pc != 0) {
        if (cmd == 1) {
            if (e->pc->simError == 1) {
                e->pc->simError = 0;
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
                        sPCtrl_GetInstBySvcType(e->pc, 3, &inst);
                        if (inst != 0) {
                            if (inst->service == 0) {
                                CDispatcher_SendError2Router(e->pc->owner, msg_smServiceCfg);
                                PCtrlDump(e->pc);
                            } else {
                                handle = inst->gapHandle;
                                reason = 4;
                                StarRec_PAL_strcpy(addr, inst->addr);
                                if (PCtrl_PhoneDisconnected_Event(e->pc, inst) != 0)
                                    CDispatcher_SendError2Router(e->pc->owner, msg_smPhoneDisc);
                                err = sPCtrl_Disconnect(e->pc, inst, 3, &out);
                                if (err != 0) {
                                    if (out == 1) {
                                        reason = 1;
                                        PCtrl_BssDeviceDisconnect_Call(e->pc, addr);
                                    } else
                                        CDispatcher_SendError2Router(e->pc->owner, msg_smDisconnect);
                                }
                                if (PCtrl_BSSServiceDisconnected_Call(e->pc, handle, reason, err == 0) == 0)
                                    inst->gapHandle = -1;
                            }
                        }
                        if (nad->model == -1) {
                            PCtrl_PhoneDeSelectModel_Call(e->pc, nad);
                            nad->model = 0;
                        }
                        if (nad->powerMode == 2) {
                            if (PCtrl_NetAccessSetPhonePower_Call(e->pc, str_off) != 0)
                                nad->power = 0;
                            else
                                nad->power = -1;
                        } else
                            nad->power = 0;
                    } else
                        CDispatcher_SendInfo2Router(e->pc->owner, msg_smNotOpen);
                    nad->power = 0;
                } else
                    CDispatcher_SendInfo2Router(e->pc->owner, msg_smNoNad);
            } else
                CDispatcher_SendInfo2Router(e->pc->owner, msg_smCleared);
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(e->pc->owner, msg_smAborted);
        else
            CDispatcher_SendInfo2Router(e->pc->owner, msg_smDiscarded);
    }
    internStarRec_PAL_free(e);
}
