/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DCtrl {
    void *owner;
    char pad4[0x50 - 4];
    void *compList;
};

struct DCtrl_comp {
    unsigned int type;
    char name[0x40];
};

struct DCtrl_callCtx {
    struct DCtrl *m;
    void *resp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendStringListFV(void *list, const char *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");
int StarRec_LL_getFirst(void *list, void *item) __asm__("FUN_080480fc");
int StarRec_LL_getNext(void *list, void *item) __asm__("FUN_08047e5c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int DataCtrl_Common_SysCallResp(struct DCtrl *m, void *resp, const char *name, const char *value) __asm__("FUN_08060dc8");

extern const char str_ok[] __asm__("s_082d374c");
extern const char id_vcardName[] __asm__("s_082d3d48");
extern const char msg_initFailed[] __asm__("s_082d3d54");
extern const char msg_appendListFailed[] __asm__("s_082d3dac");
extern const char msg_appendFailed[] __asm__("s_082d3e10");
extern const char str_error[] __asm__("s_082d3b68");
extern const char id_result[] __asm__("s_082d3b78");
extern const char msg_respFailed[] __asm__("s_082d3e68");
extern const char msg_abortRespFailed[] __asm__("s_082d3ec0");
extern const char msg_aborted[] __asm__("s_082d3f18");
extern const char msg_discarded[] __asm__("s_082d3f64");

void DCtrl_GcfMsgMgr_Call_GetVCardsCB(void *arg, int status) __asm__("FUN_080b52e0");

void DCtrl_GcfMsgMgr_Call_GetVCardsCB(void *arg, int status)
{
    struct DCtrl_callCtx *ctx = arg;
    const char *result = str_ok;
    int err = 0;
    void *fv = 0;
    struct DCtrl_comp *comp = 0;
    int r;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            if (GCFStruct_InitListFV(&fv, id_vcardName) != 0) {
                err = 1;
                CDispatcher_SendError2Router(ctx->m->owner, msg_initFailed);
            } else {
                if (StarRec_LL_getFirst(ctx->m->compList, &comp) == 0) {
                    while (comp != 0) {
                        if (comp->type == 1) {
                            if ((r = GCFStruct_AppendStringListFV(fv, comp->name)) != 0) {
                                comp = 0;
                                err = 1;
                                CDispatcher_SendError2Router(ctx->m->owner, msg_appendListFailed);
                            } else if (StarRec_LL_getNext(ctx->m->compList, &comp) != 0)
                                comp = 0;
                        } else if (StarRec_LL_getNext(ctx->m->compList, &comp) != 0)
                            comp = 0;
                    }
                }
                if (GCFStruct_AppendFV(ctx->resp, fv) != 0) {
                    GCFStruct_FreeFV(fv);
                    err = 1;
                    CDispatcher_SendError2Router(ctx->m->owner, msg_appendFailed);
                }
            }
            if (err != 0)
                result = str_error;
            if (DataCtrl_Common_SysCallResp(ctx->m, ctx->resp, id_result, result) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->resp = 0;
        } else if (status == 2) {
            if (DataCtrl_Common_SysCallResp(ctx->m, ctx->resp, id_result, str_error) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_abortRespFailed);
            else
                ctx->resp = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->resp != 0)
        GCFStruct_FreeGCFStruct(ctx->resp);
    internStarRec_PAL_free(ctx);
}
