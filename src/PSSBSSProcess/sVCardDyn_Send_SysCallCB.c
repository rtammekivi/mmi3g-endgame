/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDyn {
    void *owner;
    char pad4[8];
    void *gcfMsgMgr;
};

struct VCardDyn_sendCall {
    struct VCardDyn *m;
    int *resp;
    void *objectIds;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, void **fv) __asm__("FUN_08047660");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_AddGcfFvStringListAsInteger(void *a, void *fv) __asm__("FUN_08048cb0");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int VCardDyn_Common_SysCallResp(struct VCardDyn *m, void *resp, const char *name, const char *value)
    __asm__("FUN_080a0cc8");
void VCardDyn_GcfMsgMgr_Call_SendCB(void) __asm__("FUN_0809d1e4");

extern const char str_parameterError[] __asm__("s_082bd19c");
extern const char msg_noCall[] __asm__("s_082bf598");
extern const char msg_badType[] __asm__("s_082bf5d8");
extern const char msg_respFailed[] __asm__("s_082bf60c");
extern const char key_objectId[] __asm__("s_082bf65c");
extern const char msg_objectId[] __asm__("s_082bf668");
extern const char str_systemError[] __asm__("s_082bd324");
extern const char msg_mallocFailed[] __asm__("s_082bf6d0");
extern const char msg_initFailed[] __asm__("s_082bf718");
extern const char msg_addFailed[] __asm__("s_082bf760");
extern const char msg_insertFailed[] __asm__("s_082bf7bc");
extern const char key_result[] __asm__("s_082bd3d4");
extern const char msg_sendFailed[] __asm__("s_082bf7fc");

int sVCardDyn_Send_SysCallCB(struct VCardDyn *m, int *call) __asm__("FUN_080a1fa0");

int sVCardDyn_Send_SysCallCB(struct VCardDyn *m, int *call)
{
    int ret = 0;
    const char *result = str_parameterError;
    void *resp = 0;
    void *fv = 0;
    struct VCardDyn_sendCall *sc;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (*call != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        if (GCFStruct_GetNextFV4Name((void *)call[6], key_objectId, &fv) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_objectId);
        } else if ((sc = internStarRec_PAL_malloc(sizeof(*sc))) == 0) {
            result = str_systemError;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            StarRec_PAL_memset(sc, 0, sizeof(*sc));
            if (GCFStrArray_Init(&sc->objectIds) != 0) {
                ret = 1;
                result = str_systemError;
                CDispatcher_SendError2Router(m->owner, msg_initFailed);
            } else if (GCFStrArray_AddGcfFvStringListAsInteger(sc->objectIds, fv) != 0) {
                result = str_systemError;
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_addFailed);
            } else {
                sc->m = m;
                sc->resp = (int *)resp;
                if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, VCardDyn_GcfMsgMgr_Call_SendCB) != 0) {
                    ret = 1;
                    result = str_systemError;
                    CDispatcher_SendError2Router(m->owner, msg_insertFailed);
                } else
                    sc = 0;
            }
            if (sc != 0) {
                if (sc->objectIds != 0)
                    GCFStrArray_DeInit(&sc->objectIds);
                internStarRec_PAL_free(sc);
            }
        }
        if (ret == 1) {
            if (VCardDyn_Common_SysCallResp(m, resp, key_result, result) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
        ret = 0;
    }
    return ret;
}
