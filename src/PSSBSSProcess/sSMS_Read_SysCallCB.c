/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[8];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct SMS_readCall {
    struct SMS *m;
    void *resp;
    int storage;
    int index;
    int statusChange;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetInteger(void *req, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int SmsStorage_fromStr(const char *s, int *out) __asm__("FUN_08097a64");
int SmsBool_fromStr(const char *s, int *out) __asm__("FUN_08097a2c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int SMS_Read_SysCallResp(struct SMS *m, void *resp, int result, int objectId, int statusChange)
    __asm__("FUN_0809a324");
void SMS_GcfMsgMgr_Call_ReadCB(void) __asm__("FUN_08094414");

extern const char msg_noCall[] __asm__("s_082b29a0");
extern const char msg_badType[] __asm__("s_082b29dc");
extern const char msg_respFailed[] __asm__("s_082b2a0c");
extern const char key_index[] __asm__("s_082b1f00");
extern const char msg_index[] __asm__("s_082b2a58");
extern const char key_storageType[] __asm__("s_082aeb40");
extern const char msg_storageType[] __asm__("s_082b2aa4");
extern const char key_statusChange[] __asm__("s_082b2938");
extern const char msg_statusChange[] __asm__("s_082b2af8");
extern const char msg_mallocFailed[] __asm__("s_082b2b50");
extern const char msg_storageFailed[] __asm__("s_082b2b94");
extern const char msg_boolFailed[] __asm__("s_082b2bd4");
extern const char msg_insertFailed[] __asm__("s_082b2c10");
extern const char msg_sendFailed[] __asm__("s_082b2c4c");

int sSMS_Read_SysCallCB(struct SMS *m, int *call) __asm__("FUN_0809a434");

int sSMS_Read_SysCallCB(struct SMS *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    int *index = 0;
    const char *storage = 0;
    const char *statusChange = 0;
    int result = 4;
    struct SMS_readCall *sc;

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
        if (GCFStruct_GetInteger(call, key_index, &index) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_index);
        } else if (GCFStruct_GetIdentifier(call, key_storageType, &storage) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_storageType);
        } else if (GCFStruct_GetIdentifier(call, key_statusChange, &statusChange) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_statusChange);
        } else if ((sc = internStarRec_PAL_malloc(sizeof(*sc))) == 0) {
            ret = 1;
            result = 5;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            sc->m = m;
            sc->resp = resp;
            sc->index = *index;
            if (SmsStorage_fromStr(storage, &sc->storage) != 0) {
                internStarRec_PAL_free(sc);
                result = 5;
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_storageFailed);
            } else if (SmsBool_fromStr(statusChange, &sc->statusChange) != 0) {
                internStarRec_PAL_free(sc);
                result = 5;
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_boolFailed);
            } else if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, SMS_GcfMsgMgr_Call_ReadCB) != 0) {
                internStarRec_PAL_free(sc);
                ret = 1;
                result = 5;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1) {
            if (SMS_Read_SysCallResp(m, resp, result, 0, 0) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
