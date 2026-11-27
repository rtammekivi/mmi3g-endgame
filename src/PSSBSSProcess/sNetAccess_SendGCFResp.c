/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct NetAccess {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");

extern const char msg_invalid[] __asm__("s_0834791c");
extern const char msg_appendFailed[] __asm__("s_0834794c");
extern const char msg_sendFailed[] __asm__("s_08347988");

int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");

int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value)
{
    int ret = 0;

    if (n == 0)
        ret = 1;
    else if (gcf == 0 || name == 0 || value == 0) {
        CDispatcher_SendError2Router(n->owner, msg_invalid);
        ret = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, name, value) != 0) {
        CDispatcher_SendError2Router(n->owner, msg_appendFailed);
        ret = 1;
    } else if (CDispatcher_SendGCFStruct2Router(n->owner, gcf) != 0) {
        CDispatcher_SendError2Router(n->owner, msg_sendFailed);
        ret = 1;
    }
    return ret;
}
