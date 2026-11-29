/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDyn {
    void *owner;
    char pad04[0x18 - 0x04];
    void *oaMgr;
    char pad1c[0x4c - 0x1c];
    int devGroupId;
};

struct VCardDyn_devGroupCtx {
    struct VCardDyn *m;
    void *req;
    int devGroupId;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int ObjectAccessCore_DevGroup_Get(void *mgr, int id, char *name, int size) __asm__("FUN_080742b0");
int VcardResult_toStr(int v, const char **out) __asm__("FUN_080a0784");
int VCardDyn_Common_SysCallResp(struct VCardDyn *m, void *resp, const char *name, const char *value) __asm__("FUN_080a0cc8");

extern const char empty_str[] __asm__("d_082b4e67+1");
extern const char msg_noGroup[] __asm__("s_082b4ea8");
extern const char msg_getFailed[] __asm__("s_082b4ec8");
extern const char str_systemError[] __asm__("s_082b468c");
extern const char msg_resultStringFailed[] __asm__("s_082b4f28");
extern const char id_result[] __asm__("s_082b48f4");
extern const char msg_sysCallRespFailed[] __asm__("s_082b4f84");
extern const char str_aborted[] __asm__("s_082b4954");
extern const char msg_aborted[] __asm__("s_082b4fe4");
extern const char msg_discarded[] __asm__("s_082b503c");

void VCardDyn_GcfMsgMgr_Call_SetDevGroupCB(void *arg, int status) __asm__("FUN_0809be24");

void VCardDyn_GcfMsgMgr_Call_SetDevGroupCB(void *arg, int status)
{
    struct VCardDyn_devGroupCtx *ctx = arg;
    char name[64];
    const char *result = 0;
    int ret = 5;
    int r;

    name[0] = empty_str[0];
    memset(name + 1, 0, sizeof(name) - 1);
    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            r = ObjectAccessCore_DevGroup_Get(ctx->m->oaMgr, ctx->devGroupId, name, sizeof(name));
            if (r == 10) {
                ret = 4;
                CDispatcher_SendError2Router(ctx->m->owner, msg_noGroup);
            } else if (r == 1) {
                ret = 1;
                ctx->m->devGroupId = ctx->devGroupId;
            } else
                CDispatcher_SendError2Router(ctx->m->owner, msg_getFailed);
            if (VcardResult_toStr(ret, &result) == 1) {
                result = str_systemError;
                CDispatcher_SendError2Router(ctx->m->owner, msg_resultStringFailed);
            }
            if (VCardDyn_Common_SysCallResp(ctx->m, ctx->req, id_result, result) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sysCallRespFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (VCardDyn_Common_SysCallResp(ctx->m, ctx->req, id_result, str_aborted) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sysCallRespFailed);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    StarRec_PAL_MemFree(ctx);
}
