/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_rre_invalid[] __asm__("s_0835f608");
extern const char s_rre_common[] __asm__("s_0835f630");
extern const char s_dre_resp[] __asm__("s_0835f65c");
extern const char s_des_common[] __asm__("s_0835f690");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int BssGap_RespCommon(void **call, const char *error) __asm__("FUN_081aa30c");

int BssGap_DoneRegisterEvents(void **call, const char *error) __asm__("FUN_081ab6e4");
int BssGap_DoneEnabledServicesSet(void **call, const char *error) __asm__("FUN_081ab758");

static int RespRegisterEvents(void **call, const char *error)
{
    int ok = 0;
    if (*call == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rre_invalid);
    else if (BssGap_RespCommon(call, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rre_common);
    else
        ok = 1;
    return ok;
}

int BssGap_DoneRegisterEvents(void **call, const char *error)
{
    int ok = 0;
    if (!RespRegisterEvents(call, error))
        CDispatcher_SendError2Router(bssgap.owner, s_dre_resp);
    else
        ok = 1;
    return ok;
}

int BssGap_DoneEnabledServicesSet(void **call, const char *error)
{
    int ok = 0;
    if (BssGap_RespCommon(call, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_des_common);
    else
        ok = 1;
    return ok;
}
