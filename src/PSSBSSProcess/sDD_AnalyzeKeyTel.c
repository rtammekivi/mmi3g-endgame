/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
    char pad004[0x28 - 0x004];
    void *core;
    char pad02c[0x59c - 0x02c];
    int telNoDefault;
};

struct DD_recData {
    char pad00[0x44];
    void *types;
    void *values;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_AddByInteger(void *a, int v) __asm__("FUN_08048a48");
int DeviceData_TelTypeList_fromStr(void *list, int *out, int noDefault) __asm__("FUN_08089df0");
int ObjectAccessCore_OICmplx_NormalizeNumber(const char *in, char *out, int n) __asm__("FUN_08079264");
int ObjectAccessCore_OICmplx_Add(void *db, int id, int type, void *values, int *objectId) __asm__("FUN_08077254");

extern const char msg_badRecData[] __asm__("s_082a3290");
extern const char msg_badObjectID[] __asm__("s_082a32c4");
extern const char msg_numFailed[] __asm__("s_082a32f8");
extern const char msg_badNum[] __asm__("s_082a3340");
extern const char msg_getFailed[] __asm__("s_082a3378");
extern const char msg_categoryFailed[] __asm__("s_082a33b8");
extern const char msg_empty[] __asm__("s_082a3408");
extern const char msg_initFailed[] __asm__("s_082a3454");
extern const char msg_addNumberFailed[] __asm__("s_082a349c");
extern const char msg_addStorageFailed[] __asm__("s_082a34e0");
extern const char msg_addCategoryFailed[] __asm__("s_082a3534");
extern const char msg_addTypeFailed[] __asm__("s_082a3588");
extern const char msg_addIdxFailed[] __asm__("s_082a35dc");
extern const char msg_callocFailed[] __asm__("s_082a361c");
extern const char msg_normalizeFailed[] __asm__("s_082a365c");
extern const char msg_addNormFailed[] __asm__("s_082a36b4");
extern const char msg_oiAddFailed[] __asm__("s_082a36fc");

int sDD_AnalyzeKeyTel(struct DeviceData *m, struct DD_recData *pRecData, int *pObjectID) __asm__("FUN_0808e6d4");

int sDD_AnalyzeKeyTel(struct DeviceData *m, struct DD_recData *pRecData, int *pObjectID)
{
    int ret = 1;
    void *list = 0;
    char *value = 0;
    unsigned int num = 0;
    int itemId = 0;
    int category = 0;
    char *norm = 0;

    if (m == 0)
        ret = 5;
    else if (pRecData == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_badRecData);
    } else if (pObjectID == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_badObjectID);
    } else {
        if (GCFStrArray_GetNumOfItems(pRecData->values, &num) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_numFailed);
        } else if (num != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_badNum);
        } else if (GCFStrArray_Get(pRecData->values, 0, &value) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_getFailed);
        } else if (DeviceData_TelTypeList_fromStr(pRecData->types, &category, m->telNoDefault == 1) == 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_categoryFailed);
        } else if (*value == 0)
            CDispatcher_SendInfo2Router(m->owner, msg_empty);
        else if (GCFStrArray_Init(&list) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_initFailed);
        } else if (GCFStrArray_Add(list, value) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_addNumberFailed);
        } else if (GCFStrArray_AddByInteger(list, 0) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_addStorageFailed);
        } else if (GCFStrArray_AddByInteger(list, category) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_addCategoryFailed);
        } else if (GCFStrArray_AddByInteger(list, 0) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_addTypeFailed);
        } else if (GCFStrArray_AddByInteger(list, 0) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_addIdxFailed);
        } else if ((norm = internStarRec_PAL_calloc(1, 64)) == 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_callocFailed);
        } else if (ObjectAccessCore_OICmplx_NormalizeNumber(value, norm, 64) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_normalizeFailed);
        } else if (GCFStrArray_Add(list, norm) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_addNormFailed);
        } else if (ObjectAccessCore_OICmplx_Add(m->core, *pObjectID, 2, list, &itemId) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_oiAddFailed);
        }
        if (list != 0)
            GCFStrArray_DeInit(&list);
        if (norm != 0)
            StarRec_PAL_MemFree(norm);
    }
    return ret;
}
