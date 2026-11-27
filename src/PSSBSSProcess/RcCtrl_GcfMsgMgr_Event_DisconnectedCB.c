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
    int gapHandle;
    char pada4[0xb0 - 0xa4];
    int reason;
};

struct RcCtrl {
    void *owner;
};

struct RcDisconnectedEvt {
    struct RcCtrl *rc;
    int handle;
    int reason;
    int type;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sRcCtrl_GetRcDataPtrBySvcHandle(struct RcCtrl *rc, int handle, int type, struct RcData **ppRcData) __asm__("FUN_0811bab4");
int sRcCtrl_Disconnect(struct RcCtrl *rc, struct RcData *pRcData, int service) __asm__("FUN_0811b848");
int RcCtrl_BSSServiceDisconnected_Call(struct RcCtrl *rc, int handle, int reason, int connected) __asm__("FUN_0811d868");
int RcCtrl_RcDisconnected_Event(struct RcCtrl *rc, struct RcData *pRcData) __asm__("FUN_0811fef0");
int RcCtrl_SwDlFsm(struct RcCtrl *rc, struct RcData *pRcData, int cmd) __asm__("FUN_08104990");
void RcCtrl_GcfMsgMgr_Event_DisconnectedCB(void *pEvt, int cmd) __asm__("FUN_0811c2a8");

extern const char msg_dcGetRcData[] __asm__("s_08308ce4");
extern const char msg_dcServiceCfg[] __asm__("s_08308d88");
extern const char msg_dcServiceType[] __asm__("s_08308ddc");
extern const char msg_dcDisconnect[] __asm__("s_08308e30");
extern const char msg_dcEvent[] __asm__("s_08308e84");
extern const char msg_dcAborted[] __asm__("s_08308ed8");
extern const char msg_dcDiscarded[] __asm__("s_08308f28");

void RcCtrl_GcfMsgMgr_Event_DisconnectedCB(void *pEvt, int cmd)
{
    struct RcDisconnectedEvt *evt = pEvt;
    struct RcData *pRcData = 0;

    if (pEvt == 0)
        return;
    if (evt->rc != 0) {
        if (cmd == 1) {
            if (sRcCtrl_GetRcDataPtrBySvcHandle(evt->rc, evt->handle, evt->type, &pRcData) != 0)
                CDispatcher_SendError2Router(evt->rc->owner, msg_dcGetRcData);
            else if (pRcData->pServiceCfg == 0)
                CDispatcher_SendError2Router(evt->rc->owner, msg_dcServiceCfg);
            else if (pRcData->pServiceCfg->type < 1 || pRcData->pServiceCfg->type > 4)
                CDispatcher_SendError2Router(evt->rc->owner, msg_dcServiceType);
            else {
                switch (pRcData->pServiceCfg->type) {
                case 1:
                    pRcData->hsp &= ~2;
                    break;
                case 2:
                    pRcData->hfp &= ~2;
                    break;
                case 3:
                    pRcData->spp &= ~2;
                    break;
                case 4:
                    pRcData->bths &= ~2;
                    break;
                }
                pRcData->reason = evt->reason;
                if (sRcCtrl_Disconnect(evt->rc, pRcData, pRcData->pServiceCfg->type) != 0)
                    CDispatcher_SendError2Router(evt->rc->owner, msg_dcDisconnect);
                else if (RcCtrl_BSSServiceDisconnected_Call(evt->rc, pRcData->gapHandle, pRcData->reason, 1) == 0) {
                    pRcData->gapHandle = -1;
                    RcCtrl_SwDlFsm(evt->rc, pRcData, 4);
                } else if (RcCtrl_RcDisconnected_Event(evt->rc, pRcData) != 0)
                    CDispatcher_SendError2Router(evt->rc->owner, msg_dcEvent);
            }
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(evt->rc->owner, msg_dcAborted);
        else
            CDispatcher_SendInfo2Router(evt->rc->owner, msg_dcDiscarded);
    }
    internStarRec_PAL_free(evt);
}
