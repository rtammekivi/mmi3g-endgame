/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad004[0x16c - 0x004];
    void *db;
};

struct SMS_entry {
    char pad00[0x40];
    int index;
    char text[1];
};

struct OA_object {
    int id;
    int deviceId;
    int type;
    int parent;
    char pad10[0x24 - 0x10];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_AddByInteger(void *a, int v) __asm__("FUN_08048a48");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int ObjectAccessCore_Object_AddV2(void *db, struct OA_object *obj) __asm__("FUN_08075924");
int ObjectAccessCore_OICmplx_Add(void *db, int id, int type, void *values, int *objectId) __asm__("FUN_08077254");

extern const char msg_badEntry[] __asm__("s_082a8754");
extern const char msg_badObjectId[] __asm__("s_082a8784");
extern const char msg_addObjectFailed[] __asm__("s_082a87b4");
extern const char msg_initFailed[] __asm__("s_082a87fc");
extern const char msg_addFailed[] __asm__("s_082a8840");
extern const char msg_addCmplxFailed[] __asm__("s_082a8884");

int sSMS_Insert(struct SMS *m, struct SMS_entry *smsEntry, int tag, int deviceId, int *pObjectID, int *objectId)
    __asm__("FUN_08092f2c");

int sSMS_Insert(struct SMS *m, struct SMS_entry *smsEntry, int tag, int deviceId, int *pObjectID, int *objectId)
{
    int ret = 1;
    struct OA_object obj;
    void *values = 0;

    if (m == 0)
        ret = 5;
    else if (smsEntry == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_badEntry);
    } else if (pObjectID == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_badObjectId);
    } else {
        StarRec_PAL_memset(&obj, 0, sizeof(obj));
        obj.deviceId = deviceId;
        obj.type = 3;
        obj.parent = 0;
        if (ObjectAccessCore_Object_AddV2(m->db, &obj) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_addObjectFailed);
        }
        if (ret == 1) {
            if (GCFStrArray_Init(&values) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            } else if (GCFStrArray_AddByInteger(values, tag) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addFailed);
            } else if (GCFStrArray_AddByInteger(values, smsEntry->index) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addFailed);
            } else if (GCFStrArray_Add(values, smsEntry->text) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addFailed);
            } else if (ObjectAccessCore_OICmplx_Add(m->db, obj.id, 6, values, objectId) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_addCmplxFailed);
            } else
                *pObjectID = obj.id;
        }
        if (values != 0)
            GCFStrArray_DeInit(&values);
    }
    return ret;
}
