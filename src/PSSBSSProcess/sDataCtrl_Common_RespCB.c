/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_RecvResp(void *mgr, void *resp) __asm__("FUN_080480e0");

extern const char msg_recv_failed[] __asm__("s_08261d30");

struct DataCtrl {
    void *owner;
    int pad[17];
    void *sysCallMgr;
    void *gcfMsgMgr;
};

int sDataCtrl_Common_RespCB(struct DataCtrl *self, void *pRespGCFStruct) __asm__("FUN_08061084");

int sDataCtrl_Common_RespCB(struct DataCtrl *self, void *pRespGCFStruct)
{
    int ret = 0;
    int r;

    if (self == 0)
        ret = 1;
    else {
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
