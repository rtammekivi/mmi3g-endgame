/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct SIMClientOps {
    void *open;
    void *close;
    void *setCallback;
    void *stop;
    void *connect;
    void *disconnect;
    int (*write)(void *ctx, void *data, int len, int *written);
    int (*cont)(void *ctx, int mode, char *state);
    int (*handover)(void *ctx);
    int (*process)(void *ctx);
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

int SIMClient_process(struct SIMClient *c) __asm__("FUN_0815ebac");

int SIMClient_process(struct SIMClient *c)
{
    int ret = 0;

    if (c == 0)
        ret = 2;
    else if (c != c->self)
        ret = 1000;
    else if (c->ops.process == 0 || c->ops.process(c->ctx) != 0)
        ret = 1000;
    return ret;
}
