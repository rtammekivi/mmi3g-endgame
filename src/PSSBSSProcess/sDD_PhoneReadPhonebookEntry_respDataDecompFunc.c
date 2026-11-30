/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfNode {
    struct GcfNode *next;
    char pad04[16];
    union {
        int i;
        char *s;
        struct GcfNode *list;
    } value;
};

struct GcfStruct {
    char pad00[24];
    void *fields;
};

struct DDPbEntry {
    int index;
    char name[64];
    char number[64];
    int category;
    int numberType;
    char pad8c[208 - 140];
};

struct DDPbEntryResp {
    struct DDPbEntry **entries;
    int *count;
    int result;
};

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n) __asm__("FUN_08048c40");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PhoneResult_fromStr(const char *s, int *out) __asm__("FUN_08089b8c");
int PbCat_fromStr(const char *s, int *out) __asm__("FUN_08089b1c");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GcfNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct GcfNode *node, int *count) __asm__("FUN_080492d0");

extern const char key_result[] __asm__("s_08291108");
extern const char key_index_list[] __asm__("s_082919f8");
extern const char key_number_list[] __asm__("s_08291a04");
extern const char key_number_type_list[] __asm__("s_08291a10");
extern const char key_category_list[] __asm__("s_08291a24");
extern const char key_name_list[] __asm__("s_08291a34");

int sDD_PhoneReadPhonebookEntry_respDataDecompFunc(struct GcfStruct *pRespGCFStruct, void *pv)
    __asm__("FUN_0808459c");

int sDD_PhoneReadPhonebookEntry_respDataDecompFunc(struct GcfStruct *pRespGCFStruct, void *pv)
{
    struct DDPbEntryResp *pResp = pv;
    int ret = 0;
    const char *ident = 0;
    struct GcfNode *idx = 0;
    struct GcfNode *num = 0;
    struct GcfNode *ntype = 0;
    struct GcfNode *cat = 0;
    struct GcfNode *name = 0;
    int count = 0;
    int n = 0;
    struct DDPbEntry *buf;
    struct DDPbEntry *e;
    int i;

    if (pRespGCFStruct == 0)
        ret = 2;
    else if (pv == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_result, &ident) != 0)
        ret = 1;
    else if (PhoneResult_fromStr(ident, &pResp->result) != 0)
        ret = 1;
    else if (pResp->result == 1) {
        if (GCFStruct_GetNextFV4Name(pRespGCFStruct->fields, key_index_list, &idx) != 0)
            ret = 1;
        else if (GCFStruct_GetNextFV4Name(pRespGCFStruct->fields, key_number_list, &num) != 0)
            ret = 1;
        else if (GCFStruct_GetNextFV4Name(pRespGCFStruct->fields, key_number_type_list, &ntype) != 0)
            ret = 1;
        else if (GCFStruct_GetNextFV4Name(pRespGCFStruct->fields, key_category_list, &cat) != 0)
            ret = 1;
        else if (GCFStruct_GetNextFV4Name(pRespGCFStruct->fields, key_name_list, &name) != 0)
            ret = 1;
        else if (GCFStruct_CountListElements(idx, &count) != 0)
            ret = 1;
        else if (GCFStruct_CountListElements(num, &n) != 0)
            ret = 1;
        else if (count != n)
            ret = 1;
        else if (GCFStruct_CountListElements(ntype, &n) != 0)
            ret = 1;
        else if (count != n)
            ret = 1;
        else if (GCFStruct_CountListElements(cat, &n) != 0)
            ret = 1;
        else if (count != n)
            ret = 1;
        else if (GCFStruct_CountListElements(name, &n) != 0)
            ret = 1;
        else if (count != n)
            ret = 1;
        else {
            *pResp->count = count;
            if (count > 0) {
                if ((buf = internStarRec_PAL_calloc(count, sizeof(struct DDPbEntry))) == 0)
                    ret = 1;
                else {
                    *pResp->entries = buf;
                    StarRec_PAL_memset(buf, 0, count * sizeof(struct DDPbEntry));
                    i = 0;
                    idx = idx->value.list;
                    num = num->value.list;
                    ntype = ntype->value.list;
                    cat = cat->value.list;
                    name = name->value.list;
                    while (idx != 0 && num != 0 && ntype != 0 && cat != 0 && name != 0) {
                        e = &buf[i];
                        e->index = idx->value.i;
                        StarRec_PAL_strncpy(e->number, num->value.s, 63);
                        e->numberType = ntype->value.i;
                        StarRec_PAL_strncpy(e->name, name->value.s, 63);
                        if (PbCat_fromStr(cat->value.s, &e->category) != 0) {
                            cat = 0;
                            count = 0;
                            internStarRec_PAL_free(buf);
                            buf = 0;
                            ret = 1;
                            *pResp->entries = buf;
                        } else {
                            i++;
                            idx = idx->next;
                            num = num->next;
                            ntype = ntype->next;
                            cat = cat->next;
                            name = name->next;
                        }
                    }
                }
            }
        }
    }
    return ret;
}
