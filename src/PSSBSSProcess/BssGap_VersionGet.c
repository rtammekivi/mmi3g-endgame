/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGapCall {
    void *call;
    void *timer;
};

struct BssMsg {
    void (*fn)(void *arg);
    void *arg;
};

struct BssGap {
    void *owner;
    char pad04[0x84 - 0x04];
    struct BssGapCall version;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_empty[] __asm__("s_0835b3c0");
extern const char s_timeout[] __asm__("s_0835d98c");
extern const char s_vg_stop[] __asm__("s_0835ef40");
extern const char s_vg_invalid[] __asm__("s_0835ef6c");
extern const char s_sw_version[] __asm__("s_0835ef90");
extern const char s_vg_sw[] __asm__("s_0835ef9c");
extern const char s_stack_manufacturer[] __asm__("s_0835eff0");
extern const char s_vg_stack_man[] __asm__("s_0835f004");
extern const char s_stack_sw_version[] __asm__("s_0835f060");
extern const char s_vg_stack_sw[] __asm__("s_0835f074");
extern const char s_baseband_hw_version[] __asm__("s_0835f0d0");
extern const char s_vg_bb_hw[] __asm__("s_0835f0e4");
extern const char s_baseband_sw_version[] __asm__("s_0835f144");
extern const char s_vg_bb_sw[] __asm__("s_0835f158");
extern const char s_vg_common[] __asm__("s_0835f1b8");
extern const char s_tv_invalid[] __asm__("s_0835f1e0");
extern const char s_ev_msg[] __asm__("s_0835f208");
extern const char s_ev_ud[] __asm__("s_0835f234");
extern const char s_BC02[] __asm__("s_0835f258");
extern const char s_18[] __asm__("d_0835f25d+3");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_stack_sw[] __asm__("s_0835f278");
extern const char s_ESI[] __asm__("d_0835f294");
extern const char s_bb_hw[] __asm__("s_0835f298");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int BSS_StopTimer(void *timer) __asm__("FUN_081a8f78");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int BssGap_RespCommon(void *x, const char *error) __asm__("FUN_081aa30c");

int BssGap_RespVersionGet(const char *error, const char *sw, const char *stackMan, const char *stackSw,
                          const char *bbHw, const char *bbSw) __asm__("FUN_081ab2e0");
void BssGap_TimeoutVersionGet(void *ud) __asm__("FUN_081ab424");
void BssGap_ExecVersionGet(struct BssMsg *m) __asm__("FUN_081ab474");

int BssGap_RespVersionGet(const char *error, const char *sw, const char *stackMan, const char *stackSw,
                          const char *bbHw, const char *bbSw)
{
    int ok = 0;

    if (StarRec_PAL_strcmp(error, s_timeout) != 0 && BSS_StopTimer(bssgap.version.timer) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_vg_stop);
    else if (bssgap.version.call == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_vg_invalid);
    else if (GCFStruct_AppendStringFV(bssgap.version.call, s_sw_version, sw) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_vg_sw);
    else if (GCFStruct_AppendStringFV(bssgap.version.call, s_stack_manufacturer, stackMan) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_vg_stack_man);
    else if (GCFStruct_AppendStringFV(bssgap.version.call, s_stack_sw_version, stackSw) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_vg_stack_sw);
    else if (GCFStruct_AppendStringFV(bssgap.version.call, s_baseband_hw_version, bbHw) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_vg_bb_hw);
    else if (GCFStruct_AppendStringFV(bssgap.version.call, s_baseband_sw_version, bbSw) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_vg_bb_sw);
    else if (BssGap_RespCommon(&bssgap.version, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_vg_common);
    else
        ok = 1;
    return ok;
}

void BssGap_TimeoutVersionGet(void *ud)
{
    if (ud != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_tv_invalid);
    else
        BssGap_RespVersionGet(s_timeout, s_empty, s_empty, s_empty, s_empty, s_empty);
}

void BssGap_ExecVersionGet(struct BssMsg *m)
{
    if (m == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_ev_msg);
    else if (m->arg != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_ev_ud);
    else
        BssGap_RespVersionGet(s_GAP_ERROR_NONE, s_stack_sw, s_ESI, s_bb_hw, s_BC02, s_18);
}
