/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SIMClientOps {
    int (*open)(void *ctx);
    int (*close)(void *ctx);
    int (*setCallback)(void *ctx, void *cb, void *arg, void *client);
    void *stop;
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

struct SIMClientType {
    int type;
    int f04;
    void (*getOps)(struct SIMClientOps *ops);
};

extern char d_083a0907[] __asm__("d_083a0907");

void SIMClient_setState(struct SIMClient *c, int state) __asm__("FUN_0815e84a");
void SIMClient_callback(void *ev, struct SIMClient *c) __asm__("FUN_0815ebe8");
int SIMClient_open(struct SIMClient *c, int type, void *f0c, void *arg, void *f10) __asm__("FUN_0815e85c");

int SIMClient_open(struct SIMClient *c, int type, void *f0c, void *arg, void *f10)
{
    int ret = 0;
    struct SIMClientOps ops;
    int found;
    int i;
    int err;
    int t;
    struct SIMClientOps *p;

    if (c == 0)
        ret = 2;
    else if (f0c == 0)
        ret = 2;
    else if (c != c->self || c->state != 4)
        ret = 1000;
    else {
        t = type;
        c->f10 = f10;
        c->f0c = f0c;
        p = &c->ops;
        found = 0;
        i = 0;
        while (((struct SIMClientType *)(d_083a0907 + 0x11135))[i].type != 1 && !found) {
            if (t == ((struct SIMClientType *)(d_083a0907 + 0x11135))[i].type) {
                ((struct SIMClientType *)(d_083a0907 + 0x11135))[i].getOps(&ops);
                found = 1;
                p->open = ops.open;
                p->close = ops.close;
                p->setCallback = ops.setCallback;
                p->stop = ops.stop;
                p->connect = ops.connect;
                p->disconnect = ops.disconnect;
                p->write = ops.write;
                p->cont = ops.cont;
                p->handover = ops.handover;
                p->process = ops.process;
            } else
                i++;
        }
        err = 0;
        if (found != 1) {
            err = 1000;
            p->open = 0;
            p->close = 0;
            p->setCallback = 0;
            p->stop = 0;
            p->connect = 0;
            p->disconnect = 0;
            p->write = 0;
            p->cont = 0;
            p->handover = 0;
            p->process = 0;
        }
        if (err == 0 && c->ops.open != 0 && c->ops.open(c->ctx) == 0 && c->ops.setCallback != 0) {
            if (c->ops.setCallback(c->ctx, SIMClient_callback, arg, c) != 0) {
                if (c->ops.close != 0)
                    c->ops.close(c->ctx);
                ret = 1000;
            } else
                SIMClient_setState(c, 0);
        } else
            ret = 1000;
    }
    return ret;
}
