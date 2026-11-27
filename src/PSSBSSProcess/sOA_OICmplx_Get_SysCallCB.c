/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
    char pad4[4];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct OA_sysCall {
    struct OA *m;
    void *resp;
    int objectItemId;
    int cmplxTypeId;
    void *fields;
    int f20;
};

struct OA_call {
    int type;
    int f4;
    int id;
    char pad12[12];
    void *fields;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int ObjectAccess_Common_SysCallResp(struct OA *m, void *resp, const char *name, const char *value) __asm__("FUN_0806b18c");
void sOA_OICmplx_Get_GcfMsgMgrCB(void) __asm__("FUN_08072008");

extern const char str_systemError[] __asm__("s_0827d498");
extern const char msg_noCall[] __asm__("s_0827dff8");
extern const char msg_badType[] __asm__("s_0827e03c");
extern const char msg_respFailed[] __asm__("s_0827e070");
extern const char key_objectItemId[] __asm__("s_0827d8c0");
extern const char msg_objectItemIdFailed[] __asm__("s_0827e0c0");
extern const char key_cmplxTypeId[] __asm__("s_0827d5d8");
extern const char msg_cmplxTypeIdFailed[] __asm__("s_0827e118");
extern const char msg_mallocFailed[] __asm__("s_0827e170");
extern const char msg_strArrayFailed[] __asm__("s_0827e1b8");
extern const char msg_insertFailed[] __asm__("s_0827e200");
extern const char str_result[] __asm__("s_0827d784");
extern const char msg_sendFailed[] __asm__("s_0827e250");

int sOA_OICmplx_Get_SysCallCB(struct OA *m, struct OA_call *call) __asm__("FUN_08071cb8");

int sOA_OICmplx_Get_SysCallCB(struct OA *m, struct OA_call *call)
{
    int ret = 0;
    void *resp = 0;
    int *objectItemId = 0;
    int *cmplxTypeId = 0;
    struct OA_sysCall *sc;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (call->type != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        if (GCFStruct_GetInteger(call, key_objectItemId, &objectItemId) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_objectItemIdFailed);
        } else if (GCFStruct_GetInteger(call, key_cmplxTypeId, &cmplxTypeId) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_cmplxTypeIdFailed);
        } else {
            sc = internStarRec_PAL_malloc(sizeof(*sc));
            if (sc == 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
            } else {
                StarRec_PAL_memset(sc, 0, sizeof(*sc));
                sc->resp = resp;
                sc->m = m;
                sc->objectItemId = *objectItemId;
                sc->cmplxTypeId = *cmplxTypeId;
                if (GCFStrArray_Init(&sc->fields) != 0) {
                    StarRec_PAL_MemFree(sc);
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_strArrayFailed);
                } else if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call->id, sc, sOA_OICmplx_Get_GcfMsgMgrCB) != 0) {
                    GCFStrArray_DeInit(&sc->fields);
                    ret = 1;
                    StarRec_PAL_MemFree(sc);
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
