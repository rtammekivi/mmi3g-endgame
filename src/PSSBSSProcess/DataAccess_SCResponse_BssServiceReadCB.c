/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad04[0xc8 - 0x04];
    int state;
};

struct DA_readResp {
    struct DataAccess *m;
    void *req;
    char data[0x800];
    unsigned int len;
    int status;
    int kind;
};

extern const char msg_noBuf[] __asm__("s_082d78f4");
extern const char msg_tooBig[] __asm__("s_082d7938");
extern const char msg_allocFailed[] __asm__("s_082d7994");
extern const char msg_readFailed[] __asm__("s_082d79e8");
extern const char msg_abort[] __asm__("s_082d7a44");
extern const char msg_discard[] __asm__("s_082d7a80");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int DataAccess_AllocateParseBuffer(struct DataAccess *m, void *req, const char *data, unsigned int len, char **buf, int *bufLen) __asm__("FUN_080635d0");
int DataAccess_BssFBusReadCB(struct DataAccess *m, int status, void *buf, int len) __asm__("FUN_080bb7ec");
int DataAccess_BssFBusL2cReadCB(struct DataAccess *m, int status, void *buf, int len) __asm__("FUN_080bb8fc");

void DataAccess_SCResponse_BssServiceReadCB(void *arg, int status) __asm__("FUN_080b8ed4");

void DataAccess_SCResponse_BssServiceReadCB(void *arg, int status)
{
    struct DA_readResp *ctx = arg;
    char *buf = 0;
    int bufLen = 0;

    if (ctx == 0)
        return;
    if (ctx->m != 0 && ctx->m->owner != 0) {
        if (status == 1) {
            if (ctx->data == 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_noBuf);
            else if (ctx->len > sizeof(ctx->data))
                CDispatcher_SendError2Router(ctx->m->owner, msg_tooBig);
            else if (DataAccess_AllocateParseBuffer(ctx->m, ctx->req, ctx->data, ctx->len, &buf, &bufLen) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_allocFailed);
            else {
                if (ctx->status == 0)
                    ;
                else if (ctx->status == 1)
                    ctx->m->state = 13;
                else if (ctx->status == 2)
                    ctx->m->state = 13;
                else if (ctx->status == 3)
                    ctx->m->state = 13;
                if (ctx->kind == 0)
                    ;
                else if (ctx->kind == 1) {
                    if (DataAccess_BssFBusReadCB(ctx->m, ctx->status, buf, bufLen) == 1)
                        CDispatcher_SendError2Router(ctx->m->owner, msg_readFailed);
                } else if (ctx->kind == 2) {
                    if (DataAccess_BssFBusL2cReadCB(ctx->m, ctx->status, buf, bufLen) == 1)
                        CDispatcher_SendError2Router(ctx->m->owner, msg_readFailed);
                }
            }
            if (buf != 0) {
                internStarRec_PAL_free(buf);
                buf = 0;
                bufLen = 0;
            }
        } else if (status == 2)
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_abort);
        else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discard);
    }
    internStarRec_PAL_free(ctx);
}
