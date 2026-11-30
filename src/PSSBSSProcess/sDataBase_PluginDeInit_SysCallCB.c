/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataBase {
    int pad0;
    int pad4;
    void *owner;
    int padc;
    struct gcfMsgMgr *gcfMsgMgr;
};

struct DataBase_pluginCall {
    struct DataBase *m;
    void *resp;
    int pluginId;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int DataBase_Common_SysCallResp(struct DataBase *m, void *resp, const char *name, const char *value) __asm__("FUN_080a59bc");
void DB_GcfMsgMgr_Call_PluginDeInitCB(void) __asm__("FUN_080c1500");

extern const char str_paramError[] __asm__("s_082c4e94");
extern const char msg_noCall[] __asm__("s_082c521c");
extern const char msg_badType[] __asm__("s_082c5264");
extern const char msg_respFailed[] __asm__("s_082c52a0");
extern const char key_pluginId[] __asm__("s_082c4f88");
extern const char msg_pluginId[] __asm__("s_082c52f8");
extern const char str_systemError[] __asm__("s_082c5058");
extern const char msg_mallocFailed[] __asm__("s_082c5354");
extern const char msg_insertFailed[] __asm__("s_082c53a4");
extern const char str_result[] __asm__("s_082c51bc");
extern const char msg_sendFailed[] __asm__("s_082c53f8");

int sDataBase_PluginDeInit_SysCallCB(struct DataBase *m, int *call) __asm__("FUN_080a5d60");

int sDataBase_PluginDeInit_SysCallCB(struct DataBase *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    int *pluginId = 0;
    const char *result = str_paramError;
    struct DataBase_pluginCall *sc;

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
        if (GCFStruct_GetInteger(call, key_pluginId, &pluginId) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_pluginId);
        } else if ((sc = internStarRec_PAL_malloc(sizeof(*sc))) == 0) {
            result = str_systemError;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            StarRec_PAL_memset(sc, 0, sizeof(*sc));
            sc->resp = resp;
            sc->m = m;
            sc->pluginId = *pluginId;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, DB_GcfMsgMgr_Call_PluginDeInitCB) != 0) {
                internStarRec_PAL_free(sc);
                result = str_systemError;
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret != 0) {
            if (DataBase_Common_SysCallResp(m, resp, str_result, result) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
    }
    return ret;
}
