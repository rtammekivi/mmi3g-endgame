/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl {
    void *owner;
    char pad04[0x4c - 0x04];
    void *scoQueue;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_MsgQueueTrySend(void *q, void *msg, int prio) __asm__("FUN_08048c78");
int sPCtrl_CreateSCOMsgQueueData(struct PCtrl *pc, int *pMsgQueueData, int data) __asm__("FUN_08143940");

extern const char msg_csqInvalid[] __asm__("s_0833a0b8");
extern const char msg_csqSend[] __asm__("s_0833a0fc");

int sPCtrl_CreateSCOMsgQueueData(struct PCtrl *pc, int *pMsgQueueData, int data)
{
    int err = 1;

    if (pc != 0) {
        if (pMsgQueueData == 0)
            CDispatcher_SendError2Router(pc->owner, msg_csqInvalid);
        else {
            *pMsgQueueData = data;
            if (StarRec_PAL_MsgQueueTrySend(pc->scoQueue, pMsgQueueData, 0) != 0)
                CDispatcher_SendError2Router(pc->owner, msg_csqSend);
            else
                err = 0;
        }
    }
    return err;
}
