/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapHist {
    void *call;
    void *addrs;
    void *svcs;
};

struct BssGap {
    void *owner;
    char pad04[0x5c8 - 0x04];
    struct BssGapHist hist;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_ch_invalid[] __asm__("s_0835ec78");
extern const char s_ch_addrs[] __asm__("s_0835eca8");
extern const char s_ch_svcs[] __asm__("s_0835ece8");
extern const char s_ch_fv_addrs[] __asm__("s_0835ed28");
extern const char s_ch_fv_svcs[] __asm__("s_0835ed74");
extern const char s_ch_common[] __asm__("s_0835edc0");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int BssGap_RespCommon(void *x, const char *error) __asm__("FUN_081aa30c");

int BssGap_RespConnectionHistoryGet(const char *error) __asm__("FUN_081ab0d4");

int BssGap_RespConnectionHistoryGet(const char *error)
{
    int ok = 0;

    if (bssgap.hist.call == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ch_invalid);
    else if (bssgap.hist.addrs == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ch_addrs);
    else if (bssgap.hist.svcs == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ch_svcs);
    else if (GCFStruct_AppendFV(bssgap.hist.call, bssgap.hist.addrs) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ch_fv_addrs);
    else if (GCFStruct_AppendFV(bssgap.hist.call, bssgap.hist.svcs) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ch_fv_svcs);
    else if (BssGap_RespCommon(&bssgap.hist, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ch_common);
    else {
        bssgap.hist.addrs = 0;
        bssgap.hist.svcs = 0;
        ok = 1;
    }
    return ok;
}
