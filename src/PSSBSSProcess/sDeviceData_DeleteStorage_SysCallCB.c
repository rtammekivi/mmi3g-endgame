/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
    char pad4[8];
    void *gcfMsgMgr;
};

struct DD_deleteStorageCall {
    struct DeviceData *m;
    void *resp;
    long storage;
    long location;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int DdDelete_fromStr(const char *s, int *out) __asm__("FUN_0808a140");
int DdStorage_fromStr(const char *s, int *out) __asm__("FUN_08089b54");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int DeviceData_Common_SysCallResp(struct DeviceData *m, void *resp, const char *name, const char *value)
    __asm__("FUN_0808a3b8");
void DD_GcfMsgMgr_Call_DeleteStorageCB(void) __asm__("FUN_0807d0ac");

extern const char str_paramError[] __asm__("s_0829ba40");
extern const char msg_noCall[] __asm__("s_0829f6fc");
extern const char msg_badType[] __asm__("s_0829f748");
extern const char msg_respFailed[] __asm__("s_0829f788");
extern const char key_storageType[] __asm__("s_0829c648");
extern const char msg_storageType[] __asm__("s_0829f7e4");
extern const char key_location[] __asm__("s_0829f47c");
extern const char msg_location[] __asm__("s_0829f488");
extern const char msg_locationId[] __asm__("s_0829f4e8");
extern const char str_systemError[] __asm__("s_0829bce8");
extern const char msg_mallocFailed[] __asm__("s_0829f844");
extern const char msg_insertFailed[] __asm__("s_0829f898");
extern const char str_result[] __asm__("s_0829bd9c");
extern const char msg_sendFailed[] __asm__("s_0829f8f0");

int sDeviceData_DeleteStorage_SysCallCB(struct DeviceData *m, int *call) __asm__("FUN_0808c414");

int sDeviceData_DeleteStorage_SysCallCB(struct DeviceData *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *storage = 0;
    const char *location = 0;
    int storageId = 0;
    int locationId = 0;
    const char *result = str_paramError;
    struct DD_deleteStorageCall *sc;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (call[0] != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        if (GCFStruct_GetIdentifier(call, key_storageType, &storage) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_storageType);
        } else if (DdStorage_fromStr(storage, &storageId) == 1) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_locationId);
        } else if (GCFStruct_GetIdentifier(call, key_location, &location) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_location);
        } else if (DdDelete_fromStr(location, &locationId) == 1) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_locationId);
        } else if ((sc = internStarRec_PAL_malloc(sizeof(*sc))) == 0) {
            result = str_systemError;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            StarRec_PAL_memset(sc, 0, sizeof(*sc));
            sc->resp = resp;
            sc->m = m;
            sc->location = locationId;
            sc->storage = storageId;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, DD_GcfMsgMgr_Call_DeleteStorageCB) != 0) {
                internStarRec_PAL_free(sc);
                result = str_systemError;
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1) {
            if (DeviceData_Common_SysCallResp(m, resp, str_result, result) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
