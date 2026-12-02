/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(struct BssMsg *m);
    void *arg;
};


struct BssGap {
    void *owner;
    void *cfg;
    void **dispatcher;
    char *devListFile;
    int bdmRefs;
    void *bdm;
    void *sdap;
    int state;
    int f20;
    char pad24[0x40 - 0x24];
    int resetOngoing;
    char pad44[0x1ac - 0x44];
    struct BssMsg accMsg;
    void *accCall;
    void *accTimer;
    int accMode;
    struct BssMsg secMsg;
    void *secCall;
    void *secTimer;
    int secA;
    int secB;
    void *roleCall;
    void *linkCall;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");

extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_dl_fail[] __asm__("s_08361368");
extern const char s_cl_inval_comp[] __asm__("s_0836139c");
extern const char s_cl_inval_call[] __asm__("s_083613d0");
extern const char s_cl_busy[] __asm__("s_08361404");
extern const char s_cl_reset[] __asm__("s_08361438");
extern const char s_cl_create[] __asm__("s_08361480");
extern const char s_cl_hci[] __asm__("s_083614bc");
extern const char s_in_mss[] __asm__("s_083614f8");
extern const char s_cl_get_in_mss[] __asm__("s_08361514");
extern const char s_out_mss[] __asm__("s_0836157c");
extern const char s_cl_get_out_mss[] __asm__("s_0836159c");
extern const char s_MSS_ALLOWED[] __asm__("s_08361604");
extern const char s_MSS_NOT_ALLOWED[] __asm__("s_08361628");
extern const char s_cl_val_in_mss[] __asm__("s_08361650");
extern const char s_cl_val_out_mss[] __asm__("s_083616a8");
extern const char s_in_hold[] __asm__("s_08361700");
extern const char s_cl_get_in_hold[] __asm__("s_08361714");
extern const char s_out_hold[] __asm__("s_08361770");
extern const char s_cl_get_out_hold[] __asm__("s_08361784");
extern const char s_HOLD_ON[] __asm__("s_083617e0");
extern const char s_HOLD_OFF[] __asm__("s_083617f8");
extern const char s_cl_val_in_hold[] __asm__("s_08361810");
extern const char s_cl_val_out_hold[] __asm__("s_0836185c");
extern const char s_in_sniff[] __asm__("s_083618a8");
extern const char s_cl_get_in_sniff[] __asm__("s_083618bc");
extern const char s_out_sniff[] __asm__("s_08361918");
extern const char s_cl_get_out_sniff[] __asm__("s_0836192c");
extern const char s_SNIFF_ON[] __asm__("s_0836198c");
extern const char s_SNIFF_OFF[] __asm__("s_083619a4");
extern const char s_cl_val_in_sniff[] __asm__("s_083619bc");
extern const char s_cl_val_out_sniff[] __asm__("s_08361a08");
extern const char s_in_park[] __asm__("s_08361a58");
extern const char s_cl_get_in_park[] __asm__("s_08361a6c");
extern const char s_out_park[] __asm__("s_08361ac8");
extern const char s_cl_get_out_park[] __asm__("s_08361adc");
extern const char s_PARK_ON[] __asm__("s_08361b38");
extern const char s_PARK_OFF[] __asm__("s_08361b50");
extern const char s_cl_val_in_park[] __asm__("s_08361b68");
extern const char s_cl_val_out_park[] __asm__("s_08361bb4");
extern const char s_el_bdm[] __asm__("s_08361c00");
extern const char s_el_conflict[] __asm__("s_08361c3c");
extern const char s_el_write[] __asm__("s_08361cb0");
extern const char s_el_done[] __asm__("s_08361cdc");
extern const char s_cl_exec[] __asm__("s_08361d14");

struct BdmLinkMsg {
    int type;
    int inMss;
    int inHold;
    int inSniff;
    int inPark;
    int outMss;
    int outHold;
    int outSniff;
    int outPark;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
void BssGap_BusyCommon(void *req) __asm__("FUN_081aa394");
int BssGap_RespLinkPolicySet(const char *error) __asm__("FUN_081aa8fc");
int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

int BssGap_DoneLinkPolicySet(void **call, const char *error) __asm__("FUN_081acae0");
int BssGap_CallLinkPolicySetCB(struct BssGap *g, void *req) __asm__("FUN_081acb20");

static inline int BssGap_ExecLinkPolicySet(struct BssGap *g,
    const char *inMss, const char *inHold, const char *inSniff, const char *inPark,
    const char *outMss, const char *outHold, const char *outSniff, const char *outPark)
{
    union { struct BdmLinkMsg m; } msg;
    int ok = 0;
    int n;

    msg.m.inMss = 0;
    msg.m.inHold = 0;
    msg.m.inSniff = 0;
    msg.m.inPark = 0;
    msg.m.outMss = 0;
    msg.m.outHold = 0;
    msg.m.outSniff = 0;
    msg.m.outPark = 0;
    if (StarRec_PAL_strcmp(inMss, s_MSS_ALLOWED) == 0)
        msg.m.inMss = 1;
    if (StarRec_PAL_strcmp(inHold, s_HOLD_ON) == 0)
        msg.m.inHold = 1;
    if (StarRec_PAL_strcmp(inSniff, s_SNIFF_ON) == 0)
        msg.m.inSniff = 1;
    if (StarRec_PAL_strcmp(inPark, s_PARK_ON) == 0)
        msg.m.inPark = 1;
    if (StarRec_PAL_strcmp(outMss, s_MSS_ALLOWED) == 0)
        msg.m.outMss = 1;
    if (StarRec_PAL_strcmp(outHold, s_HOLD_ON) == 0)
        msg.m.outHold = 1;
    if (StarRec_PAL_strcmp(outSniff, s_SNIFF_ON) == 0)
        msg.m.outSniff = 1;
    if (StarRec_PAL_strcmp(outPark, s_PARK_ON) == 0)
        msg.m.outPark = 1;
    if (g->bdm == 0) {
        CDispatcher_SendError2Router(g->owner, s_el_bdm);
        BssGap_DoneLinkPolicySet(&bssgap.linkCall, s_GAP_ERROR_DEFAULT);
    } else {
        msg.m.type = 19;
        n = io_write(g->bdm, &msg, 0);
        if (n > 0)
            CDispatcher_SendInfo2Router(g->owner, s_el_conflict);
        if (n < 0) {
            CDispatcher_SendError2Router(g->owner, s_el_write);
            BssGap_DoneLinkPolicySet(&bssgap.linkCall, s_GAP_ERROR_DEFAULT);
        } else if (BssGap_DoneLinkPolicySet(&bssgap.linkCall, s_GAP_ERROR_NONE) == 0)
            CDispatcher_SendError2Router(g->owner, s_el_done);
        else
            ok = 1;
    }
    return ok;
}

int BssGap_CallLinkPolicySetCB(struct BssGap *g, void *req)
{
    const char *inMss;
    const char *outMss;
    const char *inHold;
    const char *outHold;
    const char *inSniff;
    const char *outSniff;
    const char *inPark;
    const char *outPark;

    inMss = 0;
    inHold = 0;
    inSniff = 0;
    inPark = 0;
    outMss = 0;
    outHold = 0;
    outSniff = 0;
    outPark = 0;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_cl_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_cl_inval_call);
    else if (g->linkCall != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_cl_busy);
        BssGap_BusyCommon(req);
    } else if (g->resetOngoing != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_cl_reset);
        BssGap_BusyCommon(req);
    } else if (GCFStruct_CreateRespHeader(req, &g->linkCall) != 0)
        CDispatcher_SendError2Router(g->owner, s_cl_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_cl_hci);
        BssGap_DoneLinkPolicySet(&g->linkCall, s_GAP_ERROR_STATE);
    } else if (GCFStruct_GetIdentifier(req, s_in_mss, &inMss) != 0) {
        CDispatcher_SendError2Router(g->owner, s_cl_get_in_mss);
        BssGap_DoneLinkPolicySet(&g->linkCall, s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_GetIdentifier(req, s_out_mss, &outMss) != 0) {
        CDispatcher_SendError2Router(g->owner, s_cl_get_out_mss);
        BssGap_DoneLinkPolicySet(&g->linkCall, s_GAP_ERROR_DEFAULT);
    } else if (StarRec_PAL_strcmp(inMss, s_MSS_ALLOWED) != 0
               && StarRec_PAL_strcmp(inMss, s_MSS_NOT_ALLOWED) != 0) {
        CDispatcher_SendError2Router(g->owner, s_cl_val_in_mss);
        BssGap_DoneLinkPolicySet(&g->linkCall, s_GAP_ERROR_DEFAULT);
    } else if (StarRec_PAL_strcmp(outMss, s_MSS_ALLOWED) != 0
               && StarRec_PAL_strcmp(outMss, s_MSS_NOT_ALLOWED) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cl_val_out_mss);
        BssGap_DoneLinkPolicySet(&bssgap.linkCall, s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_GetIdentifier(req, s_in_hold, &inHold) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cl_get_in_hold);
        BssGap_DoneLinkPolicySet(&bssgap.linkCall, s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_GetIdentifier(req, s_out_hold, &outHold) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cl_get_out_hold);
        BssGap_DoneLinkPolicySet(&bssgap.linkCall, s_GAP_ERROR_DEFAULT);
    } else if (StarRec_PAL_strcmp(inHold, s_HOLD_ON) != 0
               && StarRec_PAL_strcmp(inHold, s_HOLD_OFF) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cl_val_in_hold);
        BssGap_DoneLinkPolicySet(&bssgap.linkCall, s_GAP_ERROR_DEFAULT);
    } else if (StarRec_PAL_strcmp(outHold, s_HOLD_ON) != 0
               && StarRec_PAL_strcmp(outHold, s_HOLD_OFF) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cl_val_out_hold);
        BssGap_DoneLinkPolicySet(&bssgap.linkCall, s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_GetIdentifier(req, s_in_sniff, &inSniff) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cl_get_in_sniff);
        BssGap_DoneLinkPolicySet(&bssgap.linkCall, s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_GetIdentifier(req, s_out_sniff, &outSniff) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cl_get_out_sniff);
        BssGap_DoneLinkPolicySet(&bssgap.linkCall, s_GAP_ERROR_DEFAULT);
    } else if (StarRec_PAL_strcmp(inSniff, s_SNIFF_ON) != 0
               && StarRec_PAL_strcmp(inSniff, s_SNIFF_OFF) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cl_val_in_sniff);
        BssGap_DoneLinkPolicySet(&bssgap.linkCall, s_GAP_ERROR_DEFAULT);
    } else if (StarRec_PAL_strcmp(outSniff, s_SNIFF_ON) != 0
               && StarRec_PAL_strcmp(outSniff, s_SNIFF_OFF) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cl_val_out_sniff);
        BssGap_DoneLinkPolicySet(&bssgap.linkCall, s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_GetIdentifier(req, s_in_park, &inPark) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cl_get_in_park);
        BssGap_DoneLinkPolicySet(&bssgap.linkCall, s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_GetIdentifier(req, s_out_park, &outPark) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cl_get_out_park);
        BssGap_DoneLinkPolicySet(&bssgap.linkCall, s_GAP_ERROR_DEFAULT);
    } else if (StarRec_PAL_strcmp(inPark, s_PARK_ON) != 0
               && StarRec_PAL_strcmp(inPark, s_PARK_OFF) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cl_val_in_park);
        BssGap_DoneLinkPolicySet(&bssgap.linkCall, s_GAP_ERROR_DEFAULT);
    } else if (StarRec_PAL_strcmp(outPark, s_PARK_ON) != 0
               && StarRec_PAL_strcmp(outPark, s_PARK_OFF) != 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_cl_val_out_park);
        BssGap_DoneLinkPolicySet(&bssgap.linkCall, s_GAP_ERROR_DEFAULT);
    } else {
        if (BssGap_ExecLinkPolicySet(&bssgap, (bssgap.f20 = 1, inMss), inHold, inSniff, inPark,
                                     outMss, outHold, outSniff, outPark) == 0)
            CDispatcher_SendError2Router(bssgap.owner, s_cl_exec);
    }
    BSS_Unlock();
    return 0;
}
