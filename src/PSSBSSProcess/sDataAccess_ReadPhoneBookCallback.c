/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad004[0x9c - 0x004];
    void *gcfMsgMgr;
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
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **value) __asm__("FUN_08048620");
int PbType_fromStr(const char *s, int *out) __asm__("FUN_08062938");
void DataAccess_Call_ReadPhoneBookCB(void) __asm__("FUN_080b7d54");

extern const char s_PARAMETER_ERROR[] __asm__("s_08269710");
extern const char s_SYSTEM_ERROR[] __asm__("s_08269890");
extern const char msg_badHandle[] __asm__("s_0826adac");
extern const char msg_badType[] __asm__("s_0826ade4");
extern const char msg_respFailed[] __asm__("s_0826ae20");
extern const char id_key[] __asm__("s_0826a338");
extern const char msg_getFailed[] __asm__("s_0826ae6c");
extern const char msg_fromStrFailed[] __asm__("s_0826aebc");
extern const char msg_mallocFailed[] __asm__("s_0826acc4");
extern const char msg_insertFailed[] __asm__("s_0826af0c");
extern const char str_result[] __asm__("s_082683e4");
extern const char msg_sendFailed[] __asm__("s_0826af54");

int sDataAccess_ReadPhoneBookCallback(struct DataAccess *m, int *call) __asm__("FUN_08066998");

int sDataAccess_ReadPhoneBookCallback(struct DataAccess *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *result = s_PARAMETER_ERROR;
    const char *str = 0;
    int value = 11;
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
        if (GCFStruct_GetIdentifier(call, id_key, &str) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getFailed);
        } else if (PbType_fromStr(str, &value) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_fromStrFailed);
        }
        sc = internStarRec_PAL_malloc(sizeof(*sc));
        if (sc == 0) {
            result = s_SYSTEM_ERROR;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            StarRec_PAL_memset(sc, 0, sizeof(*sc));
            sc->resp = resp;
            sc->m = m;
            sc->type = value;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, DataAccess_Call_ReadPhoneBookCB) != 0) {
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
