/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCtx {
    int a;
    int b;
};

struct GPhoneOpenParam {
    char pad[44];
    void *cb2;
    void *cb1;
};

struct GPhone {
    unsigned init : 1;
    unsigned open : 1;
    unsigned : 30;
    struct GPhoneOpenParam param;
    struct GPhoneCtx ctx;
};

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");

int GPhone_Open(struct GPhone *g, struct GPhoneOpenParam *p, struct GPhoneCtx *ctx) __asm__("FUN_0815904c");

int GPhone_Open(struct GPhone *g, struct GPhoneOpenParam *p, struct GPhoneCtx *ctx)
{
    int ret = 0;

    if (g == 0)
        return -9999;
    if (p == 0)
        ret = -1001;
    else if (p->cb1 == 0)
        ret = -1002;
    else if (p->cb2 == 0)
        ret = -1003;
    else if (ctx == 0)
        ret = -1004;
    else if (!g->init)
        ret = -100;
    else if (g->open)
        ret = -101;
    else {
        memcpy(&g->param, p, sizeof *p);
        g->ctx = *ctx;
        g->open = 1;
    }
    return ret;
}
