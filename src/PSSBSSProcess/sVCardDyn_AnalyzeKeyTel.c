/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDyn {
    void *owner;
    char pad04[0x18 - 0x04];
    void *core;
    char pad1c[0x70 - 0x1c];
    int hash;
};

struct VCardDyn_recData {
    char pad00[0x48];
    void *types;
    void *values;
};

typedef struct {
    char *str;
} dynstring_t;

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_AddByInteger(void *a, int v) __asm__("FUN_08048a48");
int VCardDyn_TelTypeList_fromStr(void *list, int *out) __asm__("FUN_080a09c0");
int dynstring_init(dynstring_t **ds) __asm__("FUN_080fc438");
int dynstring_sprintf(dynstring_t *ds, const char *fmt, ...) __asm__("FUN_080fc56c");
int dynstring_length(dynstring_t *ds) __asm__("FUN_080fc804");
int dynstring_free(dynstring_t **ds) __asm__("FUN_080fc518");
int StarRec_Crc32Update(int crc, const void *p, int len) __asm__("FUN_08048bd0");
int sVCardDyn_AddFieldForHashing(struct VCardDyn *vc, const char *pField, void *pDSStringToHash) __asm__("FUN_080a2408");
int ObjectAccessCore_OICmplx_NormalizeNumber(const char *in, char *out, int n) __asm__("FUN_08079264");
int ObjectAccessCore_OICmplx_Add(void *db, int id, int type, void *values, int *objectId) __asm__("FUN_08077254");

extern const char msg_badRecData[] __asm__("s_082bfe6c");
extern const char msg_badObjectID[] __asm__("s_082bfea8");
extern const char msg_numFailed[] __asm__("s_082bfee4");
extern const char msg_badNum[] __asm__("s_082bff34");
extern const char msg_getFailed[] __asm__("s_082bff70");
extern const char msg_categoryFailed[] __asm__("s_082bffb4");
extern const char msg_initFailed[] __asm__("s_082c0010");
extern const char msg_addNumberFailed[] __asm__("s_082c0060");
extern const char msg_addStorageFailed[] __asm__("s_082c00ac");
extern const char msg_addCategoryFailed[] __asm__("s_082c0104");
extern const char msg_addTypeFailed[] __asm__("s_082c0160");
extern const char msg_addIdxFailed[] __asm__("s_082c01b8");
extern const char msg_callocFailed[] __asm__("s_082c0200");
extern const char msg_normalizeFailed[] __asm__("s_082c0248");
extern const char msg_addNormFailed[] __asm__("s_082c02a4");
extern const char msg_oiAddFailed[] __asm__("s_082c02f4");
extern const char key_tel[] __asm__("d_082c03a1+3");
extern const char fmt_category[] __asm__("d_082c03f4");
extern const char msg_dsInitFailed[] __asm__("s_082c0354");
extern const char msg_dsCategoryFailed[] __asm__("s_082c03a8");
extern const char msg_sprintfFailed[] __asm__("s_082c03f8");
extern const char msg_hashFailed[] __asm__("s_082c0448");

int sVCardDyn_AnalyzeKeyTel(struct VCardDyn *m, struct VCardDyn_recData *pRecData, int *pObjectID) __asm__("FUN_080a2478");

int sVCardDyn_AnalyzeKeyTel(struct VCardDyn *m, struct VCardDyn_recData *pRecData, int *pObjectID)
{
    int ret = 1;
    void *list = 0;
    char *value = 0;
    unsigned int num = 0;
    int itemId = 0;
    int category = 0;
    char *norm = 0;
    dynstring_t *ds;
    dynstring_t *dsCategory;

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
        } else if (num == 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_badNum);
        } else if (GCFStrArray_Get(pRecData->values, 0, &value) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_getFailed);
        } else if (VCardDyn_TelTypeList_fromStr(pRecData->types, &category) == 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_categoryFailed);
        } else if (GCFStrArray_Init(&list) != 0) {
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
        if (ret == 1) {
            ds = 0;
            dsCategory = 0;
            if (dynstring_init(&ds) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_dsInitFailed);
            } else if (sVCardDyn_AddFieldForHashing(m, key_tel, ds) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_hashFailed);
            } else if (sVCardDyn_AddFieldForHashing(m, value, ds) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_hashFailed);
            } else if (dynstring_init(&dsCategory) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_dsCategoryFailed);
            } else if (dynstring_sprintf(dsCategory, fmt_category, category) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_sprintfFailed);
            } else if (sVCardDyn_AddFieldForHashing(m, dsCategory != 0 ? dsCategory->str : 0, ds) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_hashFailed);
            } else
                m->hash = StarRec_Crc32Update(m->hash, ds != 0 ? ds->str : 0, dynstring_length(ds));
            if (ds != 0)
                dynstring_free(&ds);
            if (dsCategory != 0)
                dynstring_free(&dsCategory);
        }
        if (list != 0)
            GCFStrArray_DeInit(&list);
        if (norm != 0)
            StarRec_PAL_MemFree(norm);
    }
    return ret;
}
