/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75Ring {
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int : 28;
};

struct GPhoneReq {
    int id;
    int code;
    struct AC75Ring arg;
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x248 - 0x1c];
    struct AC75Ring ring;
    int ringState;
};

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void AC75_DataOpen(struct AC75 *d, struct GPhoneReq *r) __asm__("FUN_0816b584");

void AC75_DataOpen(struct AC75 *d, struct GPhoneReq *r)
{
    d->ring = r->arg;
    if (d->ringState != 1) {
        if (d->ring.b3)
            d->ringState = 3;
        else
            d->ringState = 2;
        GPhoneSrv_Complete(d->srv, r, 0);
    } else {
        GPhoneSrv_Dispatch(d->srv, r, 2, 0);
    }
}
