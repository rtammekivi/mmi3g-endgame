/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapCall {
    void *call;
    void *timer;
};

struct BssGap {
    void *owner;
    char pad04[0x264 - 0x04];
    struct BssGapCall devList;
    void *names;
    void *addrs;
    void *cods;
    void *secs;
    void *conns;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_timeout[] __asm__("s_0835d98c");
extern const char s_dl_invalid[] __asm__("s_0835e4f4");
extern const char s_dl_stop[] __asm__("s_0835e51c");
extern const char s_dl_names[] __asm__("s_0835e54c");
extern const char s_dl_addrs[] __asm__("s_0835e580");
extern const char s_dl_cods[] __asm__("s_0835e5b8");
extern const char s_dl_secs[] __asm__("s_0835e5f8");
extern const char s_dl_conns[] __asm__("s_0835e630");
extern const char s_dl_fv_names[] __asm__("s_0835e66c");
extern const char s_dl_fv_addrs[] __asm__("s_0835e6ac");
extern const char s_dl_fv_cods[] __asm__("s_0835e6f0");
extern const char s_dl_fv_secs[] __asm__("s_0835e73c");
extern const char s_dl_fv_conns[] __asm__("s_0835e780");
extern const char s_dl_common[] __asm__("s_0835e7c8");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int BSS_StopTimer(void *timer) __asm__("FUN_081a8f78");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int BssGap_RespCommon(void *x, const char *error) __asm__("FUN_081aa30c");

int BssGap_RespDeviceListGet(const char *error) __asm__("FUN_081aaa14");

int BssGap_RespDeviceListGet(const char *error)
{
    struct BssGap *g = &bssgap;
    int ok = 0;

    if (g->devList.call == 0)
        CDispatcher_SendError2Router(g->owner, s_dl_invalid);
    else if (StarRec_PAL_strcmp(error, s_timeout) != 0 && BSS_StopTimer(g->devList.timer) == 0)
        CDispatcher_SendError2Router(g->owner, s_dl_stop);
    else if (bssgap.names == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_dl_names);
    else if (bssgap.addrs == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_dl_addrs);
    else if (bssgap.cods == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_dl_cods);
    else if (bssgap.secs == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_dl_secs);
    else if (bssgap.conns == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_dl_conns);
    else if (GCFStruct_AppendFV(bssgap.devList.call, bssgap.names) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_dl_fv_names);
    else if (GCFStruct_AppendFV(bssgap.devList.call, bssgap.addrs) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_dl_fv_addrs);
    else if (GCFStruct_AppendFV(bssgap.devList.call, bssgap.cods) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_dl_fv_cods);
    else if (GCFStruct_AppendFV(bssgap.devList.call, bssgap.secs) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_dl_fv_secs);
    else if (GCFStruct_AppendFV(bssgap.devList.call, bssgap.conns) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_dl_fv_conns);
    else if (BssGap_RespCommon(&bssgap.devList, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_dl_common);
    else {
        bssgap.names = 0;
        bssgap.addrs = 0;
        bssgap.cods = 0;
        bssgap.secs = 0;
        bssgap.conns = 0;
        ok = 1;
    }
    return ok;
}
