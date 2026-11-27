/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFMsgMgr_AbortSysCall(void *mgr, int id) __asm__("FUN_08048d90");

extern const char msg_invalid_param[] __asm__("s_08241ff8");
extern const char msg_invalid_type[] __asm__("s_08242038");
extern const char msg_not_found[] __asm__("s_08242068");
extern const char msg_abort_failed[] __asm__("s_082420a8");

struct DmlMgr {
    void *owner;
    int pad[4];
    void *gcfMsgMgr;
};

int sDmlMgr_Common_AbortCB(struct DmlMgr *self, int *pCallGCFStruct) __asm__("FUN_0804c558");

int sDmlMgr_Common_AbortCB(struct DmlMgr *self, int *pCallGCFStruct)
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
