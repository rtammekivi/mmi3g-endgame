/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct GPhoneReq {
    int id;
    unsigned int code;
    char *arg;
};

struct GPhoneDtmf {
    void *srv;
    void *job;
    unsigned int delay;
    unsigned int timeout;
    struct GPhoneReq *req;
    int idx;
    char cmd[16];
};

int GPhoneDtmf_Init(struct GPhoneDtmf *d, void *srv, void *job, unsigned int delay, unsigned int timeout) __asm__("FUN_081a5674");

int GPhoneDtmf_Init(struct GPhoneDtmf *d, void *srv, void *job, unsigned int delay, unsigned int timeout)
{
    d->srv = srv;
    d->timeout = timeout;
    d->job = job;
    d->delay = delay;
    d->req = 0;
    return 0;
}
