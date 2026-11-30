/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad004[0x9c - 0x004];
    void *gcfMsgMgr;
    char pada0[0xdc - 0xa0];
    int type;
};

struct DataAccess_sysCall {
    struct DataAccess *m;
    void *resp;
    int type;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, int n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int DataAccess_SendGCFResp(struct DataAccess *c, void *gcf, const char *ident, const char *value) __asm__("FUN_08065c18");
int sDataAccess_GetBtService(unsigned int type, int *service) __asm__("FUN_080646e4");
void DataAccess_Call_GetSystemStatusCB(void) __asm__("FUN_080b84cc");

extern const char s_PARAMETER_ERROR[] __asm__("s_08269710");
extern const char s_SYSTEM_ERROR[] __asm__("s_08269890");
extern const char msg_badHandle[] __asm__("s_0826a568");
extern const char msg_badType[] __asm__("s_0826a5a0");
extern const char msg_respFailed[] __asm__("s_0826a5e0");
extern const char msg_mallocFailed[] __asm__("s_0826a62c");
extern const char msg_btServiceFailed[] __asm__("s_0826a670");
extern const char msg_insertFailed[] __asm__("s_0826a6b0");
extern const char str_result[] __asm__("s_0826a6fc");
extern const char msg_sendFailed[] __asm__("s_0826a704");

int sDataAccess_GetSystemStatusCallback(struct DataAccess *m, int *call) __asm__("FUN_080664d0");

int sDataAccess_GetSystemStatusCallback(struct DataAccess *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *result = s_PARAMETER_ERROR;
    struct DataAccess_sysCall *sc;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badHandle);
    } else if (call[0] != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        sc = internStarRec_PAL_malloc(sizeof(*sc));
        if (sc == 0) {
            result = s_SYSTEM_ERROR;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            StarRec_PAL_memset(sc, 0, sizeof(*sc));
            if (sDataAccess_GetBtService(m->type, &sc->type) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_btServiceFailed);
            }
            sc->resp = resp;
            sc->m = m;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, DataAccess_Call_GetSystemStatusCB) != 0) {
                internStarRec_PAL_free(sc);
                result = s_SYSTEM_ERROR;
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1) {
            if (DataAccess_SendGCFResp(m, resp, str_result, result) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
