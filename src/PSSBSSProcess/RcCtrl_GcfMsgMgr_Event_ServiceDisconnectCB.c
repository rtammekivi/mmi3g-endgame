/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcServiceCfg {
    int type;
};

struct RcData {
    char pad0[0x88];
    struct RcServiceCfg *pServiceCfg;
    char pad8c[0xa0 - 0x8c];
    int gapHandle;
    char pada4[0xb0 - 0xa4];
    int reason;
    char padb4[0xf0 - 0xb4];
};

struct RcCtrl {
    void *owner;
    char pad4[0x10 - 4];
    unsigned int nRcData;
    struct RcData *rcData;
};

struct RcServiceDisconnectEvt {
    struct RcCtrl *rc;
    int gapHandle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sRcCtrl_Disconnect(struct RcCtrl *rc, struct RcData *pRcData, int service) __asm__("FUN_0811b848");
int RcCtrl_BSSServiceDisconnected_Call(struct RcCtrl *rc, int handle, int reason, int connected) __asm__("FUN_0811d868");
int RcCtrl_RcDisconnected_Event(struct RcCtrl *rc, struct RcData *pRcData) __asm__("FUN_0811fef0");
int sRcCtrl_SlotSetState(struct RcCtrl *rc, struct RcData *slot, int state) __asm__("FUN_08104990");
void RcCtrl_GcfMsgMgr_Event_ServiceDisconnectCB(void *pEvt, int cmd) __asm__("FUN_0811bb2c");

extern const char msg_sdGetRcData[] __asm__("s_0830803c");
extern const char msg_sdServiceCfg[] __asm__("s_08308094");
extern const char msg_sdDisconnectCall[] __asm__("s_083080ec");
extern const char msg_sdDisconnect[] __asm__("s_08308148");
extern const char msg_sdAborted[] __asm__("s_08308194");
extern const char msg_sdDiscarded[] __asm__("s_083081f0");

static int sRcCtrl_GetRcDataPtrByGapHandle(struct RcCtrl *rc, int gapHandle, struct RcData **ppRcData)
{
    int ret = 1;
    unsigned int i;

    if (rc != 0) {
        register int a __asm__("r1"), b __asm__("r2");
        __asm__ ("" : "=r" (a), "=r" (b));
        *ppRcData = 0;
        __asm__ ("" : "=r" (i) : "0" (0), "r" (a), "r" (b), "r" (rc->nRcData));
        for (; i < rc->nRcData; i++) {
            if (rc->rcData[i].gapHandle == gapHandle) {
                *ppRcData = &rc->rcData[i];
                i = rc->nRcData;
                ret = 0;
            }
        }
    }
    return ret;
}

void RcCtrl_GcfMsgMgr_Event_ServiceDisconnectCB(void *pEvt, int cmd)
{
    struct RcServiceDisconnectEvt *e = pEvt;
    int ret = 0;
    struct RcData *pRcData = 0;

    if (pEvt == 0)
        return;
    if (e->rc != 0) {
        if (cmd == 1) {
            if (sRcCtrl_GetRcDataPtrByGapHandle(e->rc, e->gapHandle, &pRcData) != 0)
                CDispatcher_SendError2Router(e->rc->owner, msg_sdGetRcData);
            else if (pRcData->pServiceCfg == 0)
                CDispatcher_SendError2Router(e->rc->owner, msg_sdServiceCfg);
            else {
                if (sRcCtrl_Disconnect(e->rc, pRcData, pRcData->pServiceCfg->type) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->rc->owner, msg_sdDisconnectCall);
                }
                if (RcCtrl_BSSServiceDisconnected_Call(e->rc, e->gapHandle, pRcData->reason, ret ^ 1) == 0)
                    pRcData->gapHandle = -1;
                if (RcCtrl_RcDisconnected_Event(e->rc, pRcData) != 0)
                    CDispatcher_SendError2Router(e->rc->owner, msg_sdDisconnect);
                else
                    sRcCtrl_SlotSetState(e->rc, pRcData, 4);
            }
        } else if (cmd == 2)
            CDispatcher_SendInfo2Router(e->rc->owner, msg_sdAborted);
        else
            CDispatcher_SendInfo2Router(e->rc->owner, msg_sdDiscarded);
    }
    internStarRec_PAL_free(pEvt);
}
