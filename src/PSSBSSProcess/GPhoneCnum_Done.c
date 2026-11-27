/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq {
    int id;
    unsigned int code;
    void *arg;
};

struct GPhoneCnum {
    void *srv;
    void *job;
    unsigned int open : 1;
    unsigned int valid : 1;
    unsigned int : 30;
    int f0c;
    unsigned int delay;
    unsigned int timeout;
    void *ctx;
    void (*cb)(void *ctx);
};

void GPhoneCnum_Done(struct GPhoneCnum *n) __asm__("FUN_081a6240");

void GPhoneCnum_Done(struct GPhoneCnum *n)
{
    n->cb(n->ctx);
}
