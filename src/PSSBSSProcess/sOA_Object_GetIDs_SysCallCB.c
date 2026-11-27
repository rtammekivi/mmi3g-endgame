/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
    char pad4[4];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct OA_sysCall {
    struct OA *m;
    void *resp;
    int deviceId;
    int objectTypeId;
    int maxCount;
    int tag;
    int f20;
    int f24;
    int f28;
    int f32;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int ObjectAccess_Common_SysCallResp(struct OA *m, void *resp, const char *name, const char *value) __asm__("FUN_0806b18c");
void sOA_Object_GetIDs_GcfMsgMgrCB(void) __asm__("FUN_080707a0");

extern const char msg_noCall[] __asm__("s_0827aa60");
extern const char msg_badType[] __asm__("s_0827aaa4");
extern const char msg_respFailed[] __asm__("s_0827aadc");
extern const char key_deviceId[] __asm__("s_0827a740");
extern const char msg_deviceIdFailed[] __asm__("s_0827ab30");
extern const char key_objectTypeId[] __asm__("s_0827a79c");
extern const char msg_objectTypeIdFailed[] __asm__("s_0827ab88");
extern const char key_maxCount[] __asm__("s_0827abe4");
extern const char msg_maxCountFailed[] __asm__("s_0827abf0");
extern const char key_tag[] __asm__("s_0827ac48");
extern const char msg_tagFailed[] __asm__("s_0827ac4c");
extern const char msg_mallocFailed[] __asm__("s_0827ac9c");
extern const char msg_insertFailed[] __asm__("s_0827ace8");
extern const char str_result[] __asm__("s_0827a5f0");
extern const char str_systemError[] __asm__("s_0827a5f8");
extern const char msg_sendFailed[] __asm__("s_0827ad38");

int sOA_Object_GetIDs_SysCallCB(struct OA *m, void *call) __asm__("FUN_08070444");

int sOA_Object_GetIDs_SysCallCB(struct OA *m, void *call)
{
    int ret = 0;
    void *resp = 0;
    int *tag = 0;
    int *maxCount = 0;
    int *deviceId = 0;
    int *objectTypeId = 0;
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
        } else if (GCFStruct_GetInteger(call, key_maxCount, &maxCount) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_maxCountFailed);
        } else if (GCFStruct_GetInteger(call, key_tag, &tag) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_tagFailed);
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
                sc->tag = *tag;
                sc->maxCount = *maxCount;
                if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, ((int *)call)[2], sc, sOA_Object_GetIDs_GcfMsgMgrCB) != 0) {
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
