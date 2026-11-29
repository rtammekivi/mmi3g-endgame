/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DA_oppData {
    char pad0000[0x4214];
    int pushing;
};

struct DataAccess {
    void *owner;
    char pad04[0xbc - 0x04];
    int opened;
    char padc0[0xdc - 0xc0];
    int type;
    char pade0[0x154 - 0xe0];
    struct DA_oppData *opp;
};

struct DA_pushResp {
    struct DataAccess *m;
    void *data;
};

extern const char msg_notOpen[] __asm__("s_082d813c");
extern const char msg_exportFailed[] __asm__("s_082d8178");
extern const char msg_abort[] __asm__("s_082d81dc");
extern const char msg_discard[] __asm__("s_082d8214");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int DataAccess_DeviceData_VCExportEvent(struct DataAccess *m, void *data) __asm__("FUN_080c0874");

void DataAccess_SCResponse_BssOppPushCB(void *arg, int status) __asm__("FUN_080b94c0");

void DataAccess_SCResponse_BssOppPushCB(void *arg, int status)
{
    struct DA_pushResp *ctx = arg;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (ctx->m->opened != 1 || ctx->m->type != 3)
            CDispatcher_SendError2Router(ctx->m->owner, msg_notOpen);
        else if (status == 1) {
            if (DataAccess_DeviceData_VCExportEvent(ctx->m, ctx->data) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_exportFailed);
            ctx->m->opp->pushing = 0;
        } else if (status == 2)
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_abort);
        else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discard);
    }
    internStarRec_PAL_free(ctx);
}
