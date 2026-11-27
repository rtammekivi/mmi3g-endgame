/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFMsgMgr_AbortSysCall(void *mgr, int id) __asm__("FUN_08048d90");

extern const char msg_invalid_param[] __asm__("s_0826202c");
extern const char msg_invalid_type[] __asm__("s_0826206c");
extern const char msg_not_found[] __asm__("s_082620a0");
extern const char msg_abort_failed[] __asm__("s_082620e0");

struct DataCtrl {
    void *owner;
    int pad[17];
    void *sysCallMgr;
    void *gcfMsgMgr;
};

int sDataCtrl_Common_AbortCB(struct DataCtrl *self, int *pCallGCFStruct) __asm__("FUN_08061304");

int sDataCtrl_Common_AbortCB(struct DataCtrl *self, int *pCallGCFStruct)
{
    int ret = 0;
    int r;

    if (self == 0)
        ret = 1;
    else if (pCallGCFStruct == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_param);
    } else if (pCallGCFStruct[0] != 3) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_type);
    } else {
        r = GCFMsgMgr_AbortSysCall(self->gcfMsgMgr, pCallGCFStruct[2]);
        if (r != 0) {
            if (r == 5)
                CDispatcher_SendError2Router(self->owner, msg_not_found);
            else {
                ret = 1;
                CDispatcher_SendError2Router(self->owner, msg_abort_failed);
            }
        }
    }
    return ret;
}
