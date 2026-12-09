/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcServiceCfg {
    int type;
};

struct RcFlags {
    unsigned int a : 1;
    unsigned int b : 1;
    unsigned int c : 1;
};

struct RcData {
    char pad0[0x88];
    struct RcServiceCfg *pServiceCfg;
    struct RcFlags f8c;
    struct RcFlags f90;
    struct RcFlags f94;
    struct RcFlags f98;
    struct RcFlags f9c;
    int gapHandle;
    int fa4;
    char pada8[0xf0 - 0xa8];
};

struct RcCtrl {
    void *owner;
    char pad4[4];
    unsigned int closing;
    void *mutex;
    unsigned int nRcData;
    struct RcData *rcData;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
int sRcCtrl_Disconnect(struct RcCtrl *rc, struct RcData *pRcData, int service) __asm__("FUN_0811b848");
int RcCtrl_DeInit(struct RcCtrl **handle) __asm__("FUN_08101e80");

extern const char msg_rsBadCmd[] __asm__("s_083092e4");
extern const char msg_rsMutexWait[] __asm__("s_08309324");
extern const char msg_rsMutexSignal[] __asm__("s_08309374");

void RcCtrl_GcfMsgMgr_Ctrl_ResetCB(struct RcCtrl *rc, unsigned int cmd) __asm__("FUN_0811c670");

void RcCtrl_GcfMsgMgr_Ctrl_ResetCB(struct RcCtrl *rc, unsigned int cmd)
{
    register struct RcCtrl *p __asm__("r2") = rc;
    unsigned int i = 0;

    if (rc == 0)
        return;
    if (cmd > 2) {
        CDispatcher_SendError2Router(rc->owner, msg_rsBadCmd);
        return;
    }
    if (rc->closing == 2) {
        for (; i < rc->nRcData; i++) {
            rc->rcData[i].pServiceCfg = 0;
            rc->rcData[i].fa4 = -1;
            rc->rcData[i].gapHandle = -1;
            rc->rcData[i].f9c.a = 0;
            rc->rcData[i].f8c.b = 0;
            rc->rcData[i].f8c.a = 0;
            rc->rcData[i].f8c.c = 0;
            rc->rcData[i].f90.b = 0;
            rc->rcData[i].f90.a = 0;
            rc->rcData[i].f90.c = 0;
            rc->rcData[i].f94.b = 0;
            rc->rcData[i].f94.a = 0;
            rc->rcData[i].f94.c = 0;
            rc->rcData[i].f98.b = 0;
            rc->rcData[i].f98.a = 0;
            rc->rcData[i].f98.c = 0;
        }
        if (StarRec_PAL_MutexWait(rc->mutex) != 0) {
            CDispatcher_SendError2Router(rc->owner, msg_rsMutexWait);
            return;
        }
        rc->closing = 0;
        if (StarRec_PAL_MutexSignal(rc->mutex) != 0)
            CDispatcher_SendError2Router(rc->owner, msg_rsMutexSignal);
    } else if (rc->closing == 1) {
        if (i < p->nRcData) do {
            if (rc->rcData[i].pServiceCfg != 0 && rc->rcData[i].f9c.a)
                sRcCtrl_Disconnect(rc, &rc->rcData[i], rc->rcData[i].pServiceCfg->type);
            i++;
        } while (i < rc->nRcData);
        RcCtrl_DeInit(&rc);
    }
}
