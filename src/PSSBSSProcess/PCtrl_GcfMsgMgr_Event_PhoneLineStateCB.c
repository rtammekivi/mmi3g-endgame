/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl_Inst {
    char pad0[0xb8];
    unsigned int *pServiceCfg;
    char padbc[0xc4 - 0xbc];
    int hfpSco;
    char padc8[0xd0 - 0xc8];
    int sppSco;
    char padd4[0xf8 - 0xd4];
    int opened;
    char padfc[0x108 - 0xfc];
    int ids[1];
};

struct PCtrl {
    void *owner;
    char pad04[0x4c - 0x04];
    void *scoQueue;
    long scoActive;
    long lineInfo;
};

struct PCtrl_ScoMsg {
    int cmd;
    struct PCtrl_Inst *pInstData;
    int retries;
};

struct PCtrl_LineStateEvent {
    struct PCtrl *owner;
    struct PCtrl_Inst *pInstData;
    unsigned int lineState;
    int lineInfo;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void *internStarRec_PAL_malloc(unsigned int size) __asm__("FUN_08047b68");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int StarRec_PAL_MsgQueueTrySend(void *q, void *msg, int prio) __asm__("FUN_08048c78");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int PCtrl_BssSppConnectSCO_Call(struct PCtrl *pc, struct PCtrl_Inst *inst, int *ids) __asm__("FUN_08145d04");
int PCtrl_BssSppDisconnectSCO_Call(struct PCtrl *pc, struct PCtrl_Inst *inst, int *ids) __asm__("FUN_08145e74");
int PhoneCtrl_SendEvntHandsfree(struct PCtrl *pc, struct PCtrl_Inst *inst, int connected) __asm__("FUN_0814a71c");
void PCtrl_GcfMsgMgr_Event_PhoneLineStateCB(void *pEvt, int cmd) __asm__("FUN_08143b5c");

extern const char msg_plsInst[] __asm__("s_0833a264");
extern const char msg_plsServiceCfg[] __asm__("s_0833a2b4");
extern const char msg_cnsInst[] __asm__("s_0833a314");
extern const char msg_cnsMalloc[] __asm__("s_0833a358");
extern const char msg_cnsSend[] __asm__("s_0833a3a8");
extern const char msg_plsSppDisconnect[] __asm__("s_0833a3f8");
extern const char msg_plsSppConnect[] __asm__("s_0833a44c");
extern const char msg_plsHandsfree[] __asm__("s_0833a49c");
extern const char msg_plsNotOpened[] __asm__("s_0833a4e8");
extern const char msg_plsLineState[] __asm__("s_0833a530");
extern const char msg_plsServiceType[] __asm__("s_0833a570");
extern const char msg_plsAborted[] __asm__("s_0833a5bc");
extern const char msg_plsDiscarded[] __asm__("s_0833a608");

static int sPCtrl_CreateNewSCOMsgQueueData(struct PCtrl *pc, struct PCtrl_Inst *pInstData, int cmd)
{
    struct PCtrl_ScoMsg *m;

    if (pc == 0)
        return 1;
    if (pInstData == 0) {
        CDispatcher_SendError2Router(pc->owner, msg_cnsInst);
        return 1;
    }
    m = internStarRec_PAL_malloc(sizeof(*m));
    if (m == 0) {
        CDispatcher_SendError2Router(pc->owner, msg_cnsMalloc);
        return 1;
    }
    StarRec_PAL_memset(m, 0, sizeof(*m));
    m->cmd = cmd;
    m->pInstData = pInstData;
    m->retries = 0;
    if (StarRec_PAL_MsgQueueTrySend(pc->scoQueue, m, 0) != 0) {
        internStarRec_PAL_free(m);
        CDispatcher_SendError2Router(pc->owner, msg_cnsSend);
        return 1;
    }
    return 0;
}

void PCtrl_GcfMsgMgr_Event_PhoneLineStateCB(void *pEvt, int cmd)
{
    struct PCtrl_LineStateEvent *e = pEvt;

    if (e == 0)
        return;
    if (e->owner != 0) {
        if (cmd == 1) {
            if (e->pInstData == 0)
                CDispatcher_SendError2Router(e->owner->owner, msg_plsInst);
            else if (e->pInstData->pServiceCfg == 0)
                CDispatcher_SendError2Router(e->owner->owner, msg_plsServiceCfg);
            else {
                switch (*e->pInstData->pServiceCfg) {
                case 1:
                    if (e->pInstData->opened == 0)
                        CDispatcher_SendError2Router(e->owner->owner, msg_plsNotOpened);
                    else {
                        switch (e->lineState) {
                        case 0:
                            e->owner->scoActive = e->lineState;
                            e->owner->lineInfo = e->lineInfo;
                            break;
                        case 1:
                            e->owner->scoActive = e->lineState;
                            e->owner->lineInfo = e->lineInfo;
                            if (e->pInstData->hfpSco == 0)
                                sPCtrl_CreateNewSCOMsgQueueData(e->owner, e->pInstData, 0);
                            break;
                        default:
                            CDispatcher_SendError2Router(e->owner->owner, msg_plsLineState);
                            break;
                        }
                    }
                    break;
                case 2:
                    if (e->pInstData->opened == 0)
                        CDispatcher_SendError2Router(e->owner->owner, msg_plsNotOpened);
                    else {
                        switch (e->lineState) {
                        case 0:
                            if (e->pInstData->sppSco == -1) {
                                if (PCtrl_BssSppDisconnectSCO_Call(e->owner, e->pInstData, e->pInstData->ids) != 0)
                                    CDispatcher_SendError2Router(e->owner->owner, msg_plsSppDisconnect);
                                else {
                                    e->pInstData->sppSco = 0;
                                    if (PhoneCtrl_SendEvntHandsfree(e->owner, e->pInstData, 0) != 0)
                                        CDispatcher_SendError2Router(e->owner->owner, msg_plsHandsfree);
                                }
                            }
                            break;
                        case 1:
                            if (e->pInstData->sppSco == 0) {
                                if (PCtrl_BssSppConnectSCO_Call(e->owner, e->pInstData, e->pInstData->ids) != 0)
                                    CDispatcher_SendError2Router(e->owner->owner, msg_plsSppConnect);
                                else {
                                    e->pInstData->sppSco = -1;
                                    if (PhoneCtrl_SendEvntHandsfree(e->owner, e->pInstData, 1) != 0)
                                        CDispatcher_SendError2Router(e->owner->owner, msg_plsHandsfree);
                                }
                            }
                            break;
                        default:
                            CDispatcher_SendError2Router(e->owner->owner, msg_plsLineState);
                            break;
                        }
                    }
                    break;
                case 4:
                    if (e->pInstData->opened == 0)
                        CDispatcher_SendError2Router(e->owner->owner, msg_plsNotOpened);
                    else if (e->lineState > 1)
                        CDispatcher_SendError2Router(e->owner->owner, msg_plsLineState);
                    break;
                default:
                    CDispatcher_SendError2Router(e->owner->owner, msg_plsServiceType);
                    break;
                }
            }
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(e->owner->owner, msg_plsAborted);
        else
            CDispatcher_SendInfo2Router(e->owner->owner, msg_plsDiscarded);
    }
    internStarRec_PAL_free(e);
}
