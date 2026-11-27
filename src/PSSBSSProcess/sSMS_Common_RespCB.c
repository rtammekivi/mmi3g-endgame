/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_RecvResp(void *mgr, void *resp) __asm__("FUN_080480e0");

extern const char msg_invalid_param[] __asm__("s_082af810");
extern const char msg_recv_failed[] __asm__("s_082af84c");

struct SMS {
    void *owner;
    int pad;
    void *sysCallMgr;
    void *gcfMsgMgr;
};

int sSMS_Common_RespCB(struct SMS *self, void *pRespGCFStruct) __asm__("FUN_08098738");

int sSMS_Common_RespCB(struct SMS *self, void *pRespGCFStruct)
{
    int ret = 0;
    int r;

    if (self == 0)
        ret = 1;
    else if (pRespGCFStruct == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_param);
    } else {
        r = SysCallMgr_RecvResp(self->sysCallMgr, pRespGCFStruct);
        if (r != 0) {
            if (r != 3) {
                ret = 1;
                CDispatcher_SendError2Router(self->owner, msg_recv_failed);
            }
        }
    }
    return ret;
}
