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

void SIMClient_setState(struct SIMClient *c, int state) __asm__("FUN_0815e84a");

void SIMClient_setState(struct SIMClient *c, int state)
{
    c->state = state;
}
