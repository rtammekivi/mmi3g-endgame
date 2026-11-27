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
    char *fieldName;
    char *fieldValue;
    int f24;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetString(void *gcf, const char *key, char **value) __asm__("FUN_08048268");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int ObjectAccess_Common_SysCallResp(struct OA *m, void *resp, const char *name, const char *value) __asm__("FUN_0806b18c");
void sOA_OICmplx_SetField_GcfMsgMgrCB(void) __asm__("FUN_08072fb0");

extern const char str_systemError[] __asm__("s_0827d498");
extern const char msg_noCall[] __asm__("s_0827f994");
extern const char msg_badType[] __asm__("s_0827f9dc");
extern const char msg_respFailed[] __asm__("s_0827fa14");
extern const char key_objectItemId[] __asm__("s_0827d8c0");
extern const char msg_objectItemIdFailed[] __asm__("s_0827fa6c");
extern const char key_cmplxTypeId[] __asm__("s_0827d5d8");
extern const char msg_cmplxTypeIdFailed[] __asm__("s_0827facc");
extern const char key_fieldName[] __asm__("s_0827fb2c");
extern const char msg_fieldNameFailed[] __asm__("s_0827fb38");
extern const char key_fieldValue[] __asm__("s_0827fb94");
extern const char msg_fieldValueFailed[] __asm__("s_0827fba0");
extern const char msg_mallocFailed[] __asm__("s_0827fbfc");
extern const char msg_callocFailed[] __asm__("s_0827fc4c");
extern const char msg_insertFailed[] __asm__("s_0827fc9c");
extern const char str_result[] __asm__("s_0827d784");
extern const char msg_sendFailed[] __asm__("s_0827fcf0");

int sOA_OICmplx_SetField_SysCallCB(struct OA *m, void *call) __asm__("FUN_08072ca4");

int sOA_OICmplx_SetField_SysCallCB(struct OA *m, void *call)
{
    int ret = 0;
    const char *resultStr = str_systemError;
    void *resp = 0;
    int *objectItemId = 0;
    int *cmplxTypeId = 0;
    char *fieldName = 0;
    char *fieldValue = 0;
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
        if (GCFStruct_GetInteger(call, key_objectItemId, &objectItemId) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_objectItemIdFailed);
        } else if (GCFStruct_GetInteger(call, key_cmplxTypeId, &cmplxTypeId) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_cmplxTypeIdFailed);
        } else if (GCFStruct_GetString(call, key_fieldName, &fieldName) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_fieldNameFailed);
        } else if (GCFStruct_GetString(call, key_fieldValue, &fieldValue) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_fieldValueFailed);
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
                sc->fieldName = internStarRec_PAL_calloc(StarRec_PAL_strlen(fieldName) + 1, 1);
                if (sc->fieldName == 0) {
                    StarRec_PAL_MemFree(sc);
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_callocFailed);
                } else
                    StarRec_PAL_strcpy(sc->fieldName, fieldName);
                if (ret == 0) {
                    sc->fieldValue = internStarRec_PAL_calloc(StarRec_PAL_strlen(fieldValue) + 1, 1);
                    if (sc->fieldValue == 0) {
                        resultStr = str_systemError;
                        StarRec_PAL_MemFree(sc->fieldName);
                        StarRec_PAL_MemFree(sc);
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_callocFailed);
                    } else
                        StarRec_PAL_strcpy(sc->fieldValue, fieldValue);
                    if (ret == 0) {
                        if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, ((int *)call)[2], sc, sOA_OICmplx_SetField_GcfMsgMgrCB) != 0) {
                            resultStr = str_systemError;
                            StarRec_PAL_MemFree(sc->fieldName);
                            StarRec_PAL_MemFree(sc->fieldValue);
                            StarRec_PAL_MemFree(sc);
                            ret = 1;
                            CDispatcher_SendError2Router(m->owner, msg_insertFailed);
                        }
                    }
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
