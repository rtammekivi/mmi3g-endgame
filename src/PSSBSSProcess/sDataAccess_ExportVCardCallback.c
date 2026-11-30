/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad004[0x9c - 0x004];
    void *gcfMsgMgr;
};

struct GcfCall {
    int type;
    int f4;
    int id;
    int fc;
    int f10;
    int f14;
    void *fields;
};

struct DataAccess_sysCall {
    struct DataAccess *m;
    void *resp;
    int token;
    int property;
    int complete;
    void *paramList;
    void *valueList;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, void **node) __asm__("FUN_08047660");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_AddGcfFvStringList(void *a, void *list) __asm__("FUN_08048a80");
int VCardToken_fromStr(const char *s, int *out) __asm__("FUN_08062804");
int VCardProperty_fromStr(const char *s, int *out) __asm__("FUN_080627e8");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, int n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int DataAccess_SendGCFResp(struct DataAccess *c, void *gcf, const char *ident, const char *value) __asm__("FUN_08065c18");
void DataAccess_Call_ExportVCardCB(void) __asm__("FUN_080b8900");

extern const char s_OK[] __asm__("s_08269988");
extern const char s_SYSTEM_ERROR[] __asm__("s_08269890");
extern const char msg_badHandle[] __asm__("s_08269998");
extern const char msg_badType[] __asm__("s_082699cc");
extern const char msg_respFailed[] __asm__("s_08269a08");
extern const char id_type[] __asm__("s_08269a50");
extern const char msg_typeFailed[] __asm__("s_08269a58");
extern const char id_complete[] __asm__("s_08269aa0");
extern const char msg_completeFailed[] __asm__("s_08269aac");
extern const char id_key[] __asm__("d_08269af6+2");
extern const char msg_keyFailed[] __asm__("s_08269afc");
extern const char id_param[] __asm__("s_08269b44");
extern const char msg_paramFailed[] __asm__("s_08269b4c");
extern const char id_value[] __asm__("s_08269b98");
extern const char msg_valueFailed[] __asm__("s_08269ba0");
extern const char msg_mallocFailed[] __asm__("s_08269bec");
extern const char msg_tokenFailed[] __asm__("s_08269c38");
extern const char msg_propertyFailed[] __asm__("s_08269c88");
extern const char msg_paramInitFailed[] __asm__("s_08269cd8");
extern const char msg_valueInitFailed[] __asm__("s_08269d20");
extern const char msg_paramAddFailed[] __asm__("s_08269d68");
extern const char msg_valueAddFailed[] __asm__("s_08269dc0");
extern const char msg_insertFailed[] __asm__("s_08269e18");
extern const char str_result[] __asm__("s_082683e4");
extern const char msg_sendFailed[] __asm__("s_08269e58");

int sDataAccess_ExportVCardCallback(struct DataAccess *m, struct GcfCall *call) __asm__("FUN_08065e10");

int sDataAccess_ExportVCardCallback(struct DataAccess *m, struct GcfCall *call)
{
    int ret = 0;
    void *resp = 0;
    const char *result = s_OK;
    const char *type = 0;
    const char *key = 0;
    int *complete = 0;
    void *param = 0;
    void *value = 0;
    struct DataAccess_sysCall *sc;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badHandle);
    } else if (call->type != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        if (GCFStruct_GetString(call, id_type, &type) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_typeFailed);
        } else if (GCFStruct_GetInteger(call, id_complete, &complete) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_completeFailed);
        }
        if (GCFStruct_GetString(call, id_key, &key) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_keyFailed);
        } else if (GCFStruct_GetNextFV4Name(call->fields, id_param, &param) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_paramFailed);
        } else if (GCFStruct_GetNextFV4Name(call->fields, id_value, &value) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_valueFailed);
        } else if ((sc = internStarRec_PAL_malloc(sizeof(*sc))) == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            StarRec_PAL_memset(sc, 0, sizeof(*sc));
            if (VCardToken_fromStr(type, &sc->token) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_tokenFailed);
            } else if (VCardProperty_fromStr(key, &sc->property) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_propertyFailed);
            } else if (GCFStrArray_Init(&sc->paramList) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_paramInitFailed);
            } else if (GCFStrArray_Init(&sc->valueList) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_valueInitFailed);
            } else if (GCFStrArray_AddGcfFvStringList(sc->paramList, param) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_paramAddFailed);
            } else if (GCFStrArray_AddGcfFvStringList(sc->valueList, value) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_valueAddFailed);
            } else {
                sc->resp = resp;
                sc->m = m;
                sc->complete = *complete;
                if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call->id, sc, DataAccess_Call_ExportVCardCB) != 0) {
                    internStarRec_PAL_free(sc);
                    result = s_SYSTEM_ERROR;
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_insertFailed);
                }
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
