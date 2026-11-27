/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct SIMClientOps {
    void *open;
    void *close;
    void *setCallback;
    void *f0c;
    void *connect;
    void *disconnect;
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

int SIMClient_init(struct SIMClient *c) __asm__("FUN_0815e7e4");

int SIMClient_init(struct SIMClient *c)
{
    int ret = 0;

    if (c == 0)
        ret = 2;
    else {
        c->state = 4;
        c->self = c;
        c->f08 = 0;
        c->f0c = 0;
        c->f10 = 0;
        c->ops.open = 0;
        c->ops.close = 0;
        c->ops.setCallback = 0;
        c->ops.f0c = 0;
        c->ops.connect = 0;
        c->ops.disconnect = 0;
        c->ops.write = 0;
        c->ops.cont = 0;
        c->ops.process = 0;
        c->ops.handover = 0;
    }
    return ret;
}
