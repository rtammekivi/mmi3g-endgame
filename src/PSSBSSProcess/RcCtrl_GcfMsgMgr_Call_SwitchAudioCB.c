/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcServiceCfg {
    int type;
};

struct RcData {
    char pad0[0x88];
    struct RcServiceCfg *pServiceCfg;
    unsigned int hsp;
    unsigned int hfp;
    unsigned int spp;
    unsigned int bths;
    unsigned int rc;
};

struct RcCtrl {
    void *owner;
};

struct GCFStruct;

struct RcSwitchAudioData {
    struct RcCtrl *rc;
    struct RcData *pRcData;
    struct GCFStruct *gcf;
    int on;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf) __asm__("FUN_08047c2c");
int RcCtrl_BSSHSPDisconnectSCO_Call(struct RcCtrl *rc, struct RcData *pRcData, const char **ppResultOfReceiver) __asm__("FUN_0811df14");
int RcCtrl_BSSHSPConnectSCO_Call(struct RcCtrl *rc, struct RcData *pRcData, const char **ppResultOfReceiver) __asm__("FUN_0811dd64");
int RcCtrl_BSSHFPDisconnectSCO_Call(struct RcCtrl *rc, struct RcData *pRcData, const char **ppResultOfReceiver) __asm__("FUN_0811e84c");
int RcCtrl_BSSHFPConnectSCO_Call(struct RcCtrl *rc, struct RcData *pRcData, const char **ppResultOfReceiver) __asm__("FUN_0811e6a8");
int RcCtrl_BSSSPPDisconnectSCO_Call(struct RcCtrl *rc, struct RcData *pRcData, const char **ppResultOfReceiver) __asm__("FUN_0811f194");
int RcCtrl_BSSSPPConnectSCO_Call(struct RcCtrl *rc, struct RcData *pRcData, const char **ppResultOfReceiver) __asm__("FUN_0811eff0");
int RcCtrl_BthsDisconnectSCO_Call(struct RcCtrl *rc, struct RcData *pRcData, const char **ppResultOfReceiver) __asm__("FUN_0811fad8");
int RcCtrl_BthsConnectSCO_Call(struct RcCtrl *rc, struct RcData *pRcData, const char **ppResultOfReceiver) __asm__("FUN_0811f934");
int RcCtrl_AudioSwitched_Evnt(struct RcCtrl *rc, struct RcData *pRcData, int on) __asm__("FUN_0811fd84");
int RcCtrl_SendGCFResp(struct RcCtrl *rc, struct GCFStruct *gcf, const char *name, const char *value) __asm__("FUN_08102de0");
void RcCtrl_GcfMsgMgr_Call_SwitchAudioCB(void *pv, int cmd) __asm__("FUN_0811bd34");

extern const char str_rcCtrlError[] __asm__("s_08308480");
extern const char msg_saRcData[] __asm__("s_08308490");
extern const char msg_saServiceCfg[] __asm__("s_083084dc");
extern const char msg_saHspDisconnect[] __asm__("s_08308534");
extern const char msg_saHspConnect[] __asm__("s_08308584");
extern const char msg_saPhoneNotOpened[] __asm__("s_083085d0");
extern const char msg_saHfpDisconnect[] __asm__("s_08308610");
extern const char msg_saHfpConnect[] __asm__("s_08308660");
extern const char msg_saSppDisconnect[] __asm__("s_083086ac");
extern const char msg_saSppConnect[] __asm__("s_083086fc");
extern const char msg_saRemoteNotOpened[] __asm__("s_08308748");
extern const char msg_saBthsDisconnect[] __asm__("s_0830878c");
extern const char msg_saBthsConnect[] __asm__("s_083087dc");
extern const char msg_saServiceType[] __asm__("s_0830882c");
extern const char str_rcCtrlOk[] __asm__("s_08308874");
extern const char msg_saAudioSwitched[] __asm__("s_08308880");
extern const char str_result[] __asm__("s_083088cc");
extern const char msg_saSendResp[] __asm__("s_083088d4");
extern const char str_rcCtrlAborted[] __asm__("s_08308918");
extern const char msg_saAborted[] __asm__("s_08308928");
extern const char msg_saDiscarded[] __asm__("s_08308974");

void RcCtrl_GcfMsgMgr_Call_SwitchAudioCB(void *pv, int cmd)
{
    struct RcSwitchAudioData *pData = pv;
    const char *result = str_rcCtrlError;

    if (pv == 0)
        return;
    if (pData->rc != 0) {
        if (cmd == 1) {
            if (pData->pRcData == 0)
                CDispatcher_SendError2Router(pData->rc->owner, msg_saRcData);
            else if (pData->pRcData->pServiceCfg == 0)
                CDispatcher_SendError2Router(pData->rc->owner, msg_saServiceCfg);
            else {
                switch (pData->pRcData->pServiceCfg->type) {
                case 1:
                    if (!(pData->pRcData->rc & 1))
                        CDispatcher_SendError2Router(pData->rc->owner, msg_saPhoneNotOpened);
                    else {
                        if (pData->on == 0) {
                            if (pData->pRcData->hsp & 4) {
                                if (RcCtrl_BSSHSPDisconnectSCO_Call(pData->rc, pData->pRcData, &result) != 0)
                                    CDispatcher_SendError2Router(pData->rc->owner, msg_saHspDisconnect);
                                else
                                    pData->pRcData->hsp &= ~4;
                            }
                        } else {
                            if ((pData->pRcData->hsp & 4) == 0) {
                                if (RcCtrl_BSSHSPConnectSCO_Call(pData->rc, pData->pRcData, &result) != 0)
                                    CDispatcher_SendError2Router(pData->rc->owner, msg_saHspConnect);
                                else
                                    pData->pRcData->hsp |= 4;
                            }
                        }
                    }
                    break;
                case 2:
                    if (!(pData->pRcData->rc & 1))
                        CDispatcher_SendError2Router(pData->rc->owner, msg_saPhoneNotOpened);
                    else {
                        if (pData->on == 0) {
                            if (pData->pRcData->hfp & 4) {
                                if (RcCtrl_BSSHFPDisconnectSCO_Call(pData->rc, pData->pRcData, &result) != 0)
                                    CDispatcher_SendError2Router(pData->rc->owner, msg_saHfpDisconnect);
                                else
                                    pData->pRcData->hfp &= ~4;
                            }
                        } else {
                            if ((pData->pRcData->hfp & 4) == 0) {
                                if (RcCtrl_BSSHFPConnectSCO_Call(pData->rc, pData->pRcData, &result) != 0)
                                    CDispatcher_SendError2Router(pData->rc->owner, msg_saHfpConnect);
                                else
                                    pData->pRcData->hfp |= 4;
                            }
                        }
                    }
                    break;
                case 3:
                    if (!(pData->pRcData->rc & 1))
                        CDispatcher_SendError2Router(pData->rc->owner, msg_saRemoteNotOpened);
                    else {
                        if (pData->on == 0) {
                            if (pData->pRcData->spp & 4) {
                                if (RcCtrl_BSSSPPDisconnectSCO_Call(pData->rc, pData->pRcData, &result) != 0)
                                    CDispatcher_SendError2Router(pData->rc->owner, msg_saSppDisconnect);
                                else
                                    pData->pRcData->spp &= ~4;
                            }
                        } else {
                            if ((pData->pRcData->spp & 4) == 0) {
                                if (RcCtrl_BSSSPPConnectSCO_Call(pData->rc, pData->pRcData, &result) != 0)
                                    CDispatcher_SendError2Router(pData->rc->owner, msg_saSppConnect);
                                else
                                    pData->pRcData->spp |= 4;
                            }
                        }
                    }
                    break;
                case 4:
                    if (!(pData->pRcData->rc & 1))
                        CDispatcher_SendError2Router(pData->rc->owner, msg_saRemoteNotOpened);
                    else {
                        if (pData->on == 0) {
                            if (pData->pRcData->bths & 4) {
                                if (RcCtrl_BthsDisconnectSCO_Call(pData->rc, pData->pRcData, &result) != 0)
                                    CDispatcher_SendError2Router(pData->rc->owner, msg_saBthsDisconnect);
                                else
                                    pData->pRcData->bths &= ~4;
                            }
                        } else {
                            if ((pData->pRcData->bths & 4) == 0) {
                                if (RcCtrl_BthsConnectSCO_Call(pData->rc, pData->pRcData, &result) != 0)
                                    CDispatcher_SendError2Router(pData->rc->owner, msg_saBthsConnect);
                                else
                                    pData->pRcData->bths |= 4;
                            }
                        }
                    }
                    break;
                default:
                    CDispatcher_SendError2Router(pData->rc->owner, msg_saServiceType);
                    break;
                }
            }
            if (StarRec_PAL_strcmp(result, str_rcCtrlOk) == 0) {
                if (RcCtrl_AudioSwitched_Evnt(pData->rc, pData->pRcData, pData->on) != 0)
                    CDispatcher_SendError2Router(pData->rc->owner, msg_saAudioSwitched);
            }
            if (RcCtrl_SendGCFResp(pData->rc, pData->gcf, str_result, result) != 0)
                CDispatcher_SendError2Router(pData->rc->owner, msg_saSendResp);
            else
                pData->gcf = 0;
        } else if (cmd == 2) {
            if (RcCtrl_SendGCFResp(pData->rc, pData->gcf, str_result, str_rcCtrlAborted) != 0)
                CDispatcher_SendError2Router(pData->rc->owner, msg_saSendResp);
            else
                pData->gcf = 0;
            CDispatcher_SendInfo2Router(pData->rc->owner, msg_saAborted);
        } else
            CDispatcher_SendInfo2Router(pData->rc->owner, msg_saDiscarded);
    }
    if (pData->gcf != 0)
        GCFStruct_FreeGCFStruct(pData->gcf);
    internStarRec_PAL_free(pData);
}
