/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDyn {
    void *owner;
    char pad04[0x18 - 0x04];
    void *core;
    char pad1c[0x70 - 0x1c];
    int hash;
};

struct VCardDyn_recData {
    char pad00[0x4c];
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
int dynstring_init(dynstring_t **ds) __asm__("FUN_080fc438");
int dynstring_length(dynstring_t *ds) __asm__("FUN_080fc804");
int dynstring_free(dynstring_t **ds) __asm__("FUN_080fc518");
int StarRec_Crc32Update(int crc, const void *p, int len) __asm__("FUN_08048bd0");
int sVCardDyn_AddFieldForHashing(struct VCardDyn *vc, const char *pField, void *pDSStringToHash) __asm__("FUN_080a2408");
int ObjectAccessCore_OICmplx_Add(void *db, int id, int type, void *values, int *objectId) __asm__("FUN_08077254");

extern const char msg_badRecData[] __asm__("s_082c0bcc");
extern const char msg_badObjectID[] __asm__("s_082c0c08");
extern const char msg_numFailed[] __asm__("s_082c0c44");
extern const char msg_badNum[] __asm__("s_082c0c94");
extern const char msg_getFailed[] __asm__("s_082c0cd4");
extern const char msg_initFailed[] __asm__("s_082c0d24");
extern const char msg_addTypeFailed[] __asm__("s_082c0d74");
extern const char msg_addEMailFailed[] __asm__("s_082c0de4");
extern const char msg_oiAddFailed[] __asm__("s_082c0e30");
extern const char msg_dsInitFailed[] __asm__("s_082c0e90");
extern const char key_email[] __asm__("s_082c0ee0");
extern const char msg_hashFailed[] __asm__("s_082c0ee8");

int sVCardDyn_AnalyzeKeyEMail(struct VCardDyn *m, struct VCardDyn_recData *pRecData, int *pObjectID)
    __asm__("FUN_080a2b54");

int sVCardDyn_AnalyzeKeyEMail(struct VCardDyn *m, struct VCardDyn_recData *pRecData, int *pObjectID)
{
    int ret = 1;
    void *list = 0;
    char *value = 0;
    unsigned int num = 0;
    int itemId = 0;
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
        if (GCFStrArray_GetNumOfItems(pRecData->values, &num) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_numFailed);
        } else if (num == 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_badNum);
        } else if (GCFStrArray_Get(pRecData->values, 0, &value) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_getFailed);
        } else if (GCFStrArray_Init(&list) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_initFailed);
        } else if (GCFStrArray_AddByInteger(list, 1) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_addTypeFailed);
        } else if (GCFStrArray_Add(list, value) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_addEMailFailed);
        } else if (ObjectAccessCore_OICmplx_Add(m->core, *pObjectID, 3, list, &itemId) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_oiAddFailed);
        }
        if (ret == 1) {
            ds = 0;
            if (dynstring_init(&ds) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_dsInitFailed);
            } else if (sVCardDyn_AddFieldForHashing(m, key_email, ds) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_hashFailed);
            } else if (sVCardDyn_AddFieldForHashing(m, value, ds) != 1) {

                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_hashFailed);
            } else
                m->hash = StarRec_Crc32Update(m->hash, ds != 0 ? ds->str : 0, dynstring_length(ds));
            if (ds != 0)
                dynstring_free(&ds);
        }
        if (list != 0)
            GCFStrArray_DeInit(&list);
    }
    return ret;
}
