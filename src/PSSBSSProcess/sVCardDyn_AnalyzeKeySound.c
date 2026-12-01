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
    void *params;
    void *values;
};

typedef struct {
    char *str;
} dynstring_t;

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_AddByInteger(void *a, int v) __asm__("FUN_08048a48");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int dynstring_init(dynstring_t **ds) __asm__("FUN_080fc438");
int dynstring_length(dynstring_t *ds) __asm__("FUN_080fc804");
int dynstring_free(dynstring_t **ds) __asm__("FUN_080fc518");
int StarRec_Crc32Update(int crc, const void *p, int len) __asm__("FUN_08048bd0");
int sVCardDyn_AddFieldForHashing(struct VCardDyn *vc, const char *pField, void *pDSStringToHash) __asm__("FUN_080a2408");
int ObjectAccessCore_OICmplx_GetCount(void *db, int objectId, int cmplxTypeId, int *count) __asm__("FUN_08077100");
int ObjectAccessCore_OICmplx_GetIDs(void *db, int objectId, int cmplxTypeId, int **ids, int *count)
    __asm__("FUN_0807766c");
int ObjectAccessCore_OICmplx_Add(void *db, int id, int type, void *values, int *objectId) __asm__("FUN_08077254");
int ObjectAccessCore_OICmplx_SetFields(void *db, int item, int type, void *names, void *values) __asm__("FUN_08077ecc");

extern const char str_empty[] __asm__("d_082c11ed+3");
extern const char msg_badRecData[] __asm__("s_082c0f34");
extern const char msg_badObjectID[] __asm__("s_082c0f70");
extern const char msg_paramNumFailed[] __asm__("s_082c0fac");
extern const char msg_getFailed[] __asm__("s_082c1008");
extern const char key_irmcN[] __asm__("s_082c1050");
extern const char key_url[] __asm__("d_082c1059+3");
extern const char key_wave[] __asm__("s_082c1060");
extern const char key_pcm[] __asm__("d_082c1065+3");
extern const char key_aiff[] __asm__("s_082c106c");
extern const char key_base64[] __asm__("s_082c1074");
extern const char msg_numFailed[] __asm__("s_082c107c");
extern const char msg_badNum[] __asm__("s_082c10cc");
extern const char msg_initFailed[] __asm__("s_082c110c");
extern const char msg_countFailed[] __asm__("s_082c115c");
extern const char msg_tooMany[] __asm__("s_082c11b4");
extern const char msg_addValuesFailed[] __asm__("s_082c11f4");
extern const char msg_oiAddFailed[] __asm__("s_082c1244");
extern const char msg_getIDsFailed[] __asm__("s_082c12a0");
extern const char msg_oneID[] __asm__("s_082c1300");
extern const char msg_initNamesFailed[] __asm__("s_082c133c");
extern const char key_familySnd[] __asm__("s_082c138c");
extern const char key_firstSnd[] __asm__("s_082c1398");
extern const char msg_setFieldsFailed[] __asm__("s_082c13a4");
extern const char msg_dsInitFailed[] __asm__("s_082c1408");
extern const char key_sound[] __asm__("s_082c1458");
extern const char msg_hashFailed[] __asm__("s_082c1460");
extern const char msg_ignoreUrl[] __asm__("s_082c14ac");
extern const char msg_ignoreFile[] __asm__("s_082c14e4");
extern const char msg_ignoreInvalid[] __asm__("s_082c151c");

int sVCardDyn_AnalyzeKeySound(struct VCardDyn *m, struct VCardDyn_recData *pRecData, int *pObjectID)
    __asm__("FUN_080a2d3c");

int sVCardDyn_AnalyzeKeySound(struct VCardDyn *m, struct VCardDyn_recData *pRecData, int *pObjectID)
{
    int ret = 1;
    void *list = 0;
    void *names = 0;
    char *pFamily = 0;
    char *pFirst = 0;
    int *ids = 0;
    unsigned int num = 0;
    int count = 0;
    int itemId = 0;
    int idCount = 0;
    char *param;
    unsigned int flags;
    unsigned int i;
    dynstring_t *ds;

    if (m == 0)
        ret = 5;
    else if (pRecData == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_badRecData);
    } else if (pObjectID == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_badObjectID);
    } else {
        i = 0;
        param = 0;
        flags = 0;
        if (GCFStrArray_GetNumOfItems(pRecData->params, &num) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_paramNumFailed);
        }
        if (num != 0) {
            for (i = 0; i < num; i++) {
                if (GCFStrArray_Get(pRecData->params, i, &param) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_getFailed);
                }
                if (StarRec_PAL_strcmp(key_irmcN, param) == 0)
                    flags |= 1;
                else if (StarRec_PAL_strcmp(key_url, param) == 0)
                    flags |= 2;
                else if (StarRec_PAL_strcmp(key_wave, param) == 0)
                    flags |= 4;
                else if (StarRec_PAL_strcmp(key_pcm, param) == 0)
                    flags |= 4;
                else if (StarRec_PAL_strcmp(key_aiff, param) == 0)
                    flags |= 4;
                else if (StarRec_PAL_strcmp(key_base64, param) == 0)
                    ;
            }
        }
        if (GCFStrArray_GetNumOfItems(pRecData->values, &num) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_numFailed);
        }
        if (flags <= 1) {
            if (num == 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_badNum);
            } else {
                if (GCFStrArray_Get(pRecData->values, 0, &pFamily) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_getFailed);
                }
                if (num > 1) {
                    if (GCFStrArray_Get(pRecData->values, 1, &pFirst) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_getFailed);
                    }
                }
            }
            if (GCFStrArray_Init(&list) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            } else if (ObjectAccessCore_OICmplx_GetCount(m->core, *pObjectID, 1, &count) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_countFailed);
            } else if (count > 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_tooMany);
            } else if (count == 0) {
                if (GCFStrArray_Add(list, str_empty) != 0 || GCFStrArray_Add(list, str_empty) != 0
                    || GCFStrArray_Add(list, pFirst) != 0 || GCFStrArray_Add(list, pFamily) != 0
                    || GCFStrArray_AddByInteger(list, 0) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_addValuesFailed);
                } else if (ObjectAccessCore_OICmplx_Add(m->core, *pObjectID, 1, list, &itemId) != 1) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_oiAddFailed);
                }
            } else if (ObjectAccessCore_OICmplx_GetIDs(m->core, *pObjectID, 1, &ids, &idCount) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_getIDsFailed);
            } else if (idCount != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_oneID);
            } else {
                if (GCFStrArray_Init(&names) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_initNamesFailed);
                } else if (GCFStrArray_Add(names, key_familySnd) != 0 || GCFStrArray_Add(list, pFamily) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_addValuesFailed);
                }
                if (num > 1) {
                    if (GCFStrArray_Add(names, key_firstSnd) != 0 || GCFStrArray_Add(list, pFirst) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_addValuesFailed);
                    }
                }
                if (ObjectAccessCore_OICmplx_SetFields(m->core, *ids, 1, names, list) != 1) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_setFieldsFailed);
                }
            }
            if (ret == 1) {
                ds = 0;
                if (dynstring_init(&ds) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_dsInitFailed);
                } else if (sVCardDyn_AddFieldForHashing(m, key_sound, ds) != 1
                           || sVCardDyn_AddFieldForHashing(m, pFamily, ds) != 1) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_hashFailed);
                }
                if (num > 1) {
                    if (sVCardDyn_AddFieldForHashing(m, pFirst, ds) != 1) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_hashFailed);
                    }
                }
                m->hash = StarRec_Crc32Update(m->hash, ds != 0 ? ds->str : 0, dynstring_length(ds));
                if (ds != 0)
                    dynstring_free(&ds);
            }
        } else {
            if (flags == 2) {
                ret = 1;
                CDispatcher_SendInfo2Router(m->owner, msg_ignoreUrl);
            } else if (flags == 4) {
                ret = 1;
                CDispatcher_SendInfo2Router(m->owner, msg_ignoreFile);
            } else {
                ret = 1;
                CDispatcher_SendInfo2Router(m->owner, msg_ignoreInvalid);
            }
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
