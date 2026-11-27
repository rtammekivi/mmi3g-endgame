/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDyn {
    void *owner;
    char pad4[8];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct VCardDyn_openCall {
    struct VCardDyn *m;
    void *resp;
    char address[18];
    char service[66];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int VCardDyn_Common_SysCallResp(struct VCardDyn *m, void *resp, const char *name, const char *value) __asm__("FUN_080a0cc8");
void VCardDyn_GcfMsgMgr_Call_OpenCB(void) __asm__("FUN_0809b78c");

extern const char str_paramError[] __asm__("s_082bd19c");
extern const char msg_noCall[] __asm__("s_082bd1bc");
extern const char msg_badType[] __asm__("s_082bd1fc");
extern const char msg_respFailed[] __asm__("s_082bd230");
extern const char key_address[] __asm__("s_082bd280");
extern const char msg_getAddressFailed[] __asm__("s_082bd288");
extern const char key_service[] __asm__("s_082bd2cc");
extern const char msg_getServiceFailed[] __asm__("s_082bd2d4");
extern const char str_systemError[] __asm__("s_082bd324");
extern const char msg_mallocFailed[] __asm__("s_082bd340");
extern const char msg_insertFailed[] __asm__("s_082bd388");
extern const char str_result[] __asm__("s_082bd3d4");
extern const char msg_sendFailed[] __asm__("s_082bd3dc");

int sVCardDyn_Open_SysCallCB(struct VCardDyn *m, int *call) __asm__("FUN_080a0d64");

int sVCardDyn_Open_SysCallCB(struct VCardDyn *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *address = 0;
    const char *service = 0;
    const char *result = str_paramError;
    struct VCardDyn_openCall *sc;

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
        if (GCFStruct_GetString(call, key_address, &address) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getAddressFailed);
        } else if (GCFStruct_GetString(call, key_service, &service) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getServiceFailed);
        } else if ((sc = internStarRec_PAL_malloc(sizeof(*sc))) == 0) {
            result = str_systemError;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            StarRec_PAL_memset(sc, 0, sizeof(*sc));
            sc->m = m;
            sc->resp = resp;
            StarRec_PAL_strncpy(sc->address, address, 17);
            StarRec_PAL_strncpy(sc->service, service, 63);
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, VCardDyn_GcfMsgMgr_Call_OpenCB) != 0) {
                internStarRec_PAL_free(sc);
                result = str_systemError;
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1) {
            if (VCardDyn_Common_SysCallResp(m, resp, str_result, result) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
