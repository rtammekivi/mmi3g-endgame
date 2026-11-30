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
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_AddByInteger(void *a, int v) __asm__("FUN_08048a48");
int VCardDyn_AdrTypeList_fromStr(void *list, int *out) __asm__("FUN_080a087c");
int dynstring_init(dynstring_t **ds) __asm__("FUN_080fc438");
int dynstring_sprintf(dynstring_t *ds, const char *fmt, ...) __asm__("FUN_080fc56c");
int dynstring_length(dynstring_t *ds) __asm__("FUN_080fc804");
int dynstring_free(dynstring_t **ds) __asm__("FUN_080fc518");
int StarRec_Crc32Update(int crc, const void *p, int len) __asm__("FUN_08048bd0");
int sVCardDyn_AddFieldForHashing(struct VCardDyn *vc, const char *pField, void *pDSStringToHash) __asm__("FUN_080a2408");
int ObjectAccessCore_OICmplx_Add(void *db, int id, int type, void *values, int *objectId) __asm__("FUN_08077254");

extern const char msg_badRecData[] __asm__("s_082c0494");
extern const char msg_badObjectID[] __asm__("s_082c04d0");
extern const char msg_numFailed[] __asm__("s_082c050c");
extern const char msg_badNum[] __asm__("s_082c055c");
extern const char msg_getPostOfficeFailed[] __asm__("s_082c0598");
extern const char msg_getExtendAdrFailed[] __asm__("s_082c05e8");
extern const char msg_getStreetFailed[] __asm__("s_082c0638");
extern const char msg_getLocalityFailed[] __asm__("s_082c0684");
extern const char msg_getRegionFailed[] __asm__("s_082c06d0");
extern const char msg_getPostalCodeFailed[] __asm__("s_082c071c");
extern const char msg_getCountryFailed[] __asm__("s_082c076c");
extern const char msg_categoryFailed[] __asm__("s_082bffb4");
extern const char msg_initFailed[] __asm__("s_082c07b8");
extern const char msg_addCategoryFailed[] __asm__("s_082c0808");
extern const char msg_addCountryFailed[] __asm__("s_082c0864");
extern const char msg_addRegionFailed[] __asm__("s_082c08b0");
extern const char msg_addLocalityFailed[] __asm__("s_082c08fc");
extern const char msg_addPostalCodeFailed[] __asm__("s_082c0948");
extern const char msg_addStreetFailed[] __asm__("s_082c0998");
extern const char msg_addPostOfficeFailed[] __asm__("s_082c09e4");
extern const char msg_oiAddFailed[] __asm__("s_082c0a34");
extern const char key_adr[] __asm__("d_082c0add+3");
extern const char fmt_category[] __asm__("d_082c03f4");
extern const char msg_dsInitFailed[] __asm__("s_082c0a90");
extern const char msg_dsCategoryFailed[] __asm__("s_082c0ae4");
extern const char msg_sprintfFailed[] __asm__("s_082c0b30");
extern const char msg_hashFailed[] __asm__("s_082c0b80");

int sVCardDyn_AnalyzeKeyAdr(struct VCardDyn *m, struct VCardDyn_recData *pRecData, int *pObjectID) __asm__("FUN_080a2790");

int sVCardDyn_AnalyzeKeyAdr(struct VCardDyn *m, struct VCardDyn_recData *pRecData, int *pObjectID)
{
    int ret = 1;
    void *list = 0;
    char *pPostOffice = 0;
    char *pExtendAdr = 0;
    char *pStreet = 0;
    char *pLocality = 0;
    char *pRegion = 0;
    char *pPostalCode = 0;
    char *pCountry = 0;
    unsigned int num = 0;
    int itemId = 0;
    int category = 0;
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
        } else if (num < 7) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_badNum);
        } else if (GCFStrArray_Get(pRecData->values, 0, &pPostOffice) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_getPostOfficeFailed);
        } else if (GCFStrArray_Get(pRecData->values, 1, &pExtendAdr) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_getExtendAdrFailed);
        } else if (GCFStrArray_Get(pRecData->values, 2, &pStreet) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_getStreetFailed);
        } else if (GCFStrArray_Get(pRecData->values, 3, &pLocality) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_getLocalityFailed);
        } else if (GCFStrArray_Get(pRecData->values, 4, &pRegion) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_getRegionFailed);
        } else if (GCFStrArray_Get(pRecData->values, 5, &pPostalCode) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_getPostalCodeFailed);
        } else if (GCFStrArray_Get(pRecData->values, 6, &pCountry) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_getCountryFailed);
        } else if (VCardDyn_AdrTypeList_fromStr(pRecData->types, &category) == 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_categoryFailed);
        } else if (GCFStrArray_Init(&list) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_initFailed);
        } else if (GCFStrArray_AddByInteger(list, category) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_addCategoryFailed);
        } else if (GCFStrArray_Add(list, pCountry) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_addCountryFailed);
        } else if (GCFStrArray_Add(list, pRegion) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_addRegionFailed);
        } else if (GCFStrArray_Add(list, pLocality) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_addLocalityFailed);
        } else if (GCFStrArray_Add(list, pPostalCode) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_addPostalCodeFailed);
        } else if (GCFStrArray_Add(list, pStreet) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_addStreetFailed);
        } else if (GCFStrArray_Add(list, pPostOffice) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_addPostOfficeFailed);
        } else if (ObjectAccessCore_OICmplx_Add(m->core, *pObjectID, 5, list, &itemId) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_oiAddFailed);
        }
        if (ret == 1) {
            ds = 0;
            dsCategory = 0;
            if (dynstring_init(&ds) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_dsInitFailed);
            } else if (sVCardDyn_AddFieldForHashing(m, key_adr, ds) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_hashFailed);
            } else if (sVCardDyn_AddFieldForHashing(m, pPostOffice, ds) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_hashFailed);
            } else if (sVCardDyn_AddFieldForHashing(m, pStreet, ds) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_hashFailed);
            } else if (sVCardDyn_AddFieldForHashing(m, pLocality, ds) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_hashFailed);
            } else if (sVCardDyn_AddFieldForHashing(m, pRegion, ds) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_hashFailed);
            } else if (sVCardDyn_AddFieldForHashing(m, pPostalCode, ds) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_hashFailed);
            } else if (sVCardDyn_AddFieldForHashing(m, pCountry, ds) != 1) {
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
    }
    return ret;
}
