/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Gcf;

struct BssGapCall {
    struct Gcf *resp;
    void *timer;
    int mode;
};

struct BssGap {
    void *owner;
    void *cfg;
    void **dispatcher;
    char *devListFile;
    int bdmRefs;
    void *bdm;
    void *sdap;
    char pad1c[0x48 - 0x1c];
    struct BssGapCall diag;
};

extern struct BssGap bssgap __asm__("d_083b7f54");

extern const char s_dc_inval[] __asm__("s_0835dbac");
extern const char s_result[] __asm__("s_0835d298");
extern const char s_dc_append[] __asm__("s_0835dbe4");
extern const char s_dc_send[] __asm__("s_0835dc30");
extern const char s_cc_inval_comp[] __asm__("s_0835dc6c");
extern const char s_cc_inval_call[] __asm__("s_0835dc9c");
extern const char s_cc_busy[] __asm__("s_0835dccc");
extern const char s_DIAG_ERROR_BUSY[] __asm__("s_0835d3b0");
extern const char s_cc_resp[] __asm__("s_0835dcfc");
extern const char s_cc_create[] __asm__("s_0835dd28");
extern const char s_cc_mode[] __asm__("s_0835dd60");
extern const char s_cc_bdm_leave[] __asm__("s_0835dd9c");
extern const char s_DIAG_ERROR_SYSTEM[] __asm__("s_0835d454");
extern const char s_cc_closebdm[] __asm__("s_0835ddc8");
extern const char s_cc_bss_leave[] __asm__("s_0835ddf0");
extern const char s_DIAG_OK[] __asm__("s_0835d584");
extern const char s_cc_send[] __asm__("s_0835de1c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_AppendIdentFV(struct Gcf *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, struct Gcf *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(struct Gcf *gcf) __asm__("FUN_08047c2c");
int GCFStruct_CreateRespHeader(void *req, struct Gcf **resp) __asm__("FUN_080489a0");
int bt_diagStop(void) __asm__("FUN_081d78ac");
int BssGap_CloseBDM(void) __asm__("FUN_081a9828");
int BSS_LeaveDiagState(void) __asm__("FUN_081a8dc8");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");

int BssGap_RespDiagClose(struct Gcf **gcf, const char *result) __asm__("FUN_081aa120");
int BssGap_CallDiagCloseCB(struct BssGap *g, void *req) __asm__("FUN_081aa1b0");

int BssGap_RespDiagClose(struct Gcf **gcf, const char *result)
{
    int ret = 0;
    if (*gcf == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_dc_inval);
    else if (GCFStruct_AppendIdentFV(*gcf, s_result, result) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_dc_append);
    else if (CDispatcher_SendGCFStruct2Router(bssgap.owner, *gcf) != 0) {
        GCFStruct_FreeGCFStruct(*gcf);
        *gcf = 0;
        CDispatcher_SendError2Router(bssgap.owner, s_dc_send);
    } else {
        *gcf = 0;
        ret = 1;
    }
    return ret;
}

int BssGap_CallDiagCloseCB(struct BssGap *g, void *req)
{
    struct Gcf *resp;
    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_cc_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_cc_inval_call);
    else if (g->diag.resp != 0) {
        resp = 0;
        CDispatcher_SendInfo2Router(g->owner, s_cc_busy);
        if (GCFStruct_CreateRespHeader(req, &resp) != 0)
            CDispatcher_SendError2Router(g->owner, s_cc_create);
        else if (!BssGap_RespDiagClose(&resp, s_DIAG_ERROR_BUSY))
            CDispatcher_SendError2Router(g->owner, s_cc_resp);
    } else if (GCFStruct_CreateRespHeader(req, &g->diag.resp) != 0)
        CDispatcher_SendError2Router(g->owner, s_cc_create);
    else if (g->diag.mode == 0) {
        CDispatcher_SendError2Router(g->owner, s_cc_mode);
        BssGap_RespDiagClose(&g->diag.resp, s_DIAG_ERROR_SYSTEM);
    } else {
        g->diag.mode = 0;
        if (bt_diagStop() != 0) {
            CDispatcher_SendError2Router(g->owner, s_cc_bdm_leave);
            BssGap_RespDiagClose(&g->diag.resp, s_DIAG_ERROR_SYSTEM);
        } else if (!BssGap_CloseBDM()) {
            CDispatcher_SendError2Router(g->owner, s_cc_closebdm);
            BssGap_RespDiagClose(&g->diag.resp, s_DIAG_ERROR_SYSTEM);
        } else if (!BSS_LeaveDiagState()) {
            CDispatcher_SendError2Router(g->owner, s_cc_bss_leave);
            BssGap_RespDiagClose(&g->diag.resp, s_DIAG_ERROR_SYSTEM);
        } else if (!BssGap_RespDiagClose(&g->diag.resp, s_DIAG_OK))
            CDispatcher_SendError2Router(g->owner, s_cc_send);
    }
    BSS_Unlock();
    return 0;
}
