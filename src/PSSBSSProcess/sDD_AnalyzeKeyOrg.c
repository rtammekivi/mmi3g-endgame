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
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int ObjectAccessCore_OICmplx_GetCount(void *db, int objectId, int cmplxTypeId, int *count) __asm__("FUN_08077100");
int ObjectAccessCore_OICmplx_GetIDs(void *db, int objectId, int cmplxTypeId, int **ids, int *count)
    __asm__("FUN_0807766c");
int ObjectAccessCore_OICmplx_Add(void *db, int id, int type, void *values, int *objectId) __asm__("FUN_08077254");
int ObjectAccessCore_OICmplx_SetFields(void *db, int item, int type, void *names, void *values) __asm__("FUN_08077ecc");

extern const char str_empty[] __asm__("d_082a2ab9+3");
extern const char key_workOrg[] __asm__("s_082a31dc");
extern const char msg_badRecData[] __asm__("s_082a2e2c");
extern const char msg_badObjectID[] __asm__("s_082a2e60");
extern const char msg_numFailed[] __asm__("s_082a2e94");
extern const char msg_badNum[] __asm__("s_082a2edc");
extern const char msg_getFailed[] __asm__("s_082a2f14");
extern const char msg_initFailed[] __asm__("s_082a2f54");
extern const char msg_countFailed[] __asm__("s_082a2f9c");
extern const char msg_tooMany[] __asm__("s_082a2fec");
extern const char msg_addTitleFailed[] __asm__("s_082a3024");
extern const char msg_addOrgFailed[] __asm__("s_082a306c");
extern const char msg_oiAddFailed[] __asm__("s_082a30b4");
extern const char msg_getIDsFailed[] __asm__("s_082a3108");
extern const char msg_oneID[] __asm__("s_082a3160");
extern const char msg_initNamesFailed[] __asm__("s_082a3194");
extern const char msg_addValuesFailed[] __asm__("s_082a31e8");
extern const char msg_setFieldsFailed[] __asm__("s_082a3230");

int sDD_AnalyzeKeyOrg(struct DeviceData *m, struct DD_recData *pRecData, int *pObjectID) __asm__("FUN_0808e440");

int sDD_AnalyzeKeyOrg(struct DeviceData *m, struct DD_recData *pRecData, int *pObjectID)
{
    int ret = 1;
    void *list = 0;
    void *names = 0;
    char *pOrg = 0;
    char *pUnit1 = 0;
    char *pUnit2 = 0;
    char *pUnit3 = 0;
    char *pUnit4 = 0;
    int *ids = 0;
    unsigned int num = 0;
    int count = 0;
    int itemId = 0;
    int idCount = 0;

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
        } else if (num != 5) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_badNum);
        } else if (GCFStrArray_Get(pRecData->values, 0, &pOrg) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_getFailed);
        } else if (GCFStrArray_Get(pRecData->values, 1, &pUnit1) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_getFailed);
        } else if (GCFStrArray_Get(pRecData->values, 2, &pUnit2) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_getFailed);
        } else if (GCFStrArray_Get(pRecData->values, 3, &pUnit3) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_getFailed);
        } else if (GCFStrArray_Get(pRecData->values, 4, &pUnit4) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_getFailed);
        } else if (GCFStrArray_Init(&list) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_initFailed);
        } else if (ObjectAccessCore_OICmplx_GetCount(m->core, *pObjectID, 4, &count) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_countFailed);
        } else if (count > 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_tooMany);
        } else if (count == 0) {
            if (GCFStrArray_Add(list, str_empty) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addTitleFailed);
            } else if (GCFStrArray_Add(list, pOrg) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addOrgFailed);
            } else if (ObjectAccessCore_OICmplx_Add(m->core, *pObjectID, 4, list, &itemId) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_oiAddFailed);
            }
        } else if (ObjectAccessCore_OICmplx_GetIDs(m->core, *pObjectID, 4, &ids, &idCount) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_getIDsFailed);
        } else if (idCount != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_oneID);
        } else if (GCFStrArray_Init(&names) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_initNamesFailed);
        } else if (GCFStrArray_Add(names, key_workOrg) != 0 || GCFStrArray_Add(list, pOrg) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_addValuesFailed);
        } else if (ObjectAccessCore_OICmplx_SetFields(m->core, *ids, 4, names, list) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_setFieldsFailed);
        }
        if (list != 0)
            GCFStrArray_DeInit(&list);
        if (names != 0)
            GCFStrArray_DeInit(&names);
        if (ids != 0)
            StarRec_PAL_MemFree(ids);
    }
    return ret;
}
