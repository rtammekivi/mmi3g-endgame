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
int SIMClient_disconnect(struct SIMClient *c, int mode) __asm__("FUN_0815ea50");

int SIMClient_disconnect(struct SIMClient *c, int mode)
{
    int ret = 0;
    int m;

    if (c == 0)
        ret = 2;
    else if (c != c->self)
        ret = 1000;
    else {
        if (c->state != 1 && c->state != 2)
            ret = 1000;
        if (ret != 1000) {
            if (c->ops.disconnect != 0) {
                m = 1;
                if (mode != 0) {
                    if (mode == 1)
                        m = 2;
                    else
                        ret = 1000;
                }
                if (ret != 1000) {
                    if (c->ops.disconnect(c->ctx, m) != 0)
                        ret = 1000;
                    else
                        SIMClient_setState(c, 3);
                }
            } else
                ret = 1000;
        }
    }
    return ret;
}
