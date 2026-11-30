/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DmlMgr {
    void *owner;
    char pad04[0x14 - 0x04];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct DmlMgr_featureCall {
    struct DmlMgr *m;
    void *resp;
    char address[18];
    char feature[34];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int DmlMgr_Common_SysCallResp(struct DmlMgr *m, void *resp, const char *name, const char *value) __asm__("FUN_0804bb1c");
void DmlMgr_GcfMsgMgr_Call_SetDeviceFeatureCB(void) __asm__("FUN_08049c84");

extern const char msg_noCall[] __asm__("s_08241570");
extern const char msg_badType[] __asm__("s_082415bc");
extern const char key_address[] __asm__("s_08240ec8");
extern const char msg_address[] __asm__("s_082415f8");
extern const char msg_tooLong[] __asm__("s_08241654");
extern const char key_feature[] __asm__("s_08241694");
extern const char msg_feature[] __asm__("s_0824169c");
extern const char msg_featureLong[] __asm__("s_082416f8");
extern const char msg_respFailed[] __asm__("s_08241738");
extern const char msg_mallocFailed[] __asm__("s_08241790");
extern const char msg_insertFailed[] __asm__("s_082417e4");
extern const char str_result[] __asm__("s_082411c8");
extern const char str_error[] __asm__("s_082411d0");
extern const char msg_sendFailed[] __asm__("s_0824182c");

int sDmlMgr_SetDeviceFeature_SysCallCB(struct DmlMgr *m, int *call) __asm__("FUN_0804bf24");

int sDmlMgr_SetDeviceFeature_SysCallCB(struct DmlMgr *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *address = 0;
    const char *feature = 0;
    struct DmlMgr_featureCall *sc;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (call[0] != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_GetString(call, key_address, &address) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_address);
    } else if (StarRec_PAL_strlen(address) > 17) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_tooLong);
    } else if (GCFStruct_GetString(call, key_feature, &feature) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_feature);
    } else if (StarRec_PAL_strlen(feature) > 31) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_featureLong);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        sc = internStarRec_PAL_malloc(sizeof(*sc));
        if (sc == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            sc->m = m;
            StarRec_PAL_strcpy(sc->address, address);
            StarRec_PAL_strcpy(sc->feature, feature);
            sc->resp = resp;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, DmlMgr_GcfMsgMgr_Call_SetDeviceFeatureCB) != 0) {
                internStarRec_PAL_free(sc);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret != 0) {
            if (DmlMgr_Common_SysCallResp(m, resp, str_result, str_error) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
