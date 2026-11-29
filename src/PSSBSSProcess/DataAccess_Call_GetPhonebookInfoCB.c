/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
};

struct DA_pbInfoArgs {
    void *model;
    int a;
    int b;
};

struct DA_pbInfoCtx {
    struct DataAccess *m;
    void *req;
    struct DA_pbInfoArgs args;
    int c;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int DataAccess_SendGCFResp(struct DataAccess *c, void *gcf, const char *ident, const char *value) __asm__("FUN_08065c18");
int DataAccess_GetPhonebookInfo(struct DataAccess *m, struct DA_pbInfoArgs args, int d, int c, int **list, int *count) __asm__("FUN_080bd3e8");
int DataAccess_GcfAppend_PbTypeList(struct DataAccess *m, void *resp, const char *name, int *list, int count) __asm__("FUN_080bd518");

extern const char s_OK[] __asm__("s_082d5e94");
extern const char s_NOT_SUPPORTED[] __asm__("s_082d6158");
extern const char s_SYSTEM_ERROR[] __asm__("s_082d5ebc");
extern const char s_ABORTED[] __asm__("s_082d5fc0");
extern const char key_list[] __asm__("s_082d65ec");
extern const char key_result[] __asm__("s_082d5fd4");
extern const char msg_appendFailed[] __asm__("s_082d6d84");
extern const char msg_aborted[] __asm__("s_082d6dd4");
extern const char msg_respFailed[] __asm__("s_082d6e28");
extern const char msg_discarded[] __asm__("s_082d6e80");

void DataAccess_Call_GetPhonebookInfoCB(void *arg, int status) __asm__("FUN_080b83b0");

void DataAccess_Call_GetPhonebookInfoCB(void *arg, int status)
{
    const char *str = s_OK;
    int *list = 0;
    int count = 0;
    struct DA_pbInfoCtx *ctx = arg;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            if (DataAccess_GetPhonebookInfo(ctx->m, ctx->args, 0, ctx->c, &list, &count) != 0 || count == 0)
                str = s_NOT_SUPPORTED;
            if (DataAccess_GcfAppend_PbTypeList(ctx->m, ctx->req, key_list, list, count) != 0) {
                str = s_SYSTEM_ERROR;
                CDispatcher_SendError2Router(ctx->m->owner, msg_appendFailed);
            }
            if (DataAccess_SendGCFResp(ctx->m, ctx->req, key_result, str) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
            if (DataAccess_SendGCFResp(ctx->m, ctx->req, key_result, s_ABORTED) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    StarRec_PAL_MemFree(ctx);
}
