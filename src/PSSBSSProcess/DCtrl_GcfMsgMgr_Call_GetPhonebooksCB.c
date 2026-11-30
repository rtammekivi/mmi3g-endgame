/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DCtrl {
    void *owner;
    char pad4[0x50 - 4];
    void *compList;
};

struct DCtrl_comp {
    unsigned int type;
    char name[0x40];
    char address[0x40];
    int dataType;
};

struct DCtrl_callCtx {
    struct DCtrl *m;
    void *resp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendStringListFV(void *list, const char *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");
int StarRec_LL_getFirst(void *list, void *item) __asm__("FUN_080480fc");
int StarRec_LL_getNext(void *list, void *item) __asm__("FUN_08047e5c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int DataType_toStr(int v, const char **out) __asm__("FUN_08060b98");
int DataCtrl_Common_SysCallResp(struct DCtrl *m, void *resp, const char *name, const char *value) __asm__("FUN_08060dc8");

extern const char str_ok[] __asm__("s_082d374c");
extern const char id_phonebookName[] __asm__("s_082d375c");
extern const char msg_initName[] __asm__("s_082d376c");
extern const char id_assignedPhone[] __asm__("s_082d37cc");
extern const char msg_initPhone[] __asm__("s_082d37dc");
extern const char id_phonebookType[] __asm__("s_082d383c");
extern const char msg_initType[] __asm__("s_082d384c");
extern const char msg_appendName[] __asm__("s_082d38ac");
extern const char msg_appendPhone[] __asm__("s_082d3918");
extern const char msg_typeString[] __asm__("s_082d3984");
extern const char msg_appendType[] __asm__("s_082d39dc");
extern const char msg_fvName[] __asm__("s_082d3a48");
extern const char msg_fvPhone[] __asm__("s_082d3aa8");
extern const char msg_fvType[] __asm__("s_082d3b08");
extern const char str_error[] __asm__("s_082d3b68");
extern const char id_result[] __asm__("s_082d3b78");
extern const char msg_appendResult[] __asm__("s_082d3b80");
extern const char msg_sendFailed[] __asm__("s_082d3be0");
extern const char msg_abortRespFailed[] __asm__("s_082d3c40");
extern const char msg_aborted[] __asm__("s_082d3c9c");
extern const char msg_discarded[] __asm__("s_082d3cf0");

void DCtrl_GcfMsgMgr_Call_GetPhonebooksCB(void *arg, int status) __asm__("FUN_080b5014");

void DCtrl_GcfMsgMgr_Call_GetPhonebooksCB(void *arg, int status)
{
    struct DCtrl_callCtx *ctx = arg;
    const char *result = str_ok;
    int err = 0;
    void *fvName = 0;
    void *fvPhone = 0;
    void *fvType = 0;
    const char *typeStr = 0;
    struct DCtrl_comp *comp = 0;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            if (GCFStruct_InitListFV(&fvName, id_phonebookName) != 0) {
                err = 1;
                CDispatcher_SendError2Router(ctx->m->owner, msg_initName);
            } else if (GCFStruct_InitListFV(&fvPhone, id_assignedPhone) != 0) {
                err = 1;
                CDispatcher_SendError2Router(ctx->m->owner, msg_initPhone);
            } else if (GCFStruct_InitListFV(&fvType, id_phonebookType) != 0) {
                err = 1;
                CDispatcher_SendError2Router(ctx->m->owner, msg_initType);
            } else {
                if (StarRec_LL_getFirst(ctx->m->compList, &comp) == 0) {
                    while (comp != 0) {
                        if (comp->type == 0) {
                            if (GCFStruct_AppendStringListFV(fvName, comp->name) != 0) {
                                comp = 0;
                                err = 1;
                                CDispatcher_SendError2Router(ctx->m->owner, msg_appendName);
                            } else if (GCFStruct_AppendStringListFV(fvPhone, comp->address) != 0) {
                                comp = 0;
                                err = 1;
                                CDispatcher_SendError2Router(ctx->m->owner, msg_appendPhone);
                            } else if (DataType_toStr(comp->dataType, &typeStr) != 0) {
                                comp = 0;
                                err = 1;
                                CDispatcher_SendError2Router(ctx->m->owner, msg_typeString);
                            } else if (GCFStruct_AppendIdentListFV(fvType, typeStr) != 0) {
                                comp = 0;
                                err = 1;
                                CDispatcher_SendError2Router(ctx->m->owner, msg_appendType);
                            } else if (StarRec_LL_getNext(ctx->m->compList, &comp) != 0)
                                comp = 0;
                        } else if (StarRec_LL_getNext(ctx->m->compList, &comp) != 0)
                            comp = 0;
                    }
                }
                if (GCFStruct_AppendFV(ctx->resp, fvName) != 0) {
                    err = 1;
                    GCFStruct_FreeFV(fvName);
                    CDispatcher_SendError2Router(ctx->m->owner, msg_fvName);
                }
                if (GCFStruct_AppendFV(ctx->resp, fvPhone) != 0) {
                    err = 1;
                    GCFStruct_FreeFV(fvPhone);
                    CDispatcher_SendError2Router(ctx->m->owner, msg_fvPhone);
                }
                if (GCFStruct_AppendFV(ctx->resp, fvType) != 0) {
                    err = 1;
                    GCFStruct_FreeFV(fvType);
                    CDispatcher_SendError2Router(ctx->m->owner, msg_fvType);
                }
            }
            if (err != 0)
                result = str_error;
            if (GCFStruct_AppendIdentFV(ctx->resp, id_result, result) != 0) {
                GCFStruct_FreeGCFStruct(ctx->resp);
                CDispatcher_SendError2Router(ctx->m->owner, msg_appendResult);
            } else if (CDispatcher_SendGCFStruct2Router(ctx->m->owner, ctx->resp) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sendFailed);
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
