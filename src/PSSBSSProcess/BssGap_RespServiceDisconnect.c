/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapCall {
    void *call;
    void *timer;
};

struct BssGap {
    void *owner;
    char pad04[0x59c - 0x04];
    struct BssGapCall svcDisconnect;
    int svcDisconnectId;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_timeout[] __asm__("s_0835d98c");
extern const char s_sd_invalid[] __asm__("s_0835eaa4");
extern const char s_sd_stop[] __asm__("s_0835ead0");
extern const char s_reason[] __asm__("s_0835eb04");
extern const char s_sd_append[] __asm__("s_0835eb0c");
extern const char s_sd_common[] __asm__("s_0835eb64");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int BSS_StopTimer(void *timer) __asm__("FUN_081a8f78");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int BssGap_RespCommon(void *x, const char *error) __asm__("FUN_081aa30c");

int BssGap_RespServiceDisconnect(const char *error, const char *reason) __asm__("FUN_081aaf00");

int BssGap_RespServiceDisconnect(const char *error, const char *reason)
{
    struct BssGap *g = &bssgap;
    int ok = 0;

    if (g->svcDisconnect.call == 0)
        CDispatcher_SendError2Router(g->owner, s_sd_invalid);
    else if (StarRec_PAL_strcmp(error, s_timeout) != 0 && BSS_StopTimer(g->svcDisconnect.timer) == 0)
        CDispatcher_SendError2Router(g->owner, s_sd_stop);
    else if (GCFStruct_AppendIdentFV(bssgap.svcDisconnect.call, s_reason, reason) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_sd_append);
    else if (BssGap_RespCommon(&bssgap.svcDisconnect, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_sd_common);
    else {
        bssgap.svcDisconnectId = -1;
        ok = 1;
    }
    return ok;
}
