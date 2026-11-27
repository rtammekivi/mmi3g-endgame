/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct AC75 {
    unsigned int f0 : 4;
    unsigned int busy : 1;
    unsigned int : 27;
    char pad4[0x18 - 0x4];
    struct GPhoneSrv *srv;
    char pad1c[0x28 - 0x1c];
    struct GPhoneReq req;
};

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void AC75_ReqCancel(struct AC75 *d) __asm__("FUN_0816957c");

void AC75_ReqCancel(struct AC75 *d)
{
    GPhoneSrv_Dispatch(d->srv, &d->req, 1, 0);
    d->busy = 0;
}
