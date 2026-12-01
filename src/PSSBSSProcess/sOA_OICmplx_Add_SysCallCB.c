/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
    char pad4[4];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct OA_sysCall {
    struct OA *m;
    void *resp;
    int objectId;
    int cmplxTypeId;
    void *fields;
    int f20;
    int f24;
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
int GCFStruct_GetNextFV4Name(void *fields, const char *name, void **node) __asm__("FUN_08047660");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_AddGcfFvStringList(void *a, void *list) __asm__("FUN_08048a80");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int ObjectAccess_Common_SysCallResp(struct OA *m, void *resp, const char *name, const char *value) __asm__("FUN_0806b18c");
void sOA_OICmplx_Add_GcfMsgMgrCB(void) __asm__("FUN_08071900");

extern const char str_systemError[] __asm__("s_0827d498");
extern const char msg_noCall[] __asm__("s_0827d4b0");
extern const char msg_badType[] __asm__("s_0827d4f4");
extern const char msg_respFailed[] __asm__("s_0827d528");
extern const char key_objectId[] __asm__("s_0827d578");
extern const char msg_objectIdFailed[] __asm__("s_0827d584");
extern const char key_cmplxTypeId[] __asm__("s_0827d5d8");
extern const char msg_cmplxTypeIdFailed[] __asm__("s_0827d5e8");
extern const char key_fieldList[] __asm__("s_0827d640");
extern const char msg_fieldListFailed[] __asm__("s_0827d64c");
extern const char msg_mallocFailed[] __asm__("s_0827d6a4");
extern const char msg_strArrayFailed[] __asm__("s_0827d6ec");
extern const char msg_insertFailed[] __asm__("s_0827d734");
extern const char str_result[] __asm__("s_0827d784");
extern const char msg_sendFailed[] __asm__("s_0827d78c");

int sOA_OICmplx_Add_SysCallCB(struct OA *m, struct OA_call *call) __asm__("FUN_0807162c");

int sOA_OICmplx_Add_SysCallCB(struct OA *m, struct OA_call *call0)
{
    register struct OA_call *call __asm__("r11") = call0;
    int ret = 0;
    const char *resultStr = str_systemError;
    void *resp = 0;
    int *objectId = 0;
    int *cmplxTypeId = 0;
    void *fieldList = 0;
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
        if (GCFStruct_GetInteger(call, key_objectId, &objectId) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_objectIdFailed);
        } else if (GCFStruct_GetInteger(call, key_cmplxTypeId, &cmplxTypeId) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_cmplxTypeIdFailed);
        } else if (GCFStruct_GetNextFV4Name(call->fields, key_fieldList, &fieldList) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_fieldListFailed);
        } else {
            sc = internStarRec_PAL_malloc(sizeof(*sc));
            if (sc == 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
            } else {
                StarRec_PAL_memset(sc, 0, sizeof(*sc));
                sc->resp = resp;
                sc->m = m;
                sc->objectId = *objectId;
                sc->cmplxTypeId = *cmplxTypeId;
                if (GCFStrArray_Init(&sc->fields) != 0) {
                    StarRec_PAL_MemFree(sc);
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_strArrayFailed);
                } else if (GCFStrArray_AddGcfFvStringList(sc->fields, fieldList) != 0) {
                    GCFStrArray_DeInit(&sc->fields);
                    StarRec_PAL_MemFree(sc);
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_strArrayFailed);
                } else if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call->id, sc, sOA_OICmplx_Add_GcfMsgMgrCB) != 0) {
                    GCFStrArray_DeInit(&sc->fields);
                    resultStr = str_systemError;
                    ret = 1;
                    StarRec_PAL_MemFree(sc);
                    CDispatcher_SendError2Router(m->owner, msg_insertFailed);
                }
            }
        }
        if (ret == 1) {
            if (ObjectAccess_Common_SysCallResp(m, resp, str_result, resultStr) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
