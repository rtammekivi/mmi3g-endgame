/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFMsgMgr_AbortSysCall(void *mgr, int id) __asm__("FUN_08048d90");

extern const char msg_invalid_param[] __asm__("s_08270920");
extern const char msg_invalid_type[] __asm__("s_08270964");
extern const char msg_not_found[] __asm__("s_0827099c");
extern const char msg_abort_failed[] __asm__("s_082709e0");

struct ObjectAccess {
    void *owner;
    int pad;
    void *gcfMsgMgr;
};

int sObjectAccess_Common_AbortCB(struct ObjectAccess *self, int *pCallGCFStruct) __asm__("FUN_0806b338");

int sObjectAccess_Common_AbortCB(struct ObjectAccess *self, int *pCallGCFStruct)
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
