/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapCall {
    void *call;
    void *timer;
};

struct BssGap {
    void *owner;
    char pad04[0x50c - 0x04];
    struct BssGapCall serviceList;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_timeout[] __asm__("s_0835d98c");
extern const char s_rl_invalid[] __asm__("s_08365774");
extern const char s_rl_stop[] __asm__("s_0836579c");
extern const char s_rl_params[] __asm__("s_083657cc");
extern const char s_rl_common[] __asm__("s_08365808");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int BSS_StopTimer(void *timer) __asm__("FUN_081a8f78");
int BssGap_AddServiceListParameters(void *gcf, int a, int b, int c, int d) __asm__("FUN_081af60c");
int BssGap_RespCommon(void *x, const char *error) __asm__("FUN_081aa30c");

int BssGap_RespServiceListGet(const char *error, int a, int b, int c, int d) __asm__("FUN_081af7dc");

int BssGap_RespServiceListGet(const char *error, int a, int b, int c, int d)
{
    struct BssGap *g = &bssgap;
    int ok = 0;

    if (g->serviceList.call == 0)
        CDispatcher_SendError2Router(g->owner, s_rl_invalid);
    else if (StarRec_PAL_strcmp(error, s_timeout) != 0 && BSS_StopTimer(g->serviceList.timer) == 0)
        CDispatcher_SendError2Router(g->owner, s_rl_stop);
    else if (!BssGap_AddServiceListParameters(bssgap.serviceList.call, a, b, c, d))
        CDispatcher_SendError2Router(bssgap.owner, s_rl_params);
    else if (BssGap_RespCommon(&bssgap.serviceList, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rl_common);
    else
        ok = 1;
    return ok;
}
