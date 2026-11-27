/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Gcf;

struct BssGapDiag {
    struct Gcf *resp;
    int pad;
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
    struct BssGapDiag diag;
};

extern struct BssGap bssgap __asm__("d_083b7f54");

extern const char s_do_inval[] __asm__("s_0835d264");
extern const char s_result[] __asm__("s_0835d298");
extern const char s_do_append[] __asm__("s_0835d2a0");
extern const char s_do_send[] __asm__("s_0835d2ec");
extern const char s_cb_inval_comp[] __asm__("s_0835d328");
extern const char s_cb_inval_call[] __asm__("s_0835d354");
extern const char s_cb_busy[] __asm__("s_0835d384");
extern const char s_DIAG_ERROR_BUSY[] __asm__("s_0835d3b0");
extern const char s_cb_resp[] __asm__("s_0835d3c4");
extern const char s_cb_create[] __asm__("s_0835d3f0");
extern const char s_cb_inval_diag[] __asm__("s_0835d428");
extern const char s_DIAG_ERROR_SYSTEM[] __asm__("s_0835d454");
extern const char s_mode[] __asm__("s_0835d46c");
extern const char s_cb_getident[] __asm__("s_0835d474");
extern const char s_DIAG_ERROR_PARAM[] __asm__("s_0835d4c4");
extern const char s_DIAG_MODE_ANTENNA_STATUS[] __asm__("s_0835d4dc");
extern const char s_cb_inval_mode[] __asm__("s_0835d4fc");
extern const char s_ex_enter[] __asm__("s_0835d538");
extern const char s_ex_openbdm[] __asm__("s_0835d560");
extern const char s_DIAG_OK[] __asm__("s_0835d584");
extern const char s_ex_not_avail[] __asm__("s_0835d590");
extern const char s_DIAG_ERROR_NOT_SUPPORTED[] __asm__("s_0835d5c0");
extern const char s_DIAG_ERROR_NOT_ALLOWED[] __asm__("s_0835d5e0");
extern const char s_ex_not_allowed[] __asm__("s_0835d5fc");
extern const char s_ex_bdm_enter[] __asm__("s_0835d62c");
extern const char s_ex_resp[] __asm__("s_0835d654");
extern const char s_cb_exec[] __asm__("s_0835d67c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_CreateRespHeader(void *req, struct Gcf **resp) __asm__("FUN_080489a0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
unsigned int bt_diagStart(int diag, void *cfg) __asm__("FUN_081d77b4");
int BSS_EnterDiagState(void) __asm__("FUN_081a8d70");
int BSS_LeaveDiagState(void) __asm__("FUN_081a8dc8");
int BssGap_OpenBDM(void) __asm__("FUN_081a9898");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");

int BssGap_RespDiagOpen(struct Gcf **gcf, const char *result) __asm__("FUN_081a9ac4");
int BssGap_CallDiagOpenCB(struct BssGap *g, void *req) __asm__("FUN_081a9b54");

int BssGap_RespDiagOpen(struct Gcf **gcf, const char *result)
{
    int ret = 0;
    if (*gcf == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_do_inval);
    else if (GCFStruct_AppendIdentFV(*gcf, s_result, result) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_do_append);
    else if (CDispatcher_SendGCFStruct2Router(bssgap.owner, *gcf) != 0) {
        GCFStruct_FreeGCFStruct(*gcf);
        *gcf = 0;
        CDispatcher_SendError2Router(bssgap.owner, s_do_send);
    } else {
        *gcf = 0;
        ret = 1;
    }
    return ret;
}

static int ExecDiagOpen(struct BssGap *g, struct BssGapDiag *d)
{
    int ok = 0;
    const char *res = s_DIAG_ERROR_SYSTEM;
    switch (bt_diagStart(d->mode, g->cfg)) {
    case 0:
        if (!BSS_EnterDiagState()) {
            CDispatcher_SendError2Router(g->owner, s_ex_enter);
            d->mode = 0;
        } else if (!BssGap_OpenBDM()) {
            CDispatcher_SendError2Router(g->owner, s_ex_openbdm);
            BSS_LeaveDiagState();
            d->mode = 0;
        } else {
            res = s_DIAG_OK;
            ok = 1;
        }
        break;
    case 7:
        CDispatcher_SendInfo2Router(g->owner, s_ex_not_avail);
        res = s_DIAG_ERROR_NOT_SUPPORTED;
        d->mode = 0;
        ok = 1;
        break;
    case 8:
        res = s_DIAG_ERROR_NOT_ALLOWED;
        CDispatcher_SendInfo2Router(g->owner, s_ex_not_allowed);
        d->mode = 0;
        ok = 1;
        break;
    default:
        CDispatcher_SendError2Router(bssgap.owner, s_ex_bdm_enter);
        d->mode = 0;
        break;
    }
    if (!BssGap_RespDiagOpen(&d->resp, res)) {
        CDispatcher_SendError2Router(bssgap.owner, s_ex_resp);
        ok = 0;
    }
    return ok;
}

int BssGap_CallDiagOpenCB(struct BssGap *g, void *req)
{
    const char *mode = 0;
    struct Gcf *resp;
    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_cb_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_cb_inval_call);
    else if (g->diag.resp != 0) {
        resp = 0;
        CDispatcher_SendInfo2Router(g->owner, s_cb_busy);
        if (GCFStruct_CreateRespHeader(req, &resp) != 0)
            CDispatcher_SendError2Router(g->owner, s_cb_create);
        else if (!BssGap_RespDiagOpen(&resp, s_DIAG_ERROR_BUSY))
            CDispatcher_SendError2Router(g->owner, s_cb_resp);
    } else if (GCFStruct_CreateRespHeader(req, &g->diag.resp) != 0)
        CDispatcher_SendError2Router(g->owner, s_cb_create);
    else if (g->diag.mode != 0) {
        CDispatcher_SendError2Router(g->owner, s_cb_inval_diag);
        BssGap_RespDiagOpen(&g->diag.resp, s_DIAG_ERROR_SYSTEM);
    } else if (GCFStruct_GetIdentifier(req, s_mode, &mode) != 0) {
        CDispatcher_SendError2Router(g->owner, s_cb_getident);
        BssGap_RespDiagOpen(&g->diag.resp, s_DIAG_ERROR_PARAM);
    } else if (StarRec_PAL_strcmp(mode, s_DIAG_MODE_ANTENNA_STATUS) != 0) {
        CDispatcher_SendError2Router(g->owner, s_cb_inval_mode);
        BssGap_RespDiagOpen(&g->diag.resp, s_DIAG_ERROR_PARAM);
    } else {
        if (StarRec_PAL_strcmp(mode, s_DIAG_MODE_ANTENNA_STATUS) == 0)
            g->diag.mode = 1;
        if (!ExecDiagOpen(g, &g->diag))
            CDispatcher_SendError2Router(bssgap.owner, s_cb_exec);
    }
    BSS_Unlock();
    return 0;
}
