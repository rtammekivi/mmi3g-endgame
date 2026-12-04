/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfNode {
    struct GcfNode *next;
    int f04[4];
    union {
        struct GcfNode *child;
        char *name;
    } u;
};

struct Gcf {
    int f00[6];
    struct GcfNode *root;
};

struct BssGap {
    void *owner;
    char pad04[0x54 - 0x04];
    void *sendCall;
    void *sendList;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_data[] __asm__("s_0836a5ac");
extern const char s_ERROR_NONE[] __asm__("s_0836a5e0");
extern const char s_ERROR_DEFAULT[] __asm__("s_0836a624");
extern const char s_inval_comp[] __asm__("s_0836a520");
extern const char s_inval_call[] __asm__("s_0836a54c");
extern const char s_create[] __asm__("s_0836a574");
extern const char s_copy[] __asm__("s_0836a5b4");
extern const char s_evnt[] __asm__("s_0836a5f8");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetNextFV4Name(struct GcfNode *root, const char *name, struct GcfNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct GcfNode *node, int *count) __asm__("FUN_080492d0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int StringList_Append(void *list, void *s) __asm__("FUN_08046a3c");
int StringList_Destroy(void *list) __asm__("FUN_080484b4");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");
int BssGap_RespSendData(const char *error) __asm__("FUN_081aa52c");
int BssGap_EvntSendData(void) __asm__("FUN_081b3474");

int BssGap_CallSendDataCB(struct BssGap *g, struct Gcf *req) __asm__("FUN_081b37c8");

static int CopyStringList(struct Gcf *req, const char *name, void **list)
{
    int ok = 1;
    struct GcfNode *node = 0;
    int count = 0;
    struct GcfNode *e;

    if (GCFStruct_GetNextFV4Name(req->root, name, &node) != 0 || GCFStruct_CountListElements(node, &count) != 0
        || (*list == 0 && GCFStruct_InitListFV(list, name) != 0))
        ok = 0;
    else if (count > 0) {
        e = node->u.child;
        while (e != 0) {
            if (StringList_Append(*list, e->u.name) != 0) {
                StringList_Destroy(*list);
                *list = 0;
                e = 0;
                ok = 0;
            } else
                e = e->next;
        }
    }
    return ok;
}

int BssGap_CallSendDataCB(struct BssGap *g, struct Gcf *req)
{
    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_inval_call);
    else if (GCFStruct_CreateRespHeader(req, &g->sendCall) != 0)
        CDispatcher_SendError2Router(g->owner, s_create);
    else if (!CopyStringList(req, s_data, &g->sendList)) {
        CDispatcher_SendError2Router(bssgap.owner, s_copy);
        BssGap_RespSendData(s_ERROR_DEFAULT);
    } else if (BssGap_EvntSendData() == 0) {
        CDispatcher_SendError2Router(bssgap.owner, s_evnt);
        BssGap_RespSendData(s_ERROR_DEFAULT);
    } else
        BssGap_RespSendData(s_ERROR_NONE);
    BSS_Unlock();
    return 0;
}
