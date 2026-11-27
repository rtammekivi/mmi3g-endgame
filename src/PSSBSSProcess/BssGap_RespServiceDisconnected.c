/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapCalls {
    char pad00[0x2c];
    void *call;
};

extern struct BssGapCalls bssgap_calls __asm__("d_083b7075+0x145b");
struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7075+0xedf");
extern char bssgap_common[] __asm__("d_083b7075+0x1487");
extern const char msg_invalid[] __asm__("s_0835eb94");
extern const char msg_common[] __asm__("s_0835ebc4");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BssGap_RespCommon(void *x, void *resp) __asm__("FUN_081aa30c");

int BssGap_RespServiceDisconnected(void *resp) __asm__("FUN_081aafcc");

int BssGap_RespServiceDisconnected(void *resp)
{
    struct BssGap *g = &bssgap;
    int ok = 0;

    if (bssgap_calls.call == 0)
        CDispatcher_SendError2Router(g->owner, msg_invalid);
    else if (BssGap_RespCommon(bssgap_common, resp) == 0)
        CDispatcher_SendError2Router(g->owner, msg_common);
    else
        ok = 1;
    return ok;
}
