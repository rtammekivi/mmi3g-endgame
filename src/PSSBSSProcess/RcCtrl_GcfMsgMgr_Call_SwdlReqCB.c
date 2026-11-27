/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct;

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
    char pada0[0xd4 - 0xa0];
    struct GCFStruct *swdlGcf;
};

struct RcCtrl {
    void *owner;
};

struct RcSwdlReqData {
    struct RcCtrl *rc;
    struct RcData *pRcData;
    struct GCFStruct *gcf;
    int mode;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int RcCtrl_SwDlFsm(struct RcCtrl *rc, struct RcData *pRcData, int cmd) __asm__("FUN_08104990");
int RcCtrl_SendGCFResp(struct RcCtrl *rc, struct GCFStruct *gcf, const char *name, const char *value) __asm__("FUN_08102de0");
void RcCtrl_GcfMsgMgr_Call_SwdlReqCB(void *pv, int cmd) __asm__("FUN_0811c06c");

extern const char str_rcCtrlError[] __asm__("s_08308480");
extern const char str_rcCtrlAborted[] __asm__("s_08308918");
extern const char msg_srRcData[] __asm__("s_083089a4");
extern const char msg_srServiceCfg[] __asm__("s_083089ec");
extern const char msg_srSwDlFsm[] __asm__("s_08308a40");
extern const char msg_srNotOpened[] __asm__("s_08308a7c");
extern const char msg_srHspConnected[] __asm__("s_08308ab8");
extern const char str_swdlReq[] __asm__("s_08308b00");
extern const char msg_srSendResp[] __asm__("s_08308b10");
extern const char msg_srAborted[] __asm__("s_08308b50");
extern const char msg_srDiscarded[] __asm__("s_08308b98");

void RcCtrl_GcfMsgMgr_Call_SwdlReqCB(void *pv, int cmd)
{
    struct RcSwdlReqData *pData = pv;

    if (pv == 0)
        return;
    if (pData->rc != 0) {
        if (cmd == 1) {
            if (pData->pRcData == 0)
                CDispatcher_SendError2Router(pData->rc->owner, msg_srRcData);
            else if (pData->pRcData->pServiceCfg == 0) {
                CDispatcher_SendInfo2Router(pData->rc->owner, msg_srServiceCfg);
                if (pData->mode != 0) {
                    if (RcCtrl_SwDlFsm(pData->rc, pData->pRcData, 5) != 0)
                        CDispatcher_SendError2Router(pData->rc->owner, msg_srSwDlFsm);
                }
            } else if (!(pData->pRcData->rc & 1))
                CDispatcher_SendError2Router(pData->rc->owner, msg_srNotOpened);
            else {
                pData->pRcData->swdlGcf = pData->gcf;
                if (pData->pRcData->hsp & 2) {
                    CDispatcher_SendInfo2Router(pData->rc->owner, msg_srHspConnected);
                    if (RcCtrl_SendGCFResp(pData->rc, pData->gcf, str_swdlReq, str_rcCtrlError) != 0)
                        CDispatcher_SendError2Router(pData->rc->owner, msg_srSwDlFsm);
                } else {
                    if (pData->mode == 1) {
                        if (RcCtrl_SwDlFsm(pData->rc, pData->pRcData, 2) != 0)
                            CDispatcher_SendError2Router(pData->rc->owner, msg_srSwDlFsm);
                    } else if (pData->mode == 2) {
                        if (RcCtrl_SwDlFsm(pData->rc, pData->pRcData, 3) != 0)
                            CDispatcher_SendError2Router(pData->rc->owner, msg_srSwDlFsm);
                    } else {
                        if (RcCtrl_SwDlFsm(pData->rc, pData->pRcData, 0) != 0)
                            CDispatcher_SendError2Router(pData->rc->owner, msg_srSwDlFsm);
                    }
                }
            }
        } else if (cmd == 2) {
            if (RcCtrl_SendGCFResp(pData->rc, pData->gcf, str_swdlReq, str_rcCtrlAborted) != 0)
                CDispatcher_SendError2Router(pData->rc->owner, msg_srSendResp);
            else
                pData->gcf = 0;
            CDispatcher_SendInfo2Router(pData->rc->owner, msg_srAborted);
        } else
            CDispatcher_SendInfo2Router(pData->rc->owner, msg_srDiscarded);
    }
    internStarRec_PAL_free(pData);
}
