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
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");

extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_rr_inval[] __asm__("s_08360f0c");
extern const char s_rr_common[] __asm__("s_08360f38");
extern const char s_dr_fail[] __asm__("s_08360f68");
extern const char s_cr_inval_comp[] __asm__("s_08360fa0");
extern const char s_cr_inval_call[] __asm__("s_08360fd8");
extern const char s_cr_busy[] __asm__("s_08361010");
extern const char s_cr_reset[] __asm__("s_08361048");
extern const char s_cr_create[] __asm__("s_08361094");
extern const char s_cr_hci[] __asm__("s_083610d4");
extern const char s_connection_role[] __asm__("s_08361114");
extern const char s_cr_getstr[] __asm__("s_08361124");
extern const char s_ROLE_MASTER[] __asm__("s_08361184");
extern const char s_ROLE_ANY[] __asm__("s_083611a4");
extern const char s_cr_value[] __asm__("s_083611c0");
extern const char s_er_bdm[] __asm__("s_08361210");
extern const char s_er_conflict[] __asm__("s_08361250");
extern const char s_er_write[] __asm__("s_083612c4");
extern const char s_er_done[] __asm__("s_083612f4");
extern const char s_cr_exec[] __asm__("s_08361330");

struct BdmRoleMsg {
    int type;
    int role;
    int pad[7];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BssGap_RespCommon(void **call, const char *error) __asm__("FUN_081aa30c");
void BssGap_BusyCommon(void *req) __asm__("FUN_081aa394");
int io_write(void *h, void *msg, int flags) __asm__("FUN_081d80c0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

int BssGap_DoneConnectionRoleSet(void **call, const char *error) __asm__("FUN_081ac87c");
int BssGap_CallConnectionRoleSetCB(struct BssGap *g, void *req) __asm__("FUN_081ac8f0");

static inline int BssGap_RespConnectionRoleSet(void **call, const char *error)
{
    int ok = 0;

    if (*call == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rr_inval);
    else if (BssGap_RespCommon(call, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_rr_common);
    else
        ok = 1;
    return ok;
}

int BssGap_DoneConnectionRoleSet(void **call, const char *error)
{
    int ok = 0;

    if (BssGap_RespConnectionRoleSet(call, error) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_dr_fail);
    else
        ok = 1;
    return ok;
}

static inline int BssGap_ExecConnectionRoleSet(struct BssGap *g, int role)
{
    struct BdmRoleMsg msg;
    void **call = &bssgap.roleCall;
    int ok = 0;
    int n;

    if (g->bdm == 0) {
        CDispatcher_SendError2Router(g->owner, s_er_bdm);
        BssGap_DoneConnectionRoleSet(call, s_GAP_ERROR_DEFAULT);
    } else {
        msg.type = 16;
        msg.role = role;
        n = io_write(g->bdm, &msg, 0);
        if (n > 0)
            CDispatcher_SendInfo2Router(g->owner, s_er_conflict);
        if (n < 0) {
            CDispatcher_SendError2Router(g->owner, s_er_write);
            BssGap_DoneConnectionRoleSet(call, s_GAP_ERROR_DEFAULT);
        } else if (BssGap_DoneConnectionRoleSet(call, s_GAP_ERROR_NONE) == 0)
            CDispatcher_SendError2Router(g->owner, s_er_done);
        else
            ok = 1;
    }
    return ok;
}

int BssGap_CallConnectionRoleSetCB(struct BssGap *g, void *req)
{
    const char *val = 0;
    int role;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_cr_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_cr_inval_call);
    else if (g->roleCall != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_cr_busy);
        BssGap_BusyCommon(req);
    } else if (g->resetOngoing != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_cr_reset);
        BssGap_BusyCommon(req);
    } else if (GCFStruct_CreateRespHeader(req, &g->roleCall) != 0)
        CDispatcher_SendError2Router(g->owner, s_cr_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_cr_hci);
        BssGap_DoneConnectionRoleSet(&g->roleCall, s_GAP_ERROR_STATE);
    } else if (GCFStruct_GetIdentifier(req, s_connection_role, &val) != 0) {
        CDispatcher_SendError2Router(g->owner, s_cr_getstr);
        BssGap_DoneConnectionRoleSet(&g->roleCall, s_GAP_ERROR_DEFAULT);
    } else if (StarRec_PAL_strcmp(val, s_ROLE_MASTER) != 0
               && StarRec_PAL_strcmp(val, s_ROLE_ANY) != 0) {
        CDispatcher_SendError2Router(g->owner, s_cr_value);
        BssGap_DoneConnectionRoleSet(&g->roleCall, s_GAP_ERROR_DEFAULT);
    } else {
        bssgap.f20 = 1;
        role = 1;
        if (StarRec_PAL_strcmp(val, s_ROLE_MASTER) == 0)
            role = 0;
        if (BssGap_ExecConnectionRoleSet(&bssgap, role) == 0)
            CDispatcher_SendError2Router(bssgap.owner, s_cr_exec);
    }
    BSS_Unlock();
    return 0;
}
