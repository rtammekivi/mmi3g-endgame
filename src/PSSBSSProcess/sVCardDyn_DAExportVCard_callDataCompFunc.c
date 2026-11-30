/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard_exportData {
    void *owner;
    const char *key;
    int complete;
    const char *type;
    void *params;
    void *values;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_InitListFV(void **list, const char *ident) __asm__("FUN_08048738");
int GCFStruct_FreeFV(void *fv) __asm__("FUN_080484b4");
int GCFStruct_AppendStringListFV(void *list, char *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendFV(void *gcf, void *fv) __asm__("FUN_080471ac");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");

extern const char msg_badGcf[] __asm__("s_082bab94");
extern const char id_type[] __asm__("s_082babe4");
extern const char msg_appendType[] __asm__("s_082babec");
extern const char d_key[] __asm__("d_082bac4d");
extern const char msg_appendKey[] __asm__("s_082bac54");
extern const char id_complete[] __asm__("s_082bacb4");
extern const char msg_appendComplete[] __asm__("s_082bacc0");
extern const char id_param[] __asm__("s_082bad28");
extern const char msg_initParam[] __asm__("s_082bad30");
extern const char id_value[] __asm__("s_082bad90");
extern const char msg_initValue[] __asm__("s_082bad98");
extern const char msg_numItems[] __asm__("s_082badf8");
extern const char msg_get[] __asm__("s_082bae58");
extern const char msg_appendList[] __asm__("s_082baeac");
extern const char msg_appendParam[] __asm__("s_082baf10");
extern const char msg_appendValue[] __asm__("s_082baf74");

int sVCardDyn_DAExportVCard_callDataCompFunc(void *pCallGCFStruct, struct VCard_exportData *d) __asm__("FUN_0809f9c8");

int sVCardDyn_DAExportVCard_callDataCompFunc(void *pCallGCFStruct, struct VCard_exportData *d)
{
    int ret = 0;
    void *paramList = 0;
    void *valueList = 0;
    char *str = 0;
    unsigned int n = 0;
    unsigned int i = 0;

    if (d == 0)
        ret = 2;
    else if (pCallGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(d->owner, msg_badGcf);
    } else if (GCFStruct_AppendStringFV(pCallGCFStruct, id_type, d->type) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(d->owner, msg_appendType);
    } else if (GCFStruct_AppendStringFV(pCallGCFStruct, d_key + 3, d->key) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(d->owner, msg_appendKey);
    } else if (GCFStruct_AppendIntFV(pCallGCFStruct, id_complete, d->complete) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(d->owner, msg_appendComplete);
    } else if (GCFStruct_InitListFV(&paramList, id_param) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(d->owner, msg_initParam);
    } else if (GCFStruct_InitListFV(&valueList, id_value) != 0) {
        ret = 1;
        GCFStruct_FreeFV(paramList);
        CDispatcher_SendError2Router(d->owner, msg_initValue);
    } else {
        if (d->params != 0) {
            if (GCFStrArray_GetNumOfItems(d->params, &n) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(d->owner, msg_numItems);
            }
            for (; i < n && ret == 0; i++) {
                if (GCFStrArray_Get(d->params, i, &str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(d->owner, msg_get);
                } else if (GCFStruct_AppendStringListFV(paramList, str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(d->owner, msg_appendList);
                }
            }
        }
        if (GCFStruct_AppendFV(pCallGCFStruct, paramList) != 0) {
            ret = 1;
            GCFStruct_FreeFV(paramList);
            CDispatcher_SendError2Router(d->owner, msg_appendParam);
        }
        if (d->values != 0) {
            if (GCFStrArray_GetNumOfItems(d->values, &n) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(d->owner, msg_numItems);
            }
            for (i = 0; i < n && ret == 0; i++) {
                if (GCFStrArray_Get(d->values, i, &str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(d->owner, msg_get);
                } else if (GCFStruct_AppendStringListFV(valueList, str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(d->owner, msg_appendList);
                }
            }
        }
        if (GCFStruct_AppendFV(pCallGCFStruct, valueList) != 0) {
            ret = 1;
            GCFStruct_FreeFV(valueList);
            CDispatcher_SendError2Router(d->owner, msg_appendValue);
        }
    }
    return ret;
}
