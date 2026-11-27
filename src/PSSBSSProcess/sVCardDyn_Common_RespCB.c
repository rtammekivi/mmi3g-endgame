/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_RecvResp(void *mgr, void *resp) __asm__("FUN_080480e0");

extern const char msg_invalid_param[] __asm__("s_082bd734");
extern const char msg_recv_failed[] __asm__("s_082bd774");

struct VCardDyn {
    void *owner;
    int pad;
    void *sysCallMgr;
    void *gcfMsgMgr;
};

int sVCardDyn_Common_RespCB(struct VCardDyn *self, void *pRespGCFStruct) __asm__("FUN_080a113c");

int sVCardDyn_Common_RespCB(struct VCardDyn *self, void *pRespGCFStruct)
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
