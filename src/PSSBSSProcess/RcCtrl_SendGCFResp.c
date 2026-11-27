/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcCtrl {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int RcCtrl_SendGCFResp(struct RcCtrl *rc, void *gcf, const char *name, const char *value) __asm__("FUN_08102de0");

extern const char msg_rsGcf[] __asm__("s_082f158c");
extern const char msg_rsName[] __asm__("s_082f15c8");
extern const char msg_rsValue[] __asm__("s_082f1600");
extern const char msg_rsAppend[] __asm__("s_082f1638");
extern const char msg_rsSend[] __asm__("s_082f1680");

int RcCtrl_SendGCFResp(struct RcCtrl *rc, void *gcf, const char *name, const char *value)
{
    int failed = 0;

    if (rc == 0) {
        failed = 1;
    } else if (gcf == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_rsGcf);
    } else if (name == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_rsName);
    } else if (value == 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_rsValue);
    } else if (GCFStruct_AppendIdentFV(gcf, name, value) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_rsAppend);
    } else if (CDispatcher_SendGCFStruct2Router(rc->owner, gcf) != 0) {
        failed = 1;
        CDispatcher_SendError2Router(rc->owner, msg_rsSend);
    }
    return failed;
}
