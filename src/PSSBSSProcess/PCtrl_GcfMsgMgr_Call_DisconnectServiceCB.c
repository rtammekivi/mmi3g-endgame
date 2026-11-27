/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct;

struct PCtrl_Owner {
    void *router;
};

struct PCtrl_Inst {
    char pad0[0xb8];
    int *service;
};

struct PCtrl_DisconnectServiceData {
    struct PCtrl_Owner *owner;
    char name[0x40];
    struct GCFStruct *gcf;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf) __asm__("FUN_08047c2c");
int PCtrl_GetInstByName(struct PCtrl_Owner *o, const char *name, struct PCtrl_Inst **inst) __asm__("FUN_0814029c");
int sPCtrl_Disconnect(struct PCtrl_Owner *o, struct PCtrl_Inst *inst, int type, int *out) __asm__("FUN_08140394");
int PCtrl_SendGCFResp(struct PCtrl_Owner *o, struct GCFStruct *gcf, const char *name, const char *value) __asm__("FUN_08149a3c");
void PCtrlDump(struct PCtrl_Owner *o) __asm__("FUN_081414bc");
void PCtrl_GcfMsgMgr_Call_DisconnectServiceCB(void *pv, int cmd) __asm__("FUN_08142af8");

extern const char str_pcOk[] __asm__("s_0833638c");
extern const char str_pcError[] __asm__("s_0833625c");
extern const char str_pcAborted[] __asm__("s_083364ec");
extern const char str_result[] __asm__("s_08336490");
extern const char msg_dsGetInst[] __asm__("s_08338e9c");
extern const char msg_dsServiceCfg[] __asm__("s_08338ee8");
extern const char msg_dsDisconnect[] __asm__("s_08338f40");
extern const char msg_dsSendResp[] __asm__("s_08338f98");
extern const char msg_dsAborted[] __asm__("s_08338ff0");
extern const char msg_dsDiscarded[] __asm__("s_08339050");

void PCtrl_GcfMsgMgr_Call_DisconnectServiceCB(void *pv, int cmd)
{
    struct PCtrl_DisconnectServiceData *d = pv;
    struct PCtrl_Inst *inst = 0;
    int out = 0;
    const char *result = str_pcError;

    if (pv == 0)
        return;
    if (d->owner != 0) {
        if (cmd == 1) {
            if (PCtrl_GetInstByName(d->owner, d->name, &inst) != 0) {
                CDispatcher_SendError2Router(d->owner->router, msg_dsGetInst);
                PCtrlDump(d->owner);
            } else if (inst->service == 0) {
                CDispatcher_SendError2Router(d->owner->router, msg_dsServiceCfg);
                PCtrlDump(d->owner);
            } else if (sPCtrl_Disconnect(d->owner, inst, *inst->service, &out) != 0)
                CDispatcher_SendError2Router(d->owner->router, msg_dsDisconnect);
            else
                result = str_pcOk;
            if (PCtrl_SendGCFResp(d->owner, d->gcf, str_result, result) != 0)
                CDispatcher_SendError2Router(d->owner->router, msg_dsSendResp);
            else
                d->gcf = 0;
        } else if (cmd == 2) {
            if (PCtrl_SendGCFResp(d->owner, d->gcf, str_result, str_pcAborted) != 0)
                CDispatcher_SendError2Router(d->owner->router, msg_dsSendResp);
            else
                d->gcf = 0;
            CDispatcher_SendInfo2Router(d->owner->router, msg_dsAborted);
        } else
            CDispatcher_SendInfo2Router(d->owner->router, msg_dsDiscarded);
    }
    if (d->gcf != 0)
        GCFStruct_FreeGCFStruct(d->gcf);
    internStarRec_PAL_free(d);
}
