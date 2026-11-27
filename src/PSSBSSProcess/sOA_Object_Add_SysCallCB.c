/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
    char pad4[4];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct OA_sysCall {
    struct OA *m;
    void *resp;
    int result;
    int deviceId;
    int objectTypeId;
    int hashcode;
    char timestamp[20];
    int f44;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetString(void *gcf, const char *key, char **value) __asm__("FUN_08048268");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int ObjectAccess_Common_SysCallResp(struct OA *m, void *resp, const char *name, const char *value) __asm__("FUN_0806b18c");
void sOA_Object_Add_GcfMsgMgrCB(void) __asm__("FUN_08070ef8");

extern const char msg_noCall[] __asm__("s_0827b748");
extern const char msg_badType[] __asm__("s_0827b788");
extern const char msg_respFailed[] __asm__("s_0827b7bc");
extern const char key_deviceId[] __asm__("s_0827a740");
extern const char msg_deviceIdFailed[] __asm__("s_0827b80c");
extern const char key_objectTypeId[] __asm__("s_0827a79c");
extern const char msg_objectTypeIdFailed[] __asm__("s_0827b860");
extern const char key_hashcode[] __asm__("s_0827a804");
extern const char msg_hashcodeFailed[] __asm__("s_0827b8b8");
extern const char key_timestamp[] __asm__("s_0827a860");
extern const char msg_timestampFailed[] __asm__("s_0827b90c");
extern const char msg_mallocFailed[] __asm__("s_0827b960");
extern const char msg_insertFailed[] __asm__("s_0827b9a8");
extern const char str_result[] __asm__("s_0827a5f0");
extern const char str_systemError[] __asm__("s_0827a5f8");
extern const char msg_sendFailed[] __asm__("s_0827b9f4");

int sOA_Object_Add_SysCallCB(struct OA *m, void *call) __asm__("FUN_08070c40");

int sOA_Object_Add_SysCallCB(struct OA *m, void *call)
{
    int ret = 0;
    void *resp = 0;
    int *deviceId = 0;
    int *objectTypeId = 0;
    int *hashcode = 0;
    char *timestamp = 0;
    struct OA_sysCall *sc;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (*(int *)call != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        if (GCFStruct_GetInteger(call, key_deviceId, &deviceId) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deviceIdFailed);
        } else if (GCFStruct_GetInteger(call, key_objectTypeId, &objectTypeId) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_objectTypeIdFailed);
        } else if (GCFStruct_GetInteger(call, key_hashcode, &hashcode) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_hashcodeFailed);
        } else if (GCFStruct_GetString(call, key_timestamp, &timestamp) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_timestampFailed);
        } else {
            sc = internStarRec_PAL_malloc(sizeof(*sc));
            if (sc == 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
            } else {
                StarRec_PAL_memset(sc, 0, sizeof(*sc));
                sc->resp = resp;
                sc->m = m;
                sc->deviceId = *deviceId;
                sc->objectTypeId = *objectTypeId;
                sc->hashcode = *hashcode;
                StarRec_PAL_strncpy(sc->timestamp, timestamp, 19);
                if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, ((int *)call)[2], sc, sOA_Object_Add_GcfMsgMgrCB) != 0) {
                    StarRec_PAL_MemFree(sc);
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_insertFailed);
                }
            }
        }
        if (ret == 1) {
            if (ObjectAccess_Common_SysCallResp(m, resp, str_result, str_systemError) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
