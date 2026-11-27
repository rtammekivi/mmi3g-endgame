/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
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

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");

int GPhoneCnum_Init(struct GPhoneCnum *n, void *srv, void *job) __asm__("FUN_081a6044");
int GPhoneCnum_DeInit(struct GPhoneCnum *n) __asm__("FUN_081a6090");

int GPhoneCnum_Init(struct GPhoneCnum *n, void *srv, void *job)
{
    int ret = 0;
    if (n->open)
        ret = -100;
    else {
        StarRec_PAL_memset(n, 0, sizeof *n);
        n->srv = srv;
        n->job = job;
        n->open = 1;
    }
    return ret;
}

int GPhoneCnum_DeInit(struct GPhoneCnum *n)
{
    int ret = 0;
    if (!n->open)
        ret = -100;
    else
        n->open = 0;
    return ret;
}
