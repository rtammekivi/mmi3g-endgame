/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[8];
    struct gcfMsgMgr *gcfMsgMgr;
};

enum SmsDelete { SMS_DELETE_NONE };

struct SMS_deleteCall {
    struct SMS *m;
    void *resp;
    int objectId;
    enum SmsDelete location;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *req, const char *key, const char **ident) __asm__("FUN_08048620");
int SmsDelete_fromStr(const char *s, enum SmsDelete *out) __asm__("FUN_08097bd0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int SMS_Common_SysCallResp(struct SMS *m, void *resp, const char *name, const char *value) __asm__("FUN_08097df0");
void SMS_GcfMsgMgr_Call_DeleteEntryCB(void) __asm__("FUN_08094920");

extern const char str_paramError[] __asm__("s_082aea54");
extern const char msg_noCall[] __asm__("s_082b2e88");
extern const char msg_badType[] __asm__("s_082b2ecc");
extern const char msg_respFailed[] __asm__("s_082b2f00");
extern const char key_objectId[] __asm__("s_082b06e4");
extern const char msg_objectId[] __asm__("s_082b2f50");
extern const char key_location[] __asm__("s_082b2fa4");
extern const char msg_location[] __asm__("s_082b2fb0");
extern const char msg_locationId[] __asm__("s_082b3008");
extern const char str_systemError[] __asm__("s_082aec5c");
extern const char msg_mallocFailed[] __asm__("s_082b3054");
extern const char msg_insertFailed[] __asm__("s_082b30a0");
extern const char str_result[] __asm__("s_082aed98");
extern const char msg_sendFailed[] __asm__("s_082b30f0");

int sSMS_DeleteEntry_SysCallCB(struct SMS *m, int *call) __asm__("FUN_0809a7bc");

int sSMS_DeleteEntry_SysCallCB(struct SMS *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *location = 0;
    int *objectId = 0;
    enum SmsDelete locationId = 0;
    const char *result = str_paramError;
    struct SMS_deleteCall *sc;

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
        if (GCFStruct_GetInteger(call, key_objectId, &objectId) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_objectId);
        } else if (GCFStruct_GetIdentifier(call, key_location, &location) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_location);
        } else if (SmsDelete_fromStr(location, &locationId) == 1) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_locationId);
        } else if ((sc = internStarRec_PAL_malloc(sizeof(*sc))) == 0) {
            result = str_systemError;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            StarRec_PAL_memset(sc, 0, sizeof(*sc));
            sc->resp = resp;
            sc->m = m;
            sc->objectId = *objectId;
            sc->location = locationId;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, SMS_GcfMsgMgr_Call_DeleteEntryCB) != 0) {
                internStarRec_PAL_free(sc);
                result = str_systemError;
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1) {
            if (SMS_Common_SysCallResp(m, resp, str_result, result) == 1) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
