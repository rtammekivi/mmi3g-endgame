/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad004[0x9c - 0x004];
    void *gcfMsgMgr;
};

struct DataAccess_sysCall {
    struct DataAccess *m;
    void *resp;
    int model;
    int f12;
    int f16;
    int service;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, int n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int DataAccess_SendGCFResp(struct DataAccess *c, void *gcf, const char *ident, const char *value) __asm__("FUN_08065c18");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int DataAccess_MapPhoneModel(struct DataAccess *m, const char *vendor, const char *model, int version, int *id)
    __asm__("FUN_0806561c");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int DaBtservice_fromStr(const char *s, int *out) __asm__("FUN_0806291c");
void DataAccess_Call_GetPhonebookInfoCB(void) __asm__("FUN_080b83b0");

extern const char s_PARAMETER_ERROR[] __asm__("s_08269710");
extern const char s_SYSTEM_ERROR[] __asm__("s_08269890");
extern const char msg_badHandle[] __asm__("s_0826a75c");
extern const char msg_badType[] __asm__("s_0826a794");
extern const char msg_respFailed[] __asm__("s_0826a7d4");
extern const char id_vendor[] __asm__("s_0826a824");
extern const char msg_vendorFailed[] __asm__("s_0826a82c");
extern const char msg_vendorLong[] __asm__("s_0826a888");
extern const char id_model[] __asm__("s_0826a8ec");
extern const char msg_modelFailed[] __asm__("s_0826a8f4");
extern const char msg_modelLong[] __asm__("s_0826a950");
extern const char id_version[] __asm__("s_0826a9b8");
extern const char msg_versionFailed[] __asm__("s_0826a9c0");
extern const char id_service[] __asm__("s_0826aa08");
extern const char msg_serviceFailed[] __asm__("s_0826aa10");
extern const char msg_serviceIdFailed[] __asm__("s_0826aa64");
extern const char msg_mapFailed[] __asm__("s_0826ab00");
extern const char msg_mallocFailed[] __asm__("s_0826aab8");
extern const char msg_insertFailed[] __asm__("s_0826ab5c");
extern const char str_result[] __asm__("s_082683e4");
extern const char msg_sendFailed[] __asm__("s_0826aba8");

int sDataAccess_GetPhonebookInfoCallback(struct DataAccess *m, int *call) __asm__("FUN_0806661c");

int sDataAccess_GetPhonebookInfoCallback(struct DataAccess *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *result = s_PARAMETER_ERROR;
    const char *vendor = 0;
    const char *model = 0;
    int *version = 0;
    const char *svc = 0;
    int service = 8;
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
        if (GCFStruct_GetString(call, id_vendor, &vendor) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_vendorFailed);
        } else if (StarRec_PAL_strlen(vendor) > 128) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_vendorLong);
        } else if (GCFStruct_GetString(call, id_model, &model) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_modelFailed);
        } else if (StarRec_PAL_strlen(model) > 128) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_modelLong);
        } else if (GCFStruct_GetInteger(call, id_version, &version) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_versionFailed);
        } else if (GCFStruct_GetIdentifier(call, id_service, &svc) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_serviceFailed);
        } else if (DaBtservice_fromStr(svc, &service) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_serviceIdFailed);
        } else if ((sc = internStarRec_PAL_malloc(sizeof(*sc))) == 0) {
            result = s_SYSTEM_ERROR;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            StarRec_PAL_memset(sc, 0, sizeof(*sc));
            sc->m = m;
            sc->resp = resp;
            if (DataAccess_MapPhoneModel(m, vendor, model, *version, &sc->model) != 0) {
                result = s_SYSTEM_ERROR;
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_mapFailed);
            }
            sc->service = service;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, DataAccess_Call_GetPhonebookInfoCB) != 0) {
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
