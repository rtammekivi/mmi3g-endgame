/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl_Inst {
    char pad0[0xc4];
    int hfpSco;
    char padc8[0x108 - 0xc8];
    int ids[1];
};

struct PCtrl {
    void *owner;
    char pad04[0x38 - 0x04];
    int maxConnectRetries;
    int maxDisconnectRetries;
    int connectTries;
    int f44;
    char pad48[0x4c - 0x48];
    void *scoQueue;
    int f50;
    int f54;
};

struct PCtrl_ScoMsg {
    int cmd;
    struct PCtrl_Inst *pInstData;
    int retries;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_MsgQueueReceive(void *q, struct PCtrl_ScoMsg **msg) __asm__("FUN_08047adc");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sPCtrl_CreateSCOMsgQueueData(struct PCtrl *pc, struct PCtrl_ScoMsg *pMsgQueueData, int data) __asm__("FUN_08143940");
int PCtrl_BSSHFPConnectSCO_Call(struct PCtrl *pc, struct PCtrl_Inst *inst, int *ids) __asm__("FUN_08145434");
int PCtrl_BSSHFPDisconnectSCO_Call(struct PCtrl *pc, struct PCtrl_Inst *inst, int *ids) __asm__("FUN_081455a4");
int PhoneCtrl_SendEvntHandsfree(struct PCtrl *pc, struct PCtrl_Inst *inst, int connected) __asm__("FUN_0814a71c");
int PCtrl_ProcessThread(struct PCtrl *pc) __asm__("FUN_0814399c");

extern const char msg_ptReceive[] __asm__("s_0833a148");
extern const char msg_ptInst[] __asm__("s_0833a18c");
extern const char msg_ptConnect[] __asm__("s_0833a1c8");
extern const char msg_ptDisconnect[] __asm__("s_0833a214");

int PCtrl_ProcessThread(struct PCtrl *pc)
{
    struct PCtrl_ScoMsg *msg = 0;
    struct PCtrl_ScoMsg *m = 0;
    int run = 1;
    int i;

    if (pc != 0) {
        do {
            if (StarRec_PAL_MsgQueueReceive(pc->scoQueue, &msg) != 0)
                CDispatcher_SendError2Router(pc->owner, msg_ptReceive);
            else {
                m = msg;
                if (m == 0)
                    run = 0;
                else if (m->pInstData == 0)
                    CDispatcher_SendError2Router(pc->owner, msg_ptInst);
                else switch (m->cmd) {
                case 0:
                    if (m->pInstData->hfpSco == 0) {
                        m->retries++;
                        if (pc->maxConnectRetries > m->retries) {
                            StarRec_PAL_msleep(200);
                            if (sPCtrl_CreateSCOMsgQueueData(pc, m, 0) == 0)
                                m = 0;
                        } else if (pc->f50 == 1 && (pc->f44 == 1 || (pc->f44 == 0 && pc->f54 == 0))) {
                            for (i = 0; i < pc->connectTries; i++) {
                                if (PCtrl_BSSHFPConnectSCO_Call(pc, m->pInstData, m->pInstData->ids) != 0)
                                    CDispatcher_SendError2Router(pc->owner, msg_ptConnect);
                                else {
                                    m->pInstData->hfpSco = -1;
                                    i = pc->connectTries;
                                    PhoneCtrl_SendEvntHandsfree(pc, m->pInstData, 1);
                                }
                            }
                        }
                    }
                    break;
                case 1:
                    if (m->pInstData->hfpSco == -1) {
                        m->retries++;
                        if (pc->maxDisconnectRetries > m->retries) {
                            StarRec_PAL_msleep(200);
                            if (sPCtrl_CreateSCOMsgQueueData(pc, m, 1) == 0)
                                m = 0;
                        } else if (pc->f50 == 0) {
                            if (PCtrl_BSSHFPDisconnectSCO_Call(pc, m->pInstData, m->pInstData->ids) != 0)
                                CDispatcher_SendError2Router(pc->owner, msg_ptDisconnect);
                            else {
                                m->pInstData->hfpSco = 0;
                                PhoneCtrl_SendEvntHandsfree(pc, m->pInstData, 0);
                            }
                        }
                    }
                    break;
                default:
                    run = 0;
                    break;
                }
            }
            if (m != 0) {
                internStarRec_PAL_free(m);
                m = 0;
            }
        } while (run == 1);
    }
    return 0;
}
