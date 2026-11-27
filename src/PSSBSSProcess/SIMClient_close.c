/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SIMClientOps {
    void *open;
    int (*close)(void *ctx);
    void *setCallback;
    int (*stop)(void *ctx);
    int (*connect)(void *ctx);
    int (*disconnect)(void *ctx, int mode);
    void *write;
    void *cont;
    void *handover;
    void *process;
};

struct SIMClient {
    struct SIMClient *self;
    int state;
    int f08;
    void *f0c;
    void *f10;
    char ctx[0x628];
    int f63c;
    int f640;
    struct SIMClientOps ops;
};

void SIMClient_setState(struct SIMClient *c, int state) __asm__("FUN_0815e84a");
int SIMClient_close(struct SIMClient *c) __asm__("FUN_0815e984");

int SIMClient_close(struct SIMClient *c)
{
    int ret = 0;

    if (c == 0)
        ret = 2;
    else if (c != c->self || c->state == 4)
        ret = 1000;
    else if (c->ops.stop != 0 && c->ops.stop(c->ctx) == 0) {
        if (c->ops.close != 0) {
            if (c->ops.close(c->ctx) == 0)
                SIMClient_setState(c, 4);
            else
                ret = 1000;
        }
    } else
        ret = 1000;
    return ret;
}
