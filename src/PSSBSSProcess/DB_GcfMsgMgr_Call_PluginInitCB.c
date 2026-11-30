/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataBase {
    int pad0;
    int pad4;
    void *owner;
    int padc;
    void *gcfMsgMgr;
    int opened;
};

struct DataBase_Plugin {
    int id;
    int (*init)(void *);
    int (*deinit)(void);
    int (*exec)(void *, int, void *, void *);
};

struct DataBase_pluginCall {
    struct DataBase *m;
    void *resp;
    int pluginId;
    void *params;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int *DataBase_GetDb(void) __asm__("FUN_080a63b4");
int Unidb_ErrCode(int id) __asm__("FUN_080b460c");
int sDataBase_GetPlugin(struct DataBase *db, int id, struct DataBase_Plugin **out) __asm__("FUN_080c1094");
void sDB_OutputUniDBError(struct DataBase *m, int err) __asm__("FUN_080c10cc");
int DataBase_Common_SysCallResp(struct DataBase *m, void *resp, const char *name, const char *value) __asm__("FUN_080a59bc");

extern const char str_ok[] __asm__("s_082e30a4");
extern const char msg_notOpened[] __asm__("s_082e34c0");
extern const char str_paramError[] __asm__("s_082e30b4");
extern const char msg_getPlugin[] __asm__("s_082e3500");
extern const char msg_initParam[] __asm__("s_082e3554");
extern const char str_systemError[] __asm__("s_082e318c");
extern const char msg_initSystem[] __asm__("s_082e35b4");
extern const char msg_initDatabase[] __asm__("s_082e3610");
extern const char msg_initPlugin[] __asm__("s_082e366c");
extern const char str_aborted[] __asm__("s_082e32c4");
extern const char msg_initAborted[] __asm__("s_082e36c8");
extern const char msg_initUnknown[] __asm__("s_082e3724");
extern const char str_result[] __asm__("s_082e2f98");
extern const char msg_respFailed[] __asm__("s_082e3798");
extern const char msg_aborted[] __asm__("s_082e37f4");
extern const char msg_discarded[] __asm__("s_082e3848");

void DB_GcfMsgMgr_Call_PluginInitCB(void *arg, int status) __asm__("FUN_080c16b8");

void DB_GcfMsgMgr_Call_PluginInitCB(void *arg, int status)
{
    struct DataBase_pluginCall *ctx = arg;
    const char *result = str_ok;
    struct DataBase_Plugin *plugin = 0;
    int err = 0;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            if (ctx->m->opened == 0) {
                CDispatcher_SendError2Router(ctx->m->owner, msg_notOpened);
            } else {
                if (sDataBase_GetPlugin(ctx->m, ctx->pluginId, &plugin) == 1) {
                    result = str_paramError;
                    CDispatcher_SendError2Router(ctx->m->owner, msg_getPlugin);
                } else {
                    switch (plugin->init(ctx->params)) {
                    case 0:
                        break;
                    case 1:
                        result = str_paramError;
                        CDispatcher_SendError2Router(ctx->m->owner, msg_initParam);
                        break;
                    case 2:
                        result = str_systemError;
                        CDispatcher_SendError2Router(ctx->m->owner, msg_initSystem);
                        err = Unidb_ErrCode(*DataBase_GetDb());
                        break;
                    case 3:
                        result = str_systemError;
                        CDispatcher_SendError2Router(ctx->m->owner, msg_initDatabase);
                        err = Unidb_ErrCode(*DataBase_GetDb());
                        break;
                    case 4:
                        result = str_systemError;
                        CDispatcher_SendError2Router(ctx->m->owner, msg_initPlugin);
                        err = Unidb_ErrCode(*DataBase_GetDb());
                        break;
                    case 5:
                        result = str_aborted;
                        CDispatcher_SendError2Router(ctx->m->owner, msg_initAborted);
                        break;
                    default:
                        result = str_systemError;
                        CDispatcher_SendError2Router(ctx->m->owner, msg_initUnknown);
                        break;
                    }
                }
                if (err != 0)
                    sDB_OutputUniDBError(ctx->m, err);
                if (DataBase_Common_SysCallResp(ctx->m, ctx->resp, str_result, result) == 1)
                    CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
                else
                    ctx->resp = 0;
            }
        } else if (status == 2) {
            if (DataBase_Common_SysCallResp(ctx->m, ctx->resp, str_result, str_aborted) == 1)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->resp = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->resp != 0)
        GCFStruct_FreeGCFStruct(ctx->resp);
    if (ctx->params != 0)
        GCFStrArray_DeInit(&ctx->params);
    internStarRec_PAL_free(ctx);
}
