/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfNode {
    struct GcfNode *next;
    int f04[4];
    union {
        struct GcfNode *child;
        char *name;
    } u;
};

struct GcfHeader {
    char *name;
};

struct Gcf {
    int f00[4];
    struct GcfHeader *hdr;
    int f14;
    struct GcfNode *root;
};

struct BssGap {
    void *owner;
    char pad04[0x1c - 0x04];
    int state;
    char pad20[0x5dc - 0x20];
    struct Gcf *regCall;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_STATE[] __asm__("s_0835f5c8");
extern const char s_GAP_ERROR_NONE[] __asm__("s_0835f264");
extern const char s_GAP_ERROR_DEFAULT[] __asm__("s_0835ee40");
extern const char s_event_list[] __asm__("s_0836831c");
extern const char s_BSS_SEND_DATA[] __asm__("s_0835ca34");
extern const char s_inval_comp[] __asm__("s_08368200");
extern const char s_inval_call[] __asm__("s_08368234");
extern const char s_busy[] __asm__("s_08368268");
extern const char s_create[] __asm__("s_0836829c");
extern const char s_hci[] __asm__("s_083682dc");
extern const char s_getlist[] __asm__("s_08368328");
extern const char s_count[] __asm__("s_08368380");
extern const char s_empty[] __asm__("s_083683e0");
extern const char s_add[] __asm__("s_08368424");
extern const char s_noevents[] __asm__("s_08368470");
extern const char s_done[] __asm__("s_0836849c");
extern const char s_exec[] __asm__("s_083684d0");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_CreateRespHeader(void *req, struct Gcf **resp) __asm__("FUN_080489a0");
int GCFStruct_GetNextFV4Name(struct GcfNode *root, const char *name, struct GcfNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct GcfNode *node, int *count) __asm__("FUN_080492d0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
void BssGap_BusyCommon(void *req) __asm__("FUN_081aa394");
int BssGap_DoneRegisterEvents(struct Gcf **call, const char *error) __asm__("FUN_081ab6e4");
int BssGap_AddRequest(const char *service, const char *name) __asm__("FUN_081b1c2c");

int BssGap_CallRegisterEventsCB(struct BssGap *g, struct Gcf *req) __asm__("FUN_081b1d14");

static int ExecRegisterEvents(struct Gcf **call, struct GcfNode *list)
{
    int ok = 0;
    int n = 0;
    struct GcfNode *e;

    for (e = list->u.child; e != 0; e = e->next) {
        if (StarRec_PAL_strcmp(e->u.name, s_BSS_SEND_DATA) != 0) {
            if (BssGap_AddRequest(e->u.name, (*call)->hdr->name) == 0)
                CDispatcher_SendError2Router(bssgap.owner, s_add);
            else
                n++;
        }
    }
    if (n == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_noevents);
        BssGap_DoneRegisterEvents(call, s_GAP_ERROR_DEFAULT);
    } else if (BssGap_DoneRegisterEvents(call, s_GAP_ERROR_NONE) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_done);
    else
        ok = 1;
    return ok;
}

int BssGap_CallRegisterEventsCB(struct BssGap *g, struct Gcf *req)
{
    struct GcfNode *list = 0;
    int count;

    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_inval_call);
    else if (g->regCall != 0) {
        CDispatcher_SendInfo2Router(g->owner, s_busy);
        BssGap_BusyCommon(req);
    } else if (GCFStruct_CreateRespHeader(req, &g->regCall) != 0)
        CDispatcher_SendError2Router(g->owner, s_create);
    else if (g->state == 1) {
        CDispatcher_SendError2Router(g->owner, s_hci);
        BssGap_DoneRegisterEvents(&g->regCall, s_GAP_ERROR_STATE);
    } else if (GCFStruct_GetNextFV4Name(req->root, s_event_list, &list) != 0) {
        CDispatcher_SendError2Router(g->owner, s_getlist);
        BssGap_DoneRegisterEvents(&g->regCall, s_GAP_ERROR_DEFAULT);
    } else if (GCFStruct_CountListElements(list, &count) != 0) {
        CDispatcher_SendError2Router(g->owner, s_count);
        BssGap_DoneRegisterEvents(&g->regCall, s_GAP_ERROR_DEFAULT);
    } else if (count == 0) {
        CDispatcher_SendError2Router(g->owner, s_empty);
        BssGap_DoneRegisterEvents(&g->regCall, s_GAP_ERROR_DEFAULT);
    } else if (!ExecRegisterEvents(&g->regCall, list))
        CDispatcher_SendError2Router(bssgap.owner, s_exec);
    BSS_Unlock();
    return 0;
}
