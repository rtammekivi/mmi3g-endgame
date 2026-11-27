/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[8];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct SMS_sysCall {
    struct SMS *m;
    void *resp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int SMS_Common_SysCallResp(struct SMS *m, void *resp, const char *name, const char *value) __asm__("FUN_08097df0");
void SMS_GcfMsgMgr_Call_GetSupportedStoragesCB(void) __asm__("FUN_080919cc");

extern const char str_paramError[] __asm__("s_082aea54");
extern const char msg_noCall[] __asm__("s_082af500");
extern const char msg_badType[] __asm__("s_082af54c");
extern const char msg_respFailed[] __asm__("s_082af58c");
extern const char str_systemError[] __asm__("s_082aec5c");
extern const char msg_mallocFailed[] __asm__("s_082af5e8");
extern const char msg_insertFailed[] __asm__("s_082af63c");
extern const char str_result[] __asm__("s_082aed98");
extern const char msg_sendFailed[] __asm__("s_082af688");

int sSMS_GetSupportedStorages_SysCallCB(struct SMS *m, int *call) __asm__("FUN_080984fc");

int sSMS_GetSupportedStorages_SysCallCB(struct SMS *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *result = str_paramError;
    struct SMS_sysCall *sc;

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
        sc = internStarRec_PAL_malloc(sizeof(*sc));
        if (sc == 0) {
            result = str_systemError;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            StarRec_PAL_memset(sc, 0, sizeof(*sc));
            sc->m = m;
            sc->resp = resp;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, SMS_GcfMsgMgr_Call_GetSupportedStoragesCB) != 0) {
                internStarRec_PAL_free(sc);
                result = str_systemError;
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1) {
            if (SMS_Common_SysCallResp(m, resp, str_result, result) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
