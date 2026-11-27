/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcssEnum {
    int value;
    const char *name;
};

struct GcfNode {
    struct GcfNode *next;
    char pad4[0x14 - 4];
    void *value;
};

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");
int GCFStruct_CountListElements(struct GcfNode *node, int *count) __asm__("FUN_080492d0");
int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
const char *RcssEnum_ToName(const struct RcssEnum *t, int value) __asm__("FUN_08107bb0");
int RcssMsg_GetInteger(void *gcf, const char *key, int *out) __asm__("FUN_08107bd8");
void *RcssMsg_BuildIdentList(const int *ids, unsigned int n) __asm__("FUN_08107c10");
int RcssMsg_ParseIdentList(int *out, struct GcfNode *gcf, int max) __asm__("FUN_08107c90");

extern const struct RcssEnum Rcss_identEnum[] __asm__("d_08303fc8");

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name)
{
    if (t == 0 || name == 0)
        return 0;
    for (; t->name != 0; t++)
        if (StarRec_PAL_strcmp(t->name, name) == 0)
            break;
    return t->value;
}

const char *RcssEnum_ToName(const struct RcssEnum *t, int value)
{
    if (t == 0)
        return 0;
    for (; t->name != 0; t++)
        if (t->value == value)
            break;
    return t->name;
}

int RcssMsg_GetInteger(void *gcf, const char *key, int *out)
{
    int *v = 0;
    int ret = 1;

    if (out != 0) {
        ret = GCFStruct_GetInteger(gcf, key, &v);
        if (ret == 0)
            *out = *v;
    }
    return ret;
}

void *RcssMsg_BuildIdentList(const int *ids, unsigned int n)
{
    void *list = 0;
    unsigned int i;
    const char *name;

    if (GCFStruct_InitListFV(&list, 0) == 0)
        for (i = 0; i < n; i++) {
            int id = ids[i];

            if (id != 0) {
                name = RcssEnum_ToName(Rcss_identEnum, id);
                if (name != 0 && GCFStruct_AppendIdentListFV(list, name) != 0) {
                    GCFStruct_FreeFV(list);
                    list = 0;
                    break;
                }
            }
        }
    return list;
}

int RcssMsg_ParseIdentList(int *out, struct GcfNode *gcf, int max)
{
    int count = 0;
    int n = 0;
    struct GcfNode *e;

    if (GCFStruct_CountListElements(gcf, &count) == 0) {
        if (max < count)
            count = max;
        if (count != 0)
            for (gcf = gcf->value; gcf != 0 && n < count; gcf = gcf->next)
                out[n++] = RcssEnum_ToValue(Rcss_identEnum, gcf->value);
    }
    return n;
}
