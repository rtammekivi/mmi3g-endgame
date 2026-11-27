/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
    char pad4[4];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct OA_sysCall {
    struct OA *m;
    void *resp;
    int value;
    int f12;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int ObjectAccess_Common_SysCallResp(struct OA *m, void *resp, const char *name, const char *value) __asm__("FUN_0806b18c");
void sOA_Device_DeleteAll_GcfMsgMgrCB(void) __asm__("FUN_0806f870");

extern const char msg_noCall[] __asm__("s_0827875c");
extern const char msg_badType[] __asm__("s_082787a4");
extern const char msg_respFailed[] __asm__("s_082787dc");
extern const char key_devGroupId[] __asm__("s_08276ff0");
extern const char msg_getFailed[] __asm__("s_08278834");
extern const char msg_callocFailed[] __asm__("s_08278890");
extern const char msg_insertFailed[] __asm__("s_082788e0");
extern const char str_result[] __asm__("s_082770fc");
extern const char str_systemError[] __asm__("s_08277104");
extern const char msg_sendFailed[] __asm__("s_08278934");

int sOA_Device_DeleteAll_SysCallCB(struct OA *m, void *call) __asm__("FUN_0806f66c");

int sOA_Device_DeleteAll_SysCallCB(struct OA *m, void *call)
{
    int ret = 0;
    void *resp = 0;
    int *value = 0;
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
        if (GCFStruct_GetInteger(call, key_devGroupId, &value) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getFailed);
        } else {
            sc = internStarRec_PAL_calloc(1, sizeof(*sc));
            if (sc == 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_callocFailed);
            } else {
                sc->resp = resp;
                sc->m = m;
                sc->value = *value;
                if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, ((int *)call)[2], sc, sOA_Device_DeleteAll_GcfMsgMgrCB) != 0) {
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
