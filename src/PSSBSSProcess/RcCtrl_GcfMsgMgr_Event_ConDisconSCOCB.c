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
};

struct RcCtrl {
    void *owner;
};

struct RcConDisconSCOEvt {
    struct RcCtrl *rc;
    int handle;
    int connected;
    int type;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int sRcCtrl_GetRcDataPtrBySvcHandle(struct RcCtrl *rc, int handle, int type, struct RcData **ppRcData) __asm__("FUN_0811bab4");
void RcCtrl_GcfMsgMgr_Event_ConDisconSCOCB(void *pEvt, int cmd) __asm__("FUN_0811c7fc");

extern const char msg_csGetRcData[] __asm__("s_083093c8");
extern const char msg_csServiceCfg[] __asm__("s_0830941c");
extern const char msg_csService[] __asm__("s_08309470");
extern const char msg_csAborted[] __asm__("s_083094b8");

void RcCtrl_GcfMsgMgr_Event_ConDisconSCOCB(void *pEvt, int cmd)
{
    struct RcConDisconSCOEvt *evt = pEvt;
    struct RcData *pRcData = 0;

    if (pEvt == 0)
        return;
    if (evt->rc != 0) {
        if (cmd == 1) {
            if (sRcCtrl_GetRcDataPtrBySvcHandle(evt->rc, evt->handle, evt->type, &pRcData) != 0)
                CDispatcher_SendError2Router(evt->rc->owner, msg_csGetRcData);
            else if (pRcData->pServiceCfg == 0)
                CDispatcher_SendError2Router(evt->rc->owner, msg_csServiceCfg);
            else {
                switch (pRcData->pServiceCfg->type) {
                case 1:
                    if (evt->connected == 1) {
                        if (!(pRcData->hsp & 4))
                            pRcData->hsp |= 4;
                    } else if (pRcData->hsp & 4)
                        pRcData->hsp &= ~4;
                    break;
                case 2:
                    if (evt->connected == 1) {
                        if (!(pRcData->hfp & 4))
                            pRcData->hfp |= 4;
                    } else if (pRcData->hfp & 4)
                        pRcData->hfp &= ~4;
                    break;
                case 3:
                    if (evt->connected == 1) {
                        if (!(pRcData->spp & 4))
                            pRcData->spp |= 4;
                    } else if (pRcData->spp & 4)
                        pRcData->spp &= ~4;
                    break;
                case 4:
                    if (evt->connected == 1) {
                        if (!(pRcData->bths & 4))
                            pRcData->bths |= 4;
                    } else if (pRcData->bths & 4)
                        pRcData->bths &= ~4;
                    break;
                default:
                    CDispatcher_SendError2Router(evt->rc->owner, msg_csService);
                    break;
                }
            }
        } else
            CDispatcher_SendInfo2Router(evt->rc->owner, msg_csAborted);
    }
    internStarRec_PAL_free(evt);
}
