/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef struct {
    char *buf;
    int len;
    int size;
    int pos;
} dynstring_t;

struct Cmd {
    int pad0;
    char name[0x20];
    int isLast;
    int pad28;
    char pad2c[0x1c];
    void *params;
    void *vals;
};

struct PhotoBuf {
    char *data;
    int len;
    int isBase64;
    int type;
};

struct VCardDyn {
    void *owner;
    void **cfg;
    char pad08[0x18 - 0x08];
    void *core;
    char pad1c[0x50 - 0x1c];
    int objId;
    int devId;
    struct PhotoBuf *photo;
    char pad5c[0x70 - 0x5c];
    int hash;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_AddByInteger(void *a, int v) __asm__("FUN_08048a48");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int ObjectAccessCore_Blob_Add(void *db, int obj, int type, const void *p, int len, int *id) __asm__("FUN_080c0ddc");
int ObjectAccessCore_OICmplx_Add(void *db, int obj, int n, void *a, int *out) __asm__("FUN_08077254");
int ObjectAccessCore_OICmplx_GetCount(void *db, int obj, int n, int *cnt) __asm__("FUN_08077100");
int ObjectAccessCore_OICmplx_GetIDs(void *db, int obj, int n, int **ids, int *cnt) __asm__("FUN_0807766c");
int ObjectAccessCore_OICmplx_SetFields(void *db, int id, int n, void *a, void *b) __asm__("FUN_08077ecc");
int PhotoType_fromStr(const char *s, int *out) __asm__("FUN_080a0954");
int StarRec_Base64Decode(const char *in, int len, void *out, int *outlen) __asm__("FUN_0804736c");
int StarRec_Crc32Update(int crc, const void *p, int len) __asm__("FUN_08048bd0");
void *memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08047040");
void *StarRec_PAL_memcpy(void *d, const void *s, int n) __asm__("FUN_08048e38");
void *StarRec_PAL_memset(void *p, int c, int n) __asm__("FUN_08047174");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(int n, int s) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *internStarRec_PAL_realloc(void *p, int n) __asm__("FUN_080488f8");
int sVCardDyn_AddFieldForHashing(struct VCardDyn *m, const char *s, dynstring_t *ds) __asm__("FUN_080a2408");
int sVCardDyn_AnalyzeKeyAdr(struct VCardDyn *m, struct Cmd *c, int *obj) __asm__("FUN_080a2790");
int sVCardDyn_AnalyzeKeyClass(struct VCardDyn *m, struct Cmd *c, int *obj) __asm__("FUN_080a37f4");
int sVCardDyn_AnalyzeKeyEMail(struct VCardDyn *m, struct Cmd *c, int *obj) __asm__("FUN_080a2b54");
int sVCardDyn_AnalyzeKeyOrg(struct VCardDyn *m, struct Cmd *c, int *obj) __asm__("FUN_080a34c4");
int sVCardDyn_AnalyzeKeySound(struct VCardDyn *m, struct Cmd *c, int *obj) __asm__("FUN_080a2d3c");
int sVCardDyn_AnalyzeKeyTel(struct VCardDyn *m, struct Cmd *c, int *obj) __asm__("FUN_080a2478");
int sVCardDyn_AnalyzeKeyTitle(struct VCardDyn *m, struct Cmd *c, int *obj) __asm__("FUN_080a31d8");
int sVCardDyn_IsPropertyFilteredOutByCfgFile(struct VCardDyn *m, const char *k) __asm__("FUN_080a22f4");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int dynstring_init(dynstring_t **ds) __asm__("FUN_080fc438");
int dynstring_deInit(dynstring_t **ds) __asm__("FUN_080fc518");
int dynstring_length(dynstring_t *ds) __asm__("FUN_080fc804");

extern const char s_082c03a4[] __asm__("d_082c03a1+3");
extern const char s_082c0ae0[] __asm__("d_082c0add+3");
extern const char s_082c0ee0[] __asm__("s_082c0ee0");
extern const char s_082c0f70[] __asm__("s_082c0f70");
extern const char s_082c105c[] __asm__("d_082c1059+3");
extern const char s_082c1074[] __asm__("s_082c1074");
extern const char s_082c11f0[] __asm__("d_082c11ed+3");
extern const char s_082c1458[] __asm__("s_082c1458");
extern const char s_082c1a8c[] __asm__("s_082c1a8c");
extern const char s_082c2000[] __asm__("d_082c1ffd+3");
extern const char s_082c24f8[] __asm__("s_082c24f8");
extern const char s_082c254c[] __asm__("s_082c254c");
extern const char s_082c258c[] __asm__("d_082c258b+1");
extern const char s_082c2590[] __asm__("s_082c2590");
extern const char s_082c25e0[] __asm__("s_082c25e0");
extern const char s_082c2620[] __asm__("s_082c2620");
extern const char s_082c2664[] __asm__("s_082c2664");
extern const char s_082c26b4[] __asm__("s_082c26b4");
extern const char s_082c270c[] __asm__("s_082c270c");
extern const char s_082c2744[] __asm__("s_082c2744");
extern const char s_082c2794[] __asm__("s_082c2794");
extern const char s_082c27f0[] __asm__("s_082c27f0");
extern const char s_082c2850[] __asm__("s_082c2850");
extern const char s_082c288c[] __asm__("s_082c288c");
extern const char s_082c28dc[] __asm__("s_082c28dc");
extern const char s_082c28e8[] __asm__("s_082c28e8");
extern const char s_082c28f4[] __asm__("s_082c28f4");
extern const char s_082c2954[] __asm__("s_082c2954");
extern const char s_082c29a4[] __asm__("s_082c29a4");
extern const char s_082c29f0[] __asm__("s_082c29f0");
extern const char s_082c2a2c[] __asm__("s_082c2a2c");
extern const char s_082c2a7c[] __asm__("s_082c2a7c");
extern const char s_082c2ab8[] __asm__("s_082c2ab8");
extern const char s_082c2b08[] __asm__("s_082c2b08");
extern const char s_082c2b58[] __asm__("s_082c2b58");
extern const char s_082c2bc4[] __asm__("s_082c2bc4");
extern const char s_082c2c0c[] __asm__("s_082c2c0c");
extern const char s_082c2c68[] __asm__("s_082c2c68");
extern const char s_082c2cb8[] __asm__("s_082c2cb8");
extern const char s_082c2d04[] __asm__("s_082c2d04");
extern const char s_082c2d0c[] __asm__("s_082c2d0c");
extern const char s_082c2d58[] __asm__("s_082c2d58");
extern const char s_082c2d60[] __asm__("s_082c2d60");
extern const char s_082c2db0[] __asm__("s_082c2db0");
extern const char s_082c2dec[] __asm__("s_082c2dec");
extern const char s_082c2e28[] __asm__("s_082c2e28");
extern const char s_082c2e78[] __asm__("s_082c2e78");
extern const char s_082c2eb8[] __asm__("s_082c2eb8");
extern const char s_082c2f00[] __asm__("s_082c2f00");
extern const char s_082c2f5c[] __asm__("d_082c2f59+3");
extern const char s_082c2f64[] __asm__("s_082c2f64");
extern const char s_082c2fb8[] __asm__("s_082c2fb8");
extern const char s_082c3000[] __asm__("s_082c3000");
extern const char s_082c304c[] __asm__("s_082c304c");
extern const char s_082c3098[] __asm__("s_082c3098");

int sVCardDyn_AnalyzeTypeProperty(struct VCardDyn *const m, struct Cmd *const c) __asm__("FUN_080a3b14");

static __inline__ void sVCardDyn_FreePhoto(struct VCardDyn *const m)
{
    if (m->photo != 0) {
        if (m->photo->data != 0) {
            internStarRec_PAL_free(m->photo->data);
            m->photo->data = 0;
        }
        internStarRec_PAL_free(m->photo);
        m->photo = 0;
    }
}

static __inline__ int sVCardDyn_AnalyzeKeyName(struct VCardDyn *const m, struct Cmd *const pRecData, int *const pObjectID)
{
    int ret = 1;
    void *list = 0;
    void *names = 0;
    char *last = 0;
    char *first = 0;
    char *mid = 0;
    char *pre = 0;
    char *suf = 0;
    int *ids = 0;
    unsigned int num = 0;
    int count = 0;
    int itemId = 0;
    int idCount = 0;
    dynstring_t *ds;

    if (m == 0) {
        ret = 5;
    } else if (pRecData == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082c254c);
    } else if (pObjectID == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082c0f70);
    } else {
        if (GCFStrArray_GetNumOfItems(pRecData->vals, &num) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2590);
        } else if (num < 5) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c25e0);
        } else if (GCFStrArray_Get(pRecData->vals, 0, &last) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2620);
        } else if (GCFStrArray_Get(pRecData->vals, 1, &first) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2620);
        } else if (GCFStrArray_Get(pRecData->vals, 2, &mid) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2620);
        } else if (GCFStrArray_Get(pRecData->vals, 3, &pre) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2620);
        } else if (GCFStrArray_Get(pRecData->vals, 4, &suf) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2620);
        } else if (GCFStrArray_Init(&list) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2664);
        } else if (ObjectAccessCore_OICmplx_GetCount(m->core, *pObjectID, 1, &count) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c26b4);
        } else if (count > 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c270c);
        } else if (count == 0) {
            if (GCFStrArray_Add(list, first) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082c2744);
            } else if (GCFStrArray_Add(list, last) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082c2744);
            } else if (GCFStrArray_Add(list, s_082c11f0) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082c2744);
            } else if (GCFStrArray_Add(list, s_082c11f0) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082c2744);
            } else if (GCFStrArray_AddByInteger(list, 0) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082c2744);
            } else if (ObjectAccessCore_OICmplx_Add(m->core, *pObjectID, 1, list, &itemId) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082c2794);
            }
        } else if (ObjectAccessCore_OICmplx_GetIDs(m->core, *pObjectID, 1, &ids, &idCount) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c27f0);
        } else if (idCount != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2850);
        } else if (GCFStrArray_Init(&names) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c288c);
        } else if (GCFStrArray_Add(names, s_082c28dc) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2744);
        } else if (GCFStrArray_Add(list, first) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2744);
        } else if (GCFStrArray_Add(names, s_082c28e8) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2744);
        } else if (GCFStrArray_Add(list, last) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2744);
        } else if (ObjectAccessCore_OICmplx_SetFields(m->core, *ids, 1, names, list) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c28f4);
        }
        if (ret == 1) {
            ds = 0;
            if (dynstring_init(&ds) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082c2954);
            } else if (sVCardDyn_AddFieldForHashing(m, s_082c258c, ds) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082c29a4);
            } else if (sVCardDyn_AddFieldForHashing(m, last, ds) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082c29a4);
            } else if (sVCardDyn_AddFieldForHashing(m, first, ds) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082c29a4);
            } else {
                m->hash = StarRec_Crc32Update(m->hash, ds != 0 ? ds->buf : 0, dynstring_length(ds));
            }
            if (ds != 0)
                dynstring_deInit(&ds);
        }
        if (list != 0)
            GCFStrArray_DeInit(&list);
        if (names != 0)
            GCFStrArray_DeInit(&names);
        if (ids != 0)
            internStarRec_PAL_free(ids);
    }
    return ret;
}

static __inline__ int sVCardDyn_AnalyzeKeyUrl(struct VCardDyn *const m, struct Cmd *const pRecData, int *const pObjectID)
{
    int ret = 1;
    void *list = 0;
    char *url = 0;
    unsigned int num = 0;
    int itemId = 0;
    dynstring_t *ds;

    if (m == 0) {
        ret = 5;
    } else if (pRecData == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082c254c);
    } else if (pObjectID == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082c29f0);
    } else {
        if (GCFStrArray_GetNumOfItems(pRecData->vals, &num) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2a2c);
        } else if (num < 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2a7c);
        } else if (GCFStrArray_Get(pRecData->vals, 0, &url) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2ab8);
        } else if (GCFStrArray_Init(&list) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2b08);
        } else if (GCFStrArray_AddByInteger(list, 2) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2b58);
        } else if (GCFStrArray_Add(list, url) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2bc4);
        } else if (ObjectAccessCore_OICmplx_Add(m->core, *pObjectID, 3, list, &itemId) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2c0c);
        }
        if (ret == 1) {
            ds = 0;
            if (dynstring_init(&ds) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082c2c68);
            } else if (sVCardDyn_AddFieldForHashing(m, s_082c105c, ds) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082c2cb8);
            } else if (sVCardDyn_AddFieldForHashing(m, url, ds) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, s_082c2cb8);
            } else {
                m->hash = StarRec_Crc32Update(m->hash, ds != 0 ? ds->buf : 0, dynstring_length(ds));
            }
            if (ds != 0)
                dynstring_deInit(&ds);
        }
        if (list != 0)
            GCFStrArray_DeInit(&list);
    }
    return ret;
}

static __inline__ int sVCardDyn_AnalyzeKeyPhoto(struct VCardDyn *const m, struct Cmd *const pRecData, int *const pObjectID)
{
    int ret = 1;
    unsigned int cnt = 0;
    unsigned int i = 0;
    char *data = 0;
    char *pt = 0;
    unsigned int len = 0;
    char hdr[8];

    if (m == 0) {
        ret = 5;
    } else if (pRecData == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082c2db0);
    } else if (pObjectID == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082c2dec);
    } else {
        if (GCFStrArray_GetNumOfItems(pRecData->vals, &cnt) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2e28);
        } else if (cnt < 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2e78);
        } else if (GCFStrArray_Get(pRecData->vals, 0, &data) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2eb8);
        } else if (GCFStrArray_GetNumOfItems(pRecData->params, &cnt) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, s_082c2f00);
        } else {
            memcpy(hdr, s_082c2f5c, 7);
            if (m->photo == 0)
                m->hash = StarRec_Crc32Update(m->hash, hdr, StarRec_PAL_strlen(hdr));
            len = StarRec_PAL_strlen(data);
            m->hash = StarRec_Crc32Update(m->hash, data, len);
            if (m->photo == 0) {
                m->photo = (struct PhotoBuf *)internStarRec_PAL_malloc(sizeof(struct PhotoBuf));
                if (m->photo == 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, s_082c2f64);
                } else {
                    StarRec_PAL_memset(m->photo, 0, sizeof(struct PhotoBuf));
                    m->photo->isBase64 = 0;
                    m->photo->type = 0;
                    for (i = 0; i < cnt; i++) {
                        if (GCFStrArray_Get(pRecData->params, i, &pt) != 0) {
                            ret = 5;
                            CDispatcher_SendError2Router(m->owner, s_082c2eb8);
                        } else if (StarRec_PAL_strcmp(s_082c1074, pt) == 0) {
                            m->photo->isBase64 = 1;
                        } else {
                            PhotoType_fromStr(pt, &m->photo->type);
                        }
                    }
                    if (ret == 1) {
                        if ((m->photo->data = (char *)internStarRec_PAL_calloc(len, 1)) == 0) {
                            ret = 5;
                            CDispatcher_SendError2Router(m->owner, s_082c2fb8);
                        } else {
                            StarRec_PAL_memcpy(m->photo->data, data, len);
                            m->photo->len = len;
                        }
                    }
                }
            } else if (len != 0) {
                if ((m->photo->data = (char *)internStarRec_PAL_realloc(m->photo->data, len + m->photo->len)) == 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, s_082c3000);
                } else {
                    StarRec_PAL_memcpy(m->photo->data + m->photo->len, data, len);
                    m->photo->len += len;
                }
            }
        }
        if (ret == 1) {
            if (pRecData->isLast != 0) {
                void *buf = 0;
                int blen = 0;
                int bid = 0;

                if (m->photo->len != 0) {
                    if (m->photo->isBase64 != 0) {
                        if (m->photo->data[m->photo->len - 1] == '=')
                            m->photo->len--;
                        if (m->photo->data[m->photo->len - 1] == '=')
                            m->photo->len--;
                        if (StarRec_Base64Decode(m->photo->data, m->photo->len, 0, &len) != 0) {
                            ret = 5;
                            CDispatcher_SendError2Router(m->owner, s_082c304c);
                        } else if ((buf = internStarRec_PAL_malloc(len)) == 0) {
                            ret = 5;
                            CDispatcher_SendError2Router(m->owner, s_082c2fb8);
                        } else if (StarRec_Base64Decode(m->photo->data, m->photo->len, buf, &len) != 0) {
                            ret = 5;
                            CDispatcher_SendError2Router(m->owner, s_082c304c);
                        } else {
                            blen = len;
                        }
                    }
                    if (ret == 1
                        && ObjectAccessCore_Blob_Add(m->core, m->objId, m->photo->type,
                                                     buf != 0 ? buf : (const void *)m->photo->data,
                                                     buf != 0 ? blen : m->photo->len, &bid) != 1) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, s_082c304c);
                    }
                } else {
                    char line[0x80];
                    sprintf(line, s_082c3098, pRecData->name);
                    CDispatcher_SendInfo2Router(m->owner, line);
                }
                if (buf != 0)
                    internStarRec_PAL_free(buf);
                if (m->photo != 0) {
                    if (m->photo->data != 0)
                        internStarRec_PAL_free(m->photo->data);
                    internStarRec_PAL_free(m->photo);
                }
                m->photo = 0;
            }
        }
        if (ret != 1)
            sVCardDyn_FreePhoto(m);
    }
    return ret;
}

int sVCardDyn_AnalyzeTypeProperty(struct VCardDyn *const m, struct Cmd *const c)
{
    int ret = 1;
    char fbuf[0x80];

    if (m == 0) {
        ret = 5;
    } else if (c == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_082c254c);
    } else if (StarRec_PAL_strcmp(s_082c258c, c->name) == 0) {
        if (sVCardDyn_IsPropertyFilteredOutByCfgFile(m, c->name) == 0) {
            ret = sVCardDyn_AnalyzeKeyName(m, c, &m->objId);
        } else {
            sprintf(fbuf, s_082c2d0c, c->name);
            CDispatcher_SendInfo2Router(m->owner, fbuf);
        }
    } else if (StarRec_PAL_strcmp(s_082c03a4, c->name) == 0) {
        if (sVCardDyn_IsPropertyFilteredOutByCfgFile(m, c->name) == 0) {
            ret = sVCardDyn_AnalyzeKeyTel(m, c, &m->objId);
        } else {
            sprintf(fbuf, s_082c2d0c, c->name);
            CDispatcher_SendInfo2Router(m->owner, fbuf);
        }
    } else if (StarRec_PAL_strcmp(s_082c0ae0, c->name) == 0) {
        if (sVCardDyn_IsPropertyFilteredOutByCfgFile(m, c->name) == 0) {
            ret = sVCardDyn_AnalyzeKeyAdr(m, c, &m->objId);
        } else {
            sprintf(fbuf, s_082c2d0c, c->name);
            CDispatcher_SendInfo2Router(m->owner, fbuf);
        }
    } else if (StarRec_PAL_strcmp(s_082c105c, c->name) == 0) {
        if (sVCardDyn_IsPropertyFilteredOutByCfgFile(m, c->name) == 0) {
            ret = sVCardDyn_AnalyzeKeyUrl(m, c, &m->objId);
        } else {
            sprintf(fbuf, s_082c2d0c, c->name);
            CDispatcher_SendInfo2Router(m->owner, fbuf);
        }
    } else if (StarRec_PAL_strcmp(s_082c0ee0, c->name) == 0) {
        if (sVCardDyn_IsPropertyFilteredOutByCfgFile(m, c->name) == 0) {
            ret = sVCardDyn_AnalyzeKeyEMail(m, c, &m->objId);
        } else {
            sprintf(fbuf, s_082c2d0c, c->name);
            CDispatcher_SendInfo2Router(m->owner, fbuf);
        }
    } else if (StarRec_PAL_strcmp(s_082c1458, c->name) == 0) {
        if (sVCardDyn_IsPropertyFilteredOutByCfgFile(m, c->name) == 0) {
            ret = sVCardDyn_AnalyzeKeySound(m, c, &m->objId);
        } else {
            sprintf(fbuf, s_082c2d0c, c->name);
            CDispatcher_SendInfo2Router(m->owner, fbuf);
        }
    } else if (StarRec_PAL_strcmp(s_082c1a8c, c->name) == 0) {
        if (sVCardDyn_IsPropertyFilteredOutByCfgFile(m, c->name) == 0) {
            ret = sVCardDyn_AnalyzeKeyTitle(m, c, &m->objId);
        } else {
            sprintf(fbuf, s_082c2d0c, c->name);
            CDispatcher_SendInfo2Router(m->owner, fbuf);
        }
    } else if (StarRec_PAL_strcmp(s_082c2000, c->name) == 0) {
        if (sVCardDyn_IsPropertyFilteredOutByCfgFile(m, c->name) == 0) {
            ret = sVCardDyn_AnalyzeKeyOrg(m, c, &m->objId);
        } else {
            sprintf(fbuf, s_082c2d0c, c->name);
            CDispatcher_SendInfo2Router(m->owner, fbuf);
        }
    } else if (StarRec_PAL_strcmp(s_082c24f8, c->name) == 0) {
        if (sVCardDyn_IsPropertyFilteredOutByCfgFile(m, c->name) == 0) {
            ret = sVCardDyn_AnalyzeKeyClass(m, c, &m->objId);
        } else {
            sprintf(fbuf, s_082c2d0c, c->name);
            CDispatcher_SendInfo2Router(m->owner, fbuf);
        }
    } else if (StarRec_PAL_strcmp(s_082c2d04, c->name) == 0) {
        if (sVCardDyn_IsPropertyFilteredOutByCfgFile(m, c->name) == 0) {
            ret = sVCardDyn_AnalyzeKeyClass(m, c, &m->objId);
        } else {
            sprintf(fbuf, s_082c2d0c, c->name);
            CDispatcher_SendInfo2Router(m->owner, fbuf);
        }
    } else if (StarRec_PAL_strcmp(s_082c2d58, c->name) == 0) {
        if (sVCardDyn_IsPropertyFilteredOutByCfgFile(m, c->name) == 0) {
            ret = sVCardDyn_AnalyzeKeyPhoto(m, c, &m->objId);
        } else {
            sprintf(fbuf, s_082c2d0c, c->name);
            CDispatcher_SendInfo2Router(m->owner, fbuf);
        }
    } else {
        sprintf(fbuf, s_082c2d60, c->name);
        CDispatcher_SendInfo2Router(m->owner, fbuf);
    }
    return ret;
}
