/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapCall {
    void *call;
    void *timer;
};

struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char msg_invalid[] __asm__("s_08364870");
extern const char msg_common[] __asm__("s_0836489c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BssGap_RespCommon(struct BssGapCall *c, const char *error) __asm__("FUN_081aa30c");

int BssGap_RespDeviceDisconnect(struct BssGapCall *c, const char *error) __asm__("FUN_081aeba8");

int BssGap_RespDeviceDisconnect(struct BssGapCall *c, const char *error)
{
    int ok = 0;

    if (c->call == 0)
        CDispatcher_SendError2Router(bssgap.owner, msg_invalid);
    else if (BssGap_RespCommon(c, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, msg_common);
    else
        ok = 1;
    return ok;
}
