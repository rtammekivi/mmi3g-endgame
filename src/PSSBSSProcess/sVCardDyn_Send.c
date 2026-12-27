/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
enum AdrType { ADR_TYPE_NONE };

struct VCardDyn {
    void *owner;
    char pad04[0x18 - 0x04];
    void *oacore;
    void *queue;
    char pad20[0x28 - 0x20];
    unsigned int flags;
    char pad2c[0x104 - 0x2c];
    unsigned int sentInterval;
};

struct VCardDyn_msg {
    int status;
};

struct MsgQueue_status {
    int count;
    int f4;
    int f8;
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int GCFStrArray_GetAsInteger(void *a, int idx, int *v) __asm__("FUN_08046df4");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_RemoveAll(void *a) __asm__("FUN_080473dc");
int ObjectAccessCore_OICmplx_GetEqual(void *db, int objectId, int cmplxTypeId, void ***items, unsigned int *count) __asm__("FUN_08078884");
int VCardDyn_TelTypeToStrArray(int mask, void *arr) __asm__("FUN_080a0a60");
int AdrType_toStr(enum AdrType v, const char **out) __asm__("FUN_080a0860");
int VCardClass_toStr(int v, const char **out) __asm__("FUN_080a0938");
int VCardDyn_DAExportVCard_Call(struct VCardDyn *m, const char *pType, const char *pKey, long complete, void *params,
                                void *values) __asm__("FUN_0809f850");
int VCardDyn_VCardSent_Event(struct VCardDyn *m, int count) __asm__("FUN_0809fc68");
int sVCardDyn_ClearMsgQueue(struct VCardDyn *m) __asm__("FUN_0809c200");
int MsgQueue_GetStatus(void *queue, struct MsgQueue_status *st) __asm__("FUN_08048428");
int StarRec_PAL_MsgQueueReceive(void *q, struct VCardDyn_msg **msg) __asm__("FUN_08047adc");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

extern const char msg_badList[] __asm__("s_082b55fc");
extern const char msg_notOpened[] __asm__("d_082b5634");
extern const char msg_abort[] __asm__("s_082b5698");
extern const char msg_numOfItems[] __asm__("s_082b56ec");
extern const char msg_getObjectId[] __asm__("s_082b5730");
extern const char str_VCARD[] __asm__("s_082b5774");
extern const char str_BEGIN[] __asm__("s_082b577c");
extern const char msg_export1[] __asm__("s_082b5784");
extern const char msg_versionInit[] __asm__("s_082b57cc");
extern const char str_21[] __asm__("d_082b5814");
extern const char msg_versionAdd[] __asm__("s_082b5818");
extern const char str_PROPERTY[] __asm__("s_082b5860");
extern const char str_VERSION[] __asm__("s_082b586c");
extern const char msg_versionExport[] __asm__("s_082b5874");
extern const char msg_nameInit[] __asm__("s_082b58c8");
extern const char msg_nameGetEqual[] __asm__("s_082b590c");
extern const char msg_nameGet[] __asm__("s_082b5960");
extern const char msg_nameClass[] __asm__("s_082b59a4");
extern const char str_empty[] __asm__("d_082b59f0");
extern const char str_NAME[] __asm__("s_082b59f4");
extern const char msg_nameAdd[] __asm__("s_082b59fc");
extern const char str_CLASS[] __asm__("s_082b5a40");
extern const char msg_nameExport[] __asm__("s_082b5a48");
extern const char msg_nameRemoveAll[] __asm__("s_082b5a98");
extern const char msg_telInit1[] __asm__("s_082b5ae0");
extern const char msg_telInit2[] __asm__("s_082b5b2c");
extern const char msg_telGetEqual[] __asm__("s_082b5b78");
extern const char msg_telGet[] __asm__("s_082b5bd4");
extern const char msg_telAdd[] __asm__("s_082b5c1c");
extern const char msg_telGetAsInteger[] __asm__("s_082b5c64");
extern const char str_TEL[] __asm__("d_082b5cb4");
extern const char msg_telExport[] __asm__("s_082b5cb8");
extern const char msg_telRemoveValues[] __asm__("s_082b5d0c");
extern const char msg_telRemoveParams[] __asm__("s_082b5d64");
extern const char msg_adrInit1[] __asm__("s_082b5dbc");
extern const char msg_adrInit2[] __asm__("s_082b5e00");
extern const char msg_adrGetEqual[] __asm__("s_082b5e44");
extern const char msg_adrGetAsInteger[] __asm__("s_082b5e98");
extern const char msg_adrType[] __asm__("s_082b5ee4");
extern const char msg_adrGet[] __asm__("s_082b5f3c");
extern const char msg_adrAdd[] __asm__("s_082b5f80");
extern const char str_ADR[] __asm__("d_082b5fc4");
extern const char msg_adrExport[] __asm__("s_082b5fc8");
extern const char msg_adrRemoveValues[] __asm__("s_082b6018");
extern const char msg_adrRemoveParams[] __asm__("s_082b606c");
extern const char msg_webInit[] __asm__("s_082b60c0");
extern const char msg_webGetEqual[] __asm__("s_082b6108");
extern const char msg_webGetAsInteger[] __asm__("s_082b6160");
extern const char msg_webGet[] __asm__("s_082b61b0");
extern const char msg_webAdd[] __asm__("s_082b61f8");
extern const char str_EMAIL[] __asm__("s_082b6240");
extern const char str_URL[] __asm__("d_082b6248");
extern const char msg_webExport[] __asm__("s_082b624c");
extern const char msg_webRemoveAll[] __asm__("s_082b62a0");
extern const char msg_addInit[] __asm__("s_082b62ec");
extern const char msg_addGetEqual[] __asm__("s_082b6338");
extern const char msg_addGetTitle[] __asm__("s_082b6394");
extern const char msg_addGetOrg[] __asm__("s_082b63e8");
extern const char msg_addAdd[] __asm__("s_082b6430");
extern const char str_TITLE[] __asm__("s_082b6478");
extern const char msg_addExport[] __asm__("s_082b6480");
extern const char msg_addRemoveAll[] __asm__("s_082b64d4");
extern const char str_ORG[] __asm__("d_082b6524");
extern const char str_END[] __asm__("d_082b6528");
extern const char msg_export2[] __asm__("s_082b652c");
extern const char msg_queueStatus[] __asm__("s_082b6574");
extern const char msg_queueReceive[] __asm__("s_082b65b4");
extern const char msg_badMsg[] __asm__("s_082b65f4");
extern const char msg_timeout[] __asm__("s_082b6624");
extern const char str_ERROR[] __asm__("s_082b667c");
extern const char msg_export3[] __asm__("s_082b6684");

int sVCardDyn_Send(struct VCardDyn *m, void *pObjectIDList) __asm__("FUN_0809c2c4");

static __inline__ int sVCardDyn_SendVersionInfo(struct VCardDyn *const m, int objectId)
{
    int ret = 1;
    void *values = 0;

    if (m == 0)
        ret = 5;
    else if (objectId == 0)
        ret = 5;
    else if (GCFStrArray_Init(&values) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_versionInit);
    } else if (GCFStrArray_Add(values, str_21) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_versionAdd);
    } else if (VCardDyn_DAExportVCard_Call(m, str_PROPERTY, str_VERSION, 1, 0, values) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_versionExport);
    }
    if (values != 0)
        GCFStrArray_DeInit(&values);
    return ret;
}

static __inline__ int sVCardDyn_SendNameItem(struct VCardDyn *const m, int objectId)
{
    int ret = 1;
    const char *empty = str_empty;
    void **items = 0;
    void *values = 0;
    char *first = 0;
    char *last = 0;
    int cls = 0;
    const char *clsStr = 0;
    unsigned int count = 0;
    unsigned int i = 0;

    if (m == 0)
        ret = 5;
    else if (GCFStrArray_Init(&values) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_nameInit);
    } else if (ObjectAccessCore_OICmplx_GetEqual(m->oacore, objectId, 1, &items, &count) != 1) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_nameGetEqual);
    } else {
        while (i < count && ret == 1) {
            if (GCFStrArray_Get(items[i], 2, &last) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_nameGet);
            } else if (GCFStrArray_Get(items[i], 3, &first) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_nameGet);
            } else if (GCFStrArray_GetAsInteger(items[i], 6, &cls) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_nameGet);
            } else if (VCardClass_toStr(cls, &clsStr) == 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_nameClass);
            } else if (GCFStrArray_Add(values, first) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_nameAdd);
            } else if (GCFStrArray_Add(values, last) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_nameAdd);
            } else if (GCFStrArray_Add(values, empty) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_nameAdd);
            } else if (GCFStrArray_Add(values, empty) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_nameAdd);
            } else if (GCFStrArray_Add(values, empty) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_nameAdd);
            } else if (VCardDyn_DAExportVCard_Call(m, str_PROPERTY, str_NAME, 1, 0, values) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_nameExport);
            } else if (GCFStrArray_RemoveAll(values) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_nameRemoveAll);
            } else if (cls == 0) {
                ret = 1;
            } else if (GCFStrArray_Add(values, clsStr) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_nameAdd);
            } else if (VCardDyn_DAExportVCard_Call(m, str_PROPERTY, str_CLASS, 1, 0, values) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_nameExport);
            } else if (GCFStrArray_RemoveAll(values) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_nameRemoveAll);
            }
            i++;
        }
    }
    if (values != 0)
        GCFStrArray_DeInit(&values);
    if (items != 0) {
        for (i = 0; i < count; i++) {
            if (items[i] != 0)
                GCFStrArray_DeInit(&items[i]);
        }
        internStarRec_PAL_free(items);
    }
    return ret;
}

static __inline__ int sVCardDyn_SendPhonebookItem(struct VCardDyn *const m, int objectId)
{
    int ret = 1;
    char *number = 0;
    int type = 0;
    void **items = 0;
    void *params = 0;
    void *values = 0;
    unsigned int count = 0;
    unsigned int i = 0;

    if (m == 0)
        ret = 5;
    else if (GCFStrArray_Init(&values) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_telInit1);
    } else if (GCFStrArray_Init(&params) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_telInit2);
    } else if (ObjectAccessCore_OICmplx_GetEqual(m->oacore, objectId, 2, &items, &count) != 1) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_telGetEqual);
    } else {
        while (i < count && ret == 1) {
            if (GCFStrArray_Get(items[i], 2, &number) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_telGet);
            } else if (GCFStrArray_GetAsInteger(items[i], 4, &type) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_telGetAsInteger);
            } else if (GCFStrArray_Add(values, number) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_telAdd);
            } else if (VCardDyn_TelTypeToStrArray(type, params) == 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_telGetAsInteger);
            } else if (VCardDyn_DAExportVCard_Call(m, str_PROPERTY, str_TEL, 1, params, values) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_telExport);
            } else if (GCFStrArray_RemoveAll(values) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_telRemoveValues);
            } else if (GCFStrArray_RemoveAll(params) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_telRemoveParams);
            }
            i++;
        }
    }
    if (values != 0)
        GCFStrArray_DeInit(&values);
    if (params != 0)
        GCFStrArray_DeInit(&params);
    if (items != 0) {
        for (i = 0; i < count; i++) {
            if (items[i] != 0)
                GCFStrArray_DeInit(&items[i]);
        }
        internStarRec_PAL_free(items);
    }
    return ret;
}

static __inline__ int sVCardDyn_SendAddrItem(struct VCardDyn *const m, int objectId)
{
    int ret = 1;
    char *poBox = 0;
    char *extended = 0;
    char *street = 0;
    char *city = 0;
    char *zip = 0;
    char *country = 0;
    void *params = 0;
    void **items = 0;
    void *values = 0;
    const char *typeStr = 0;
    unsigned int count = 0;
    unsigned int i = 0;
    enum AdrType type = 0;

    if (m == 0)
        ret = 5;
    else if (GCFStrArray_Init(&values) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_adrInit1);
    } else if (GCFStrArray_Init(&params) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_adrInit2);
    } else if (ObjectAccessCore_OICmplx_GetEqual(m->oacore, objectId, 5, &items, &count) != 1) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_adrGetEqual);
    } else {
        while (i < count && ret == 1) {
            if (GCFStrArray_GetAsInteger(items[i], 2, (int *) &type) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_adrGetAsInteger);
            } else if (AdrType_toStr(type, &typeStr) == 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_adrType);
            } else if (GCFStrArray_Get(items[i], 3, &country) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_adrGet);
            } else if (GCFStrArray_Get(items[i], 4, &city) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_adrGet);
            } else if (GCFStrArray_Get(items[i], 5, &street) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_adrGet);
            } else if (GCFStrArray_Get(items[i], 6, &zip) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_adrGet);
            } else if (GCFStrArray_Get(items[i], 7, &extended) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_adrGet);
            } else if (GCFStrArray_Get(items[i], 8, &poBox) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_adrGet);
            } else if (GCFStrArray_Add(values, poBox) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_adrAdd);
            } else if (GCFStrArray_Add(values, str_empty) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_adrAdd);
            } else if (GCFStrArray_Add(values, extended) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_adrAdd);
            } else if (GCFStrArray_Add(values, street) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_adrAdd);
            } else if (GCFStrArray_Add(values, city) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_adrAdd);
            } else if (GCFStrArray_Add(values, zip) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_adrAdd);
            } else if (GCFStrArray_Add(values, country) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_adrAdd);
            } else if (type != 0) {
                if (GCFStrArray_Add(params, typeStr) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_adrAdd);
                }
            }
            if (VCardDyn_DAExportVCard_Call(m, str_PROPERTY, str_ADR, 1, params, values) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_adrExport);
            } else if (GCFStrArray_RemoveAll(values) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_adrRemoveValues);
            } else if (GCFStrArray_RemoveAll(params) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_adrRemoveParams);
            }
            i++;
        }
    }
    if (values != 0)
        GCFStrArray_DeInit(&values);
    if (params != 0)
        GCFStrArray_DeInit(&params);
    if (items != 0) {
        for (i = 0; i < count; i++) {
            if (items[i] != 0)
                GCFStrArray_DeInit(&items[i]);
        }
        internStarRec_PAL_free(items);
    }
    return ret;
}

static __inline__ int sVCardDyn_SendWebdataItem(struct VCardDyn *const m, int objectId)
{
    int ret = 1;
    char *address = 0;
    int type = 0;
    void **items = 0;
    void *values = 0;
    unsigned int count = 0;
    unsigned int i = 0;

    if (m == 0)
        ret = 5;
    else if (GCFStrArray_Init(&values) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_webInit);
    } else if (ObjectAccessCore_OICmplx_GetEqual(m->oacore, objectId, 3, &items, &count) != 1) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_webGetEqual);
    } else {
        while (i < count && ret == 1) {
            if (GCFStrArray_GetAsInteger(items[i], 2, &type) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_webGetAsInteger);
            } else if (GCFStrArray_Get(items[i], 3, &address) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_webGet);
            } else if (GCFStrArray_Add(values, address) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_webAdd);
            } else {
                switch (type) {
                case 1:
                    if (VCardDyn_DAExportVCard_Call(m, str_PROPERTY, str_EMAIL, 1, 0, values) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_webExport);
                    }
                    break;
                case 2:
                    if (VCardDyn_DAExportVCard_Call(m, str_PROPERTY, str_URL, 1, 0, values) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_webExport);
                    }
                    break;
                }
            }
            if (GCFStrArray_RemoveAll(values) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_webRemoveAll);
            }
            i++;
        }
    }
    if (values != 0)
        GCFStrArray_DeInit(&values);
    if (items != 0) {
        for (i = 0; i < count; i++) {
            if (items[i] != 0)
                GCFStrArray_DeInit(&items[i]);
        }
        internStarRec_PAL_free(items);
    }
    return ret;
}

static __inline__ int sVCardDyn_SendAdditionalItem(struct VCardDyn *const m, int objectId)
{
    int ret = 1;
    char *title = 0;
    void **items = 0;
    void *values = 0;
    char *org = 0;
    unsigned int count = 0;
    unsigned int i = 0;

    if (m == 0)
        ret = 5;
    else if (GCFStrArray_Init(&values) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_addInit);
    } else if (ObjectAccessCore_OICmplx_GetEqual(m->oacore, objectId, 4, &items, &count) != 1) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_addGetEqual);
    } else {
        while (i < count && ret == 1) {
            if (GCFStrArray_Get(items[i], 2, &title) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addGetTitle);
            } else if (GCFStrArray_Get(items[i], 3, &org) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addGetOrg);
            } else {
                if (StarRec_PAL_strlen(title) != 0) {
                    if (GCFStrArray_Add(values, title) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_addAdd);
                    } else if (VCardDyn_DAExportVCard_Call(m, str_PROPERTY, str_TITLE, 1, 0, values) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_addExport);
                    } else if (GCFStrArray_RemoveAll(values) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_addRemoveAll);
                    }
                }
                if (StarRec_PAL_strlen(org) != 0) {
                    if (GCFStrArray_Add(values, org) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_addAdd);
                    } else if (GCFStrArray_Add(values, str_empty) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_addAdd);
                    } else if (VCardDyn_DAExportVCard_Call(m, str_PROPERTY, str_ORG, 1, 0, values) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_addExport);
                    } else if (GCFStrArray_RemoveAll(values) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_addRemoveAll);
                    }
                }
            }
            i++;
        }
    }
    if (values != 0)
        GCFStrArray_DeInit(&values);
    if (items != 0) {
        for (i = 0; i < count; i++) {
            if (items[i] != 0)
                GCFStrArray_DeInit(&items[i]);
        }
        internStarRec_PAL_free(items);
    }
    return ret;
}

static __inline__ int sVCardDyn_SendPhotoItem(struct VCardDyn *m)
{
    int ret = 1;

    if (m == 0)
        ret = 5;
    return ret;
}

#define NEXT(call, next) \
    ret = call; \
    if (ret == 1) \
        state = next; \
    else \
        state = 5

#define FAIL(msg) \
    ret = 5; \
    state = 0; \
    CDispatcher_SendError2Router(m->owner, msg)

int sVCardDyn_Send(struct VCardDyn *const m, void *pObjectIDList)
{
    int ret = 1;
    int state = 1;
    struct MsgQueue_status status;
    int objectId = 0;
    unsigned int count = 0;
    struct VCardDyn_msg *msg;
    unsigned int idx = 0;
    int timeout = 0;

    memset(&status, 0, sizeof status);
    msg = 0;
    if (m == 0)
        ret = 5;
    else if (pObjectIDList == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_badList);
    } else if (!(m->flags & 1)) {
        ret = 3;
        CDispatcher_SendInfo2Router(m->owner, msg_notOpened);
    } else {
        while (state != 0) {
            if (!(m->flags & 1)) {
                ret = 6;
                state = 0;
                CDispatcher_SendInfo2Router(m->owner, msg_abort);
            } else {
                switch (state) {
                case 1:
                    if (GCFStrArray_GetNumOfItems(pObjectIDList, &count) != 0) {
                        FAIL(msg_numOfItems);
                    } else
                        state = 2;
                    break;
                case 2:
                    if (idx < count) {
                        if (GCFStrArray_GetAsInteger(pObjectIDList, idx, &objectId) != 0) {
                            FAIL(msg_getObjectId);
                        } else
                            state = 3;
                    } else
                        state = 0;
                    break;
                case 3:
                    if (VCardDyn_DAExportVCard_Call(m, str_VCARD, str_BEGIN, 1, 0, 0) != 0) {
                        FAIL(msg_export1);
                    } else
                        state = 6;
                    break;
                case 6:
                    NEXT(sVCardDyn_SendVersionInfo(m, objectId), 7);
                    break;
                case 7:
                    NEXT(sVCardDyn_SendNameItem(m, objectId), 8);
                    break;
                case 8:
                    NEXT(sVCardDyn_SendPhonebookItem(m, objectId), 9);
                    break;
                case 9:
                    NEXT(sVCardDyn_SendAddrItem(m, objectId), 10);
                    break;
                case 10:
                    NEXT(sVCardDyn_SendWebdataItem(m, objectId), 11);
                    break;
                case 11:
                    NEXT(sVCardDyn_SendAdditionalItem(m, objectId), 12);
                    break;
                case 12:
                    NEXT(sVCardDyn_SendPhotoItem(m), 4);
                    break;
                case 4:
                    sVCardDyn_ClearMsgQueue(m);
                    if (VCardDyn_DAExportVCard_Call(m, str_VCARD, str_END, 1, 0, 0) != 0) {
                        FAIL(msg_export2);
                    } else {
                        timeout = 300;
                        state = 13;
                    }
                    break;
                case 13:
                    if (MsgQueue_GetStatus(m->queue, &status) != 0) {
                        FAIL(msg_queueStatus);
                    } else if (status.count > 0)
                        state = 14;
                    else
                        state = 15;
                    break;
                case 14:
                    if (StarRec_PAL_MsgQueueReceive(m->queue, &msg) != 0) {
                        FAIL(msg_queueReceive);
                    } else if (msg == 0) {
                        FAIL(msg_badMsg);
                    } else {
                        if (msg->status != 0) {
                            ret = 5;
                            state = 0;
                        } else {
                            idx++;
                            if (m->sentInterval != 0 && idx % m->sentInterval == 0)
                                VCardDyn_VCardSent_Event(m, idx);
                            state = 2;
                        }
                        internStarRec_PAL_free(msg);
                        msg = 0;
                    }
                    break;
                case 15:
                    if (--timeout != 0) {
                        StarRec_PAL_msleep(200);
                        state = 13;
                    } else {
                        CDispatcher_SendError2Router(m->owner, msg_timeout);
                        ret = 5;
                        state = 0;
                    }
                    break;
                case 5:
                    if (VCardDyn_DAExportVCard_Call(m, str_VCARD, str_ERROR, 1, 0, 0) != 0) {
                        FAIL(msg_export3);
                    } else {
                        ret = 5;
                        state = 0;
                    }
                    break;
                }
            }
        }
        sVCardDyn_ClearMsgQueue(m);
    }
    return ret;
}
