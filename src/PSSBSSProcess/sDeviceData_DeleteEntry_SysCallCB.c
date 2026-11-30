/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
    char pad4[8];
    void *gcfMsgMgr;
};

struct DD_deleteCall {
    struct DeviceData *m;
    void *resp;
    int objectId;
    long location;
    long objectType;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int DdDelete_fromStr(const char *s, int *out) __asm__("FUN_0808a140");
int DdOt_fromStr(const char *s, int *out) __asm__("FUN_0808a15c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int DeviceData_Common_SysCallResp(struct DeviceData *m, void *resp, const char *name, const char *value)
    __asm__("FUN_0808a3b8");
void DD_GcfMsgMgr_Call_DeleteEntryCB(void) __asm__("FUN_0807db80");

extern const char str_paramError[] __asm__("s_0829ba40");
extern const char msg_noCall[] __asm__("s_0829f334");
extern const char msg_badType[] __asm__("s_0829f380");
extern const char msg_respFailed[] __asm__("s_0829f3bc");
extern const char key_objectId[] __asm__("s_0829f414");
extern const char msg_objectId[] __asm__("s_0829f420");
extern const char key_location[] __asm__("s_0829f47c");
extern const char msg_location[] __asm__("s_0829f488");
extern const char msg_locationId[] __asm__("s_0829f4e8");
extern const char key_objectType[] __asm__("s_0829f53c");
extern const char msg_objectType[] __asm__("s_0829f548");
extern const char msg_objectTypeId[] __asm__("s_0829f5a8");
extern const char str_systemError[] __asm__("s_0829bce8");
extern const char msg_mallocFailed[] __asm__("s_0829f5f8");
extern const char msg_insertFailed[] __asm__("s_0829f648");
extern const char str_result[] __asm__("s_0829bd9c");
extern const char msg_sendFailed[] __asm__("s_0829f6a0");

int sDeviceData_DeleteEntry_SysCallCB(struct DeviceData *m, int *call) __asm__("FUN_0808c230");

int sDeviceData_DeleteEntry_SysCallCB(struct DeviceData *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *location = 0;
    const char *objectType = 0;
    int *objectId = 0;
    int locationId = 0;
    int objectTypeId = 0;
    const char *result = str_paramError;
    struct DD_deleteCall *sc;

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
        if (GCFStruct_GetInteger(call, key_objectId, &objectId) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_objectId);
        } else if (GCFStruct_GetIdentifier(call, key_location, &location) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_location);
        } else if (DdDelete_fromStr(location, &locationId) == 1) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_locationId);
        } else if (GCFStruct_GetIdentifier(call, key_objectType, &objectType) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_objectType);
        } else if (DdOt_fromStr(objectType, &objectTypeId) == 1) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_objectTypeId);
        } else if ((sc = internStarRec_PAL_malloc(sizeof(*sc))) == 0) {
            result = str_systemError;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            StarRec_PAL_memset(sc, 0, sizeof(*sc));
            sc->resp = resp;
            sc->m = m;
            sc->objectId = *objectId;
            sc->location = locationId;
            sc->objectType = objectTypeId;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, DD_GcfMsgMgr_Call_DeleteEntryCB) != 0) {
                internStarRec_PAL_free(sc);
                result = str_systemError;
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1) {
            if (DeviceData_Common_SysCallResp(m, resp, str_result, result) == 1) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
