/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad004[0x28 - 0x04];
    void *db;
    char pad02c[0x418 - 0x02c];
    unsigned int downloaded;
    int numEntries;
    int summation;
    int summationMax;
    char pad428[0x640 - 0x428];
    int maxEntries;
    char pad644[0x6e0 - 0x644];
    unsigned int eventInterval;
};

struct DdPbEntry {
    int index;
    char name[64];
    char number[0x84 - 0x44];
    unsigned int telType;
    int numberType;
    char pad8c[0xcc - 0x8c];
    int category;
};

struct OA_object {
    int id;
    int deviceId;
    int type;
    int parent;
    char timestamp[20];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_AddByInteger(void *a, int v) __asm__("FUN_08048a48");
int GCFStrArray_RemoveAll(void *a) __asm__("FUN_080473dc");
int ObjectAccessCore_Object_AddV2(void *db, struct OA_object *obj) __asm__("FUN_08075924");
int ObjectAccessCore_Object_CalculateHashcode(void *db, int id, int *hashcode) __asm__("FUN_08076308");
int ObjectAccessCore_OICmplx_Add(void *db, int id, int type, void *values, int *objectId) __asm__("FUN_08077254");
int ObjectAccessCore_OICmplx_GetObjects(void *core, int device, int type, const char *filter, int **objs, int **items,
    int *count) __asm__("FUN_0807821c");
int ObjectAccessCore_OICmplx_NormalizeNumber(const char *in, char *out, int n) __asm__("FUN_08079264");
int DD_DownloadedEntries_Event(struct DD *p) __asm__("FUN_08084c40");
int DeviceData_TelType_fromIndex(unsigned int idx, int *out) __asm__("FUN_08089e98");

extern const char msg_badEntry[] __asm__("s_082a289c");
extern const char msg_maxEntries[] __asm__("s_082a28d8");
extern const char msg_initFailed[] __asm__("s_082a2914");
extern const char msg_summation[] __asm__("s_082a2968");
extern const char str_noTimestamp[] __asm__("s_082a29a4");
extern const char msg_badType[] __asm__("s_082a29b8");
extern const char fmt_idx[] __asm__("s_082a29f8");
extern const char msg_getIdsFailed[] __asm__("s_082a2a00");
extern const char msg_objectAddFailed[] __asm__("s_082a2a64");
extern const char str_empty[] __asm__("s_082a2abc");
extern const char msg_addFailed[] __asm__("s_082a2ac0");
extern const char msg_addIntFailed[] __asm__("s_082a2b14");
extern const char msg_cmplxAdd1Failed[] __asm__("s_082a2b70");
extern const char msg_removeAllFailed[] __asm__("s_082a2bc8");
extern const char msg_catFailed[] __asm__("s_082a2c20");
extern const char msg_callocFailed[] __asm__("s_082a2c74");
extern const char msg_normalizeFailed[] __asm__("s_082a2cbc");
extern const char msg_addNormFailed[] __asm__("s_082a2d18");
extern const char msg_cmplxAdd2Failed[] __asm__("s_082a2d70");
extern const char msg_hashcodeFailed[] __asm__("s_082a2dc8");

int sDeviceData_InsertBasicData(struct DD *m, unsigned int pbType, struct DdPbEntry *pbEntry, int deviceId)
    __asm__("FUN_0808dfb8");

int sDeviceData_InsertBasicData(struct DD *m, unsigned int pbType, struct DdPbEntry *pbEntry, int deviceId)
{
    struct OA_object obj;
    char filter[32];
    void *values = 0;
    int callType = 0;
    int *objs;
    int *items;
    int count;
    int ret = 1;
    int cmplxId = 0;
    int telType = 0;
    char *normNumber = 0;

    if (m == 0)
        ret = 5;
    else if (pbEntry == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_badEntry);
    } else if (m->numEntries >= m->maxEntries) {
        ret = 7;
        CDispatcher_SendInfo2Router(m->owner, msg_maxEntries);
    } else if (GCFStrArray_Init(&values) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_initFailed);
    } else if (m->summation == 1 && m->numEntries >= m->summationMax) {
        ret = 10;
        CDispatcher_SendInfo2Router(m->owner, msg_summation);
    } else {
        StarRec_PAL_memset(&obj, 0, sizeof(obj));
        obj.deviceId = deviceId;
        switch (pbType) {
        case 0:
        case 1:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            obj.type = 1;
            break;
        case 2:
        case 3:
            obj.type = 2;
            callType = 1;
            StarRec_PAL_strncpy(obj.timestamp, str_noTimestamp, 19);
            break;
        case 4:
            obj.type = 2;
            callType = 2;
            StarRec_PAL_strncpy(obj.timestamp, str_noTimestamp, 19);
            break;
        case 5:
            obj.type = 2;
            callType = 3;
            StarRec_PAL_strncpy(obj.timestamp, str_noTimestamp, 19);
            break;
        default:
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_badType);
            break;
        }
        if (ret == 1 && (pbType == 1 || pbType == 6) && pbEntry->index != 0) {
            objs = 0;
            items = 0;
            count = 0;
            StarRec_PAL_sprintf(filter, fmt_idx, pbEntry->index);
            if (ObjectAccessCore_OICmplx_GetObjects(m->db, deviceId, 2, filter, &objs, &items, &count) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_getIdsFailed);
            } else {
                if (count > 0)
                    obj.id = *objs;
                if (objs != 0)
                    internStarRec_PAL_free(objs);
                if (items != 0)
                    internStarRec_PAL_free(items);
            }
        }
        if (ret == 1 && obj.id == 0) {
            if (ObjectAccessCore_Object_AddV2(m->db, &obj) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_objectAddFailed);
            } else if (GCFStrArray_Add(values, str_empty) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addFailed);
            } else if (GCFStrArray_Add(values, pbEntry->name) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addFailed);
            } else if (GCFStrArray_Add(values, str_empty) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addFailed);
            } else if (GCFStrArray_Add(values, str_empty) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addFailed);
            } else if (GCFStrArray_AddByInteger(values, pbEntry->category) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addIntFailed);
            } else if (ObjectAccessCore_OICmplx_Add(m->db, obj.id, 1, values, &cmplxId) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_cmplxAdd1Failed);
            }
        }
        if (ret == 1 && pbEntry->number[0] != 0) {
            if (GCFStrArray_RemoveAll(values) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_removeAllFailed);
            } else if (GCFStrArray_Add(values, pbEntry->number) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addFailed);
            } else if (GCFStrArray_AddByInteger(values, callType) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addIntFailed);
            } else if (DeviceData_TelType_fromIndex(pbEntry->telType, &telType) == 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_catFailed);
            } else if (GCFStrArray_AddByInteger(values, telType) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addFailed);
            } else if (GCFStrArray_AddByInteger(values, pbEntry->numberType) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addIntFailed);
            } else if (GCFStrArray_AddByInteger(values, pbEntry->index) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addIntFailed);
            } else if ((normNumber = internStarRec_PAL_calloc(1, 64)) == 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_callocFailed);
            } else if (ObjectAccessCore_OICmplx_NormalizeNumber(pbEntry->number, normNumber, 64) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_normalizeFailed);
            } else if (GCFStrArray_Add(values, normNumber) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addNormFailed);
            } else if (ObjectAccessCore_OICmplx_Add(m->db, obj.id, 2, values, &cmplxId) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_cmplxAdd2Failed);
            }
        }
        if (ret == 1) {
            if (ObjectAccessCore_Object_CalculateHashcode(m->db, obj.id, 0) != 1)
                CDispatcher_SendError2Router(m->owner, msg_hashcodeFailed);
            m->numEntries++;
            if (m->eventInterval != 0) {
                m->downloaded++;
                if (m->downloaded % m->eventInterval == 0)
                    DD_DownloadedEntries_Event(m);
            }
        }
        if (values != 0)
            GCFStrArray_DeInit(&values);
        if (normNumber != 0)
            internStarRec_PAL_free(normNumber);
    }
    return ret;
}
