/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
    char pad004[0x28 - 0x004];
    void *core;
};

struct DD_recData {
    char pad00[0x44];
    void *types;
    void *values;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_AddByInteger(void *a, int v) __asm__("FUN_08048a48");
int DeviceData_AdrTypeList_fromStr(void *list, int *out) __asm__("FUN_0808a04c");
int ObjectAccessCore_OICmplx_Add(void *db, int id, int type, void *values, int *objectId) __asm__("FUN_08077254");

extern const char msg_badRecData[] __asm__("s_082a3754");
extern const char msg_badObjectID[] __asm__("s_082a3788");
extern const char msg_numFailed[] __asm__("s_082a37bc");
extern const char msg_badNum[] __asm__("s_082a3804");
extern const char msg_getPostOfficeFailed[] __asm__("s_082a383c");
extern const char msg_getExtendAdrFailed[] __asm__("s_082a3884");
extern const char msg_getStreetFailed[] __asm__("s_082a38cc");
extern const char msg_getLocalityFailed[] __asm__("s_082a3910");
extern const char msg_getRegionFailed[] __asm__("s_082a3958");
extern const char msg_getPostalCodeFailed[] __asm__("s_082a399c");
extern const char msg_getCountryFailed[] __asm__("s_082a39e4");
extern const char msg_categoryFailed[] __asm__("s_082a3a2c");
extern const char msg_initFailed[] __asm__("s_082a3a7c");
extern const char msg_addCategoryFailed[] __asm__("s_082a3ac4");
extern const char msg_addCountryFailed[] __asm__("s_082a3b18");
extern const char msg_addRegionFailed[] __asm__("s_082a3b60");
extern const char msg_addLocalityFailed[] __asm__("s_082a3ba4");
extern const char msg_addPostalCodeFailed[] __asm__("s_082a3bec");
extern const char msg_addStreetFailed[] __asm__("s_082a3c34");
extern const char msg_addPostOfficeFailed[] __asm__("s_082a3c78");
extern const char msg_oiAddFailed[] __asm__("s_082a3cc0");

int sDD_AnalyzeKeyAdr(struct DeviceData *m, struct DD_recData *pRecData, int *pObjectID) __asm__("FUN_0808e914");

int sDD_AnalyzeKeyAdr(struct DeviceData *m, struct DD_recData *pRecData, int *pObjectID)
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
        } else if (num != 7) {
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
        } else if (DeviceData_AdrTypeList_fromStr(pRecData->types, &category) == 1) {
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
        if (list != 0)
            GCFStrArray_DeInit(&list);
    }
    return ret;
}
