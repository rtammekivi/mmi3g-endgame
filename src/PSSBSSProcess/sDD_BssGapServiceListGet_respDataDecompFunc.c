/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfNode {
    struct GcfNode *next;
    char pad04[16];
    void *value;
};

struct GcfStruct {
    char pad00[24];
    void *fields;
};

struct DDServiceListResp {
    void *owner;
    int result;
    void *list;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int BssGapError_fromStr(const char *s, int *out) __asm__("FUN_08089cc0");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GcfNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct GcfNode *node, int *count) __asm__("FUN_080492d0");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");

extern const char key_error[] __asm__("s_08292324");
extern const char msg_getIdentifier[] __asm__("s_0829825c");
extern const char msg_resultId[] __asm__("s_082982b4");
extern const char key_service_list[] __asm__("s_08298310");
extern const char msg_getNext[] __asm__("s_08298320");
extern const char msg_count[] __asm__("s_0829838c");
extern const char msg_add[] __asm__("s_082983f0");

int sDD_BssGapServiceListGet_respDataDecompFunc(struct GcfStruct *pRespGCFStruct, struct DDServiceListResp *pResp)
    __asm__("FUN_08089960");

int sDD_BssGapServiceListGet_respDataDecompFunc(struct GcfStruct *pRespGCFStruct, struct DDServiceListResp *pResp)
{
    int ret = 0;
    const char *error = 0;
    struct GcfNode *node = 0;
    int count = 0;
    struct GcfNode *e;

    if (pRespGCFStruct == 0)
        ret = 2;
    else if (pResp == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_error, &error) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_getIdentifier);
    } else if (BssGapError_fromStr(error, &pResp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_resultId);
    } else if (GCFStruct_GetNextFV4Name(pRespGCFStruct->fields, key_service_list, &node) != 0) {
        ret = 1;
        pResp->result = 3;
        CDispatcher_SendError2Router(pResp->owner, msg_getNext);
    } else if (GCFStruct_CountListElements(node, &count) != 0) {
        ret = 1;
        pResp->result = 3;
        CDispatcher_SendError2Router(pResp->owner, msg_count);
    } else if (count > 0) {
        e = node->value;
        while (e != 0) {
            if (GCFStrArray_Add(pResp->list, e->value) != 0) {
                ret = 1;
                pResp->result = 3;
                e = 0;
                CDispatcher_SendError2Router(pResp->owner, msg_add);
            } else
                e = e->next;
        }
    }
    return ret;
}
