/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcData {
    char pad0[0x88];
    void *pServiceCfg;
    unsigned int hsp;
    unsigned int hfp;
    unsigned int spp;
    unsigned int bths;
    unsigned int rc;
    char pada0[0xa4 - 0xa0];
    int handle;
};

struct RcCtrl {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int RcCtrl_RcClose_Call(struct RcCtrl *rc, struct RcData *pRcData) __asm__("FUN_0811d42c");
int RcCtrl_BSSHSPDisconnect_Call(struct RcCtrl *rc, struct RcData *pRcData) __asm__("FUN_0811dbe4");
int RcCtrl_BSSHFPDisconnect_Call(struct RcCtrl *rc, struct RcData *pRcData) __asm__("FUN_0811e508");
int RcCtrl_BSSSPPDisconnect_Call(struct RcCtrl *rc, struct RcData *pRcData) __asm__("FUN_0811ee50");
int RcCtrl_BthsDisconnect_Call(struct RcCtrl *rc, struct RcData *pRcData) __asm__("FUN_0811f794");
int RcCtrl_BSSHFPClose_Call(struct RcCtrl *rc, int handle) __asm__("FUN_0811e214");
int RcCtrl_BSSSPPClose_Call(struct RcCtrl *rc, int handle) __asm__("FUN_0811eb4c");
int RcCtrl_BthsClose_Call(struct RcCtrl *rc, int handle) __asm__("FUN_0811f4a0");
int sRcCtrl_Disconnect(struct RcCtrl *rc, struct RcData *pRcData, int service) __asm__("FUN_0811b848");

extern const char msg_badRcData[] __asm__("s_08307f48");
extern const char msg_badService[] __asm__("s_08307f7c");
extern const char msg_badState[] __asm__("s_08307fc0");

int sRcCtrl_Disconnect(struct RcCtrl *rc, struct RcData *pRcData, int service)
{
    int state = 1;
    int ret = 0;

    if (rc == 0)
        ret = 1;
    else if (pRcData == 0) {
        ret = 1;
        CDispatcher_SendError2Router(rc->owner, msg_badRcData);
    } else while (state != 0) {
        switch (state) {
        case 0:
            break;
        case 1:
            if (pRcData->rc & 1) {
                if (RcCtrl_RcClose_Call(rc, pRcData) == 0)
                    pRcData->rc &= ~1;
                else
                    ret = 1;
            }
            switch (service) {
            case 1:
                state = 2;
                break;
            case 2:
                state = 3;
                break;
            case 3:
                state = 4;
                break;
            case 4:
                state = 5;
                break;
            default:
                state = 0;
                ret = 1;
                CDispatcher_SendError2Router(rc->owner, msg_badService);
                break;
            }
            break;
        case 2:
            if (pRcData->hsp & 2) {
                if (RcCtrl_BSSHSPDisconnect_Call(rc, pRcData) != 0)
                    ret = 1;
            }
            pRcData->hsp &= ~2;
            pRcData->hsp &= ~4;
            pRcData->handle = -1;
            pRcData->hsp &= ~1;
            pRcData->pServiceCfg = 0;
            state = 0;
            break;
        case 3:
            if (pRcData->hfp & 2) {
                if (RcCtrl_BSSHFPDisconnect_Call(rc, pRcData) != 0)
                    ret = 1;
            }
            pRcData->hfp &= ~2;
            pRcData->hfp &= ~4;
            state = 6;
            break;
        case 4:
            if (pRcData->spp & 2) {
                if (RcCtrl_BSSSPPDisconnect_Call(rc, pRcData) != 0)
                    ret = 1;
            }
            pRcData->spp &= ~2;
            pRcData->spp &= ~4;
            state = 7;
            break;
        case 5:
            if (pRcData->bths & 2) {
                if (RcCtrl_BthsDisconnect_Call(rc, pRcData) != 0)
                    ret = 1;
            }
            pRcData->bths &= ~2;
            pRcData->bths &= ~4;
            state = 8;
            break;
        case 6:
            if (pRcData->hfp & 1) {
                if (RcCtrl_BSSHFPClose_Call(rc, pRcData->handle) != 0)
                    ret = 1;
            }
            pRcData->handle = -1;
            pRcData->hfp &= ~1;
            pRcData->hfp &= ~4;
            pRcData->pServiceCfg = 0;
            state = 0;
            break;
        case 7:
            if (pRcData->spp & 1) {
                if (RcCtrl_BSSSPPClose_Call(rc, pRcData->handle) != 0)
                    ret = 1;
            }
            pRcData->handle = -1;
            pRcData->spp &= ~1;
            pRcData->spp &= ~4;
            pRcData->pServiceCfg = 0;
            state = 0;
            break;
        case 8:
            if (pRcData->bths & 1) {
                if (RcCtrl_BthsClose_Call(rc, pRcData->handle) != 0)
                    ret = 1;
            }
            pRcData->handle = -1;
            pRcData->bths &= ~1;
            pRcData->bths &= ~4;
            pRcData->pServiceCfg = 0;
            state = 0;
            break;
        default:
            ret = 1;
            state = 0;
            CDispatcher_SendError2Router(rc->owner, msg_badState);
            break;
        }
    }
    return ret;
}
