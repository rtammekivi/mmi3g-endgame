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

struct DDPhonebooks {
    int avail[12];
    int valid;
};

struct DDPhonebooksResp {
    void *owner;
    struct DDPhonebooks *pbs;
    int result;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PhoneResult_fromStr(const char *s, int *out) __asm__("FUN_08089b8c");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GcfNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct GcfNode *node, int *count) __asm__("FUN_080492d0");
int PbType_fromStr(const char *s, unsigned int *out) __asm__("FUN_08089ba8");

extern const char msg_invalid[] __asm__("s_082915d4");
extern const char key_result[] __asm__("s_08291108");
extern const char msg_getIdentifier[] __asm__("s_08291628");
extern const char msg_resultId[] __asm__("s_08291688");
extern const char key_phonebook_list[] __asm__("s_082916e0");
extern const char msg_getNext[] __asm__("s_082916f0");
extern const char msg_count[] __asm__("s_0829175c");
extern const char msg_typeId[] __asm__("s_082917cc");

int sDD_PhoneGetPhonebooks_respDataDecompFunc(struct GcfStruct *pRespGCFStruct, void *pv)
    __asm__("FUN_08084220");

int sDD_PhoneGetPhonebooks_respDataDecompFunc(struct GcfStruct *pRespGCFStruct, void *pv)
{
    struct DDPhonebooksResp *pResp = pv;
    int ret = 0;
    const char *ident = 0;
    struct GcfNode *node = 0;
    int count = 0;
    unsigned int type;
    struct GcfNode *e;

    if (pv == 0)
        ret = 2;
    else if (pResp->owner == 0)
        ret = 2;
    else if (pRespGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pResp->owner, msg_invalid);
    } else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_getIdentifier);
    } else if (PhoneResult_fromStr(ident, &pResp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_resultId);
    } else if (pResp->result == 1) {
        if (GCFStruct_GetNextFV4Name(pRespGCFStruct->fields, key_phonebook_list, &node) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pResp->owner, msg_getNext);
        } else if (GCFStruct_CountListElements(node, &count) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pResp->owner, msg_count);
        } else {
            StarRec_PAL_memset(pResp->pbs, 0, sizeof(*pResp->pbs));
            pResp->pbs->valid = 1;
            if (count > 0) {
                type = 0;
                e = node->value;
                while (e != 0) {
                    if (PbType_fromStr(e->value, &type) != 0) {
                        pResp->pbs->valid = 0;
                        ret = 1;
                        e = 0;
                        CDispatcher_SendError2Router(pResp->owner, msg_typeId);
                    } else if (type <= 11) {
                        pResp->pbs->avail[type] = 1;
                        e = e->next;
                    } else {
                        pResp->pbs->valid = 0;
                        ret = 1;
                        e = 0;
                        CDispatcher_SendError2Router(pResp->owner, msg_typeId);
                    }
                }
            }
        }
    } else if (pResp->result == 2)
        pResp->pbs->valid = 1;
    return ret;
}
