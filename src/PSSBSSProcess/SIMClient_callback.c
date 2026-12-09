/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SIMClient {
    struct SIMClient *self;
    int state;
    int f08;
    void (*cb)(void *msg, void *arg);
    void *arg;
};

struct SIMEvent {
    int type;
    int a;
    int b;
    int c;
};

void SIMClient_setState(struct SIMClient *c, int state) __asm__("FUN_0815e84a");
void SIMClient_callback(struct SIMEvent *ev, void *arg) __asm__("FUN_0815ebe8");

void SIMClient_callback(struct SIMEvent *ev, void *arg)
{
    struct SIMEvent m;

    if (ev != 0) {
        struct SIMClient *c = arg;

        m.b = 0;
        m.c = 0;
        switch (ev->type) {
        case 0:
            SIMClient_setState(c, 2);
            m.type = 0;
            c->cb(&m, c->arg);
            break;
        case 1:
            SIMClient_setState(c, 0);
            m.type = 1;
            m.a = ev->a;
            c->cb(&m, c->arg);
            break;
        case 2:
            m.type = 2;
            m.b = ev->b;
            m.c = ev->c;
            c->cb(&m, c->arg);
            break;
        case 3:
            SIMClient_setState(c, 0);
            m.a = ev->a;
            m.type = 3;
            c->cb(&m, c->arg);
            break;
        default:
            break;
        }
    }
}
