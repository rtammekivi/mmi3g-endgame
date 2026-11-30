/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad004[0x9c - 0x004];
    void *gcfMsgMgr;
    char pada0[0xd8 - 0xa0];
    int handle;
    int type;
    char pade0[0x184 - 0xe0];
    int format;
};

struct DataAccess_sysCall {
    struct DataAccess *m;
    void *resp;
    char commInstName[32];
    int handle;
    int service;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int DaBtservice_fromStr(const char *s, int *out) __asm__("FUN_0806291c");
int PbapFormat_fromStr(const char *s, int *out) __asm__("FUN_080627b0");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, int n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int DataAccess_SendGCFResp(struct DataAccess *c, void *gcf, const char *ident, const char *value) __asm__("FUN_08065c18");
void DataAccess_Call_OpenCB(void) __asm__("FUN_080ba5f0");

extern const char s_PARAMETER_ERROR[] __asm__("s_08269710");
extern const char s_SYSTEM_ERROR[] __asm__("s_08269890");
extern const char msg_badHandle[] __asm__("s_0826bab0");
extern const char msg_badType[] __asm__("s_0826badc");
extern const char msg_respFailed[] __asm__("s_0826bb10");
extern const char id_commInstName[] __asm__("s_0826bb54");
extern const char msg_commInstFailed[] __asm__("s_0826bb64");
extern const char id_handle[] __asm__("s_0826bbac");
extern const char msg_handleFailed[] __asm__("s_0826bbb4");
extern const char id_service[] __asm__("s_0826aa08");
extern const char msg_serviceFailed[] __asm__("s_0826bbf0");
extern const char msg_serviceIdFailed[] __asm__("s_0826bc38");
extern const char id_format[] __asm__("s_0826bc80");
extern const char msg_formatFailed[] __asm__("s_0826bc88");
extern const char msg_mallocFailed[] __asm__("s_0826bce4");
extern const char msg_strncpyFailed[] __asm__("s_0826bd20");
extern const char msg_insertFailed[] __asm__("s_08269e18");
extern const char str_result[] __asm__("s_082683e4");
extern const char msg_sendFailed[] __asm__("s_0826bd68");

int sDataAccess_OpenCallback(struct DataAccess *m, int *call) __asm__("FUN_08067344");

int sDataAccess_OpenCallback(struct DataAccess *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *commInstName = 0;
    const char *svc = 0;
    const char *fmtStr = 0;
    int service = 8;
    int *handle = 0;
    int format;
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
        if (GCFStruct_GetString(call, id_commInstName, &commInstName) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_commInstFailed);
        } else if (GCFStruct_GetInteger(call, id_handle, &handle) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_handleFailed);
        } else if (GCFStruct_GetIdentifier(call, id_service, &svc) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_serviceFailed);
        } else if (DaBtservice_fromStr(svc, &service) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_serviceIdFailed);
        }
        if (GCFStruct_GetIdentifier(call, id_format, &fmtStr) != 0)
            m->format = 2;
        else if (PbapFormat_fromStr(fmtStr, &format) != 0) {
            m->format = 2;
            CDispatcher_SendError2Router(m->owner, msg_formatFailed);
        } else
            m->format = format;
        if (handle != 0)
            m->handle = *handle;
        switch (service) {
        case 0:
            m->type = 0;
            break;
        case 1:
            m->type = 1;
            break;
        case 2:
            m->type = 2;
            break;
        case 3:
            m->type = 3;
            break;
        case 4:
            m->type = 4;
            break;
        case 5:
            m->type = 5;
            break;
        case 6:
            m->type = 6;
            break;
        case 7:
            m->type = 7;
            break;
        default:
            m->type = -1;
            break;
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
            sc->handle = *handle;
            sc->service = service;
            if (StarRec_PAL_strncpy(sc->commInstName, commInstName, StarRec_PAL_strlen(commInstName)) == 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_strncpyFailed);
            }
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, DataAccess_Call_OpenCB) != 0) {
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
