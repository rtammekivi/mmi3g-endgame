/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapCall {
    void *call;
    void *timer;
};

struct BssGapCalls {
    char pad00[0x38];
    struct BssGapCall slot;
};

struct BssGap {
    void *owner;
};

extern struct BssGapCalls bssgap_calls __asm__("d_083b7075+0x105b");
extern struct BssGap bssgap __asm__("d_083b7075+0xedf");
extern const char s_timeout[] __asm__("s_0835d98c");
extern const char msg_invalid[] __asm__("s_0835e300");
extern const char msg_timer[] __asm__("s_0835e32c");
extern const char msg_common[] __asm__("s_0835e35c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int BSS_StopTimer(void *timer) __asm__("FUN_081a8f78");
int BssGap_RespCommon(void *x, const char *error) __asm__("FUN_081aa30c");

int BssGap_RespAccessibilitySet(const char *error) __asm__("FUN_081aa7c4");

int BssGap_RespAccessibilitySet(const char *error)
{
    struct BssGapCalls *c = &bssgap_calls;
    struct BssGap *g = &bssgap;
    int ok = 0;

    if (c->slot.call == 0)
        CDispatcher_SendError2Router(g->owner, msg_invalid);
    else if (StarRec_PAL_strcmp(error, s_timeout) != 0 && BSS_StopTimer(c->slot.timer) == 0)
        CDispatcher_SendError2Router(g->owner, msg_timer);
    else if (BssGap_RespCommon(&bssgap_calls.slot, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, msg_common);
    else
        ok = 1;
    return ok;
}
