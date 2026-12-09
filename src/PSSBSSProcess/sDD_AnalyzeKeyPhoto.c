/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD_Photo {
    char *data;
    int len;
    int base64;
    int type;
};

struct DeviceData {
    void *owner;
    char pad004[0x28 - 0x004];
    void *core;
    char pad02c[0x428 - 0x02c];
    struct DD_Photo *photo;
};

struct DD_recData {
    char pad00[0x20];
    int last;
    char pad24[0x44 - 0x24];
    void *types;
    void *values;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *internStarRec_PAL_malloc(unsigned int n) __asm__("FUN_08047b68");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void *internStarRec_PAL_realloc(void *p, unsigned int n) __asm__("FUN_080488f8");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_Base64Decode(const char *src, int len, unsigned char *dst, unsigned int *dstLen)
    __asm__("FUN_0804736c");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int PhotoType_fromStr(const char *s, int *out) __asm__("FUN_0808a0ec");
int ObjectAccessCore_Blob_Add(void *core, int objectId, int type, void *data, unsigned int len, int *itemId)
    __asm__("FUN_080c0ddc");

extern const char msg_badRecData[] __asm__("s_082a4150");
extern const char msg_badObjectID[] __asm__("s_082a4188");
extern const char msg_numFailed[] __asm__("s_082a41c0");
extern const char msg_badNum[] __asm__("s_082a420c");
extern const char msg_getFailed[] __asm__("s_082a4244");
extern const char msg_paramNumFailed[] __asm__("s_082a4284");
extern const char msg_mallocFailed[] __asm__("s_082a42d8");
extern const char str_BASE64[] __asm__("s_082a4324");
extern const char msg_callocFailed[] __asm__("s_082a432c");
extern const char msg_reallocFailed[] __asm__("s_082a4370");
extern const char msg_decodeFailed[] __asm__("s_082a43b4");

int sDD_AnalyzeKeyPhoto(struct DeviceData *m, struct DD_recData *pRecData, int *pObjectID) __asm__("FUN_0808ee20");

int sDD_AnalyzeKeyPhoto(struct DeviceData *m, struct DD_recData *pRecData, int *const pObjectID)
{
    int ret = 1;
    unsigned int num = 0;
    unsigned int i = 0;
    char *value = 0;
    char *param = 0;
    unsigned int len = 0;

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
        } else if (GCFStrArray_GetNumOfItems(pRecData->types, &num) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_paramNumFailed);
        } else if (m->photo == 0) {
            m->photo = internStarRec_PAL_malloc(16);
            if (m->photo == 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
            } else {
                StarRec_PAL_memset(m->photo, 0, 16);
                m->photo->type = i;
                m->photo->base64 = i;
                for (; i < num; i++) {
                    if (GCFStrArray_Get(pRecData->types, i, &param) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_getFailed);
                    } else if (StarRec_PAL_strcmp(str_BASE64, param) == 0)
                        m->photo->base64 = 1;
                    else
                        PhotoType_fromStr(param, &m->photo->type);
                }
                if (ret == 1) {
                    len = StarRec_PAL_strlen(value);
                    if ((m->photo->data = internStarRec_PAL_calloc(len, 1)) == 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_callocFailed);
                    } else {
                        StarRec_PAL_memcpy(m->photo->data, value, len);
                        m->photo->len = len;
                    }
                }
            }
        } else {
            len = StarRec_PAL_strlen(value);
            if ((m->photo->data = internStarRec_PAL_realloc(m->photo->data, len + m->photo->len)) == 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_reallocFailed);
            } else {
                StarRec_PAL_memcpy(m->photo->data + m->photo->len, value, len);
                m->photo->len += len;
            }
        }
        if (pRecData->last != 0) {
            unsigned char *data = 0;
            int itemId = 0;
            unsigned int dataLen = 0;

            if (m->photo->base64 != 0) {
                if (m->photo->data[m->photo->len - 1] == '=')
                    m->photo->len--;
                if (m->photo->data[m->photo->len - 1] == '=')
                    m->photo->len--;
                if (StarRec_Base64Decode(m->photo->data, m->photo->len, 0, &len) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_decodeFailed);
                } else if ((data = internStarRec_PAL_malloc(len)) == 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_callocFailed);
                } else if (StarRec_Base64Decode(m->photo->data, m->photo->len, data, &len) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_decodeFailed);
                } else
                    dataLen = len;
            }
            if (ret == 1
                && ObjectAccessCore_Blob_Add(m->core, *pObjectID, m->photo->type,
                                             data != 0 ? data : (unsigned char *)m->photo->data,
                                             data != 0 ? dataLen : m->photo->len, &itemId) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_decodeFailed);
            }
            if (data != 0)
                internStarRec_PAL_free(data);
            if (m->photo != 0) {
                if (m->photo->data != 0)
                    internStarRec_PAL_free(m->photo->data);
                internStarRec_PAL_free(m->photo);
            }
            m->photo = 0;
        }
    }
    return ret;
}
