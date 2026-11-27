/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct;

struct PCtrl_Owner {
    void *router;
};

struct PCtrl_Inst {
    int modem;
    char name[0x40];
    int type;
    char pad48[0xb8 - 0x48];
    int *service;
};

struct PCtrl_ConnectServiceData {
    struct PCtrl_Owner *owner;
    char name[0x40];
    char service[0x40];
    struct GCFStruct *gcf;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf) __asm__("FUN_08047c2c");
int PCtrl_GetInstByName(struct PCtrl_Owner *o, const char *name, struct PCtrl_Inst **inst) __asm__("FUN_0814029c");
int sPCtrl_Connect(struct PCtrl_Owner *o, const char *addr, const char *service, const char *name, int a, int b) __asm__("FUN_08141828");
int PCtrl_SendGCFResp(struct PCtrl_Owner *o, struct GCFStruct *gcf, const char *name, const char *value) __asm__("FUN_08149a3c");
void PCtrlDump(struct PCtrl_Owner *o) __asm__("FUN_081414bc");
void PCtrl_GcfMsgMgr_Call_ConnectServiceCB(void *pv, int cmd) __asm__("FUN_08142c40");

extern const char str_pcOk[] __asm__("s_0833638c");
extern const char str_pcError[] __asm__("s_0833625c");
extern const char str_pcAborted[] __asm__("s_083364ec");
extern const char str_result[] __asm__("s_08336490");
extern const char str_nullAddr[] __asm__("s_083387c8");
extern const char msg_csGetInst[] __asm__("s_08338e9c");
extern const char msg_csConnected[] __asm__("s_083390b0");
extern const char msg_csNotNad[] __asm__("s_083390f8");
extern const char msg_csNotModem[] __asm__("s_0833915c");
extern const char msg_csSendResp[] __asm__("s_083391a8");
extern const char msg_csAborted[] __asm__("s_083391fc");
extern const char msg_csDiscarded[] __asm__("s_08339254");

void PCtrl_GcfMsgMgr_Call_ConnectServiceCB(void *pv, int cmd)
{
    struct PCtrl_ConnectServiceData *d = pv;
    struct PCtrl_Inst *inst = 0;
    const char *result = str_pcError;

    if (pv == 0)
        return;
    if (d->owner != 0) {
        if (cmd == 1) {
            if (PCtrl_GetInstByName(d->owner, d->name, &inst) != 0) {
                CDispatcher_SendError2Router(d->owner->router, msg_csGetInst);
                PCtrlDump(d->owner);
            } else if (inst->service != 0) {
                CDispatcher_SendError2Router(d->owner->router, msg_csConnected);
                PCtrlDump(d->owner);
            } else if (inst->modem == 1) {
                if (inst->type == 1) {
                    if (sPCtrl_Connect(d->owner, str_nullAddr, d->service, d->name, -1, cmd) == 0)
                        result = str_pcOk;
                } else {
                    CDispatcher_SendError2Router(d->owner->router, msg_csNotNad);
                    PCtrlDump(d->owner);
                }
            } else {
                CDispatcher_SendError2Router(d->owner->router, msg_csNotModem);
                PCtrlDump(d->owner);
            }
            if (PCtrl_SendGCFResp(d->owner, d->gcf, str_result, result) != 0)
                CDispatcher_SendError2Router(d->owner->router, msg_csSendResp);
            else
                d->gcf = 0;
        } else if (cmd == 2) {
            if (PCtrl_SendGCFResp(d->owner, d->gcf, str_result, str_pcAborted) != 0)
                CDispatcher_SendError2Router(d->owner->router, msg_csSendResp);
            else
                d->gcf = 0;
            CDispatcher_SendInfo2Router(d->owner->router, msg_csAborted);
        } else
            CDispatcher_SendInfo2Router(d->owner->router, msg_csDiscarded);
    }
    if (d->gcf != 0)
        GCFStruct_FreeGCFStruct(d->gcf);
    internStarRec_PAL_free(d);
}
