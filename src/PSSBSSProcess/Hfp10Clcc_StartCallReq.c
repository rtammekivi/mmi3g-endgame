/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

union GPhoneMode {
    unsigned int raw;
    struct {
        unsigned int : 4;
        unsigned int f4 : 3;
        unsigned int : 1;
        unsigned int f8 : 3;
        unsigned int f11 : 1;
        unsigned int : 20;
    } b;
};

struct Hfp10Clcc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x3ec - 0x8];
    char call[4];
};

int *GPhoneSrv_GetModel(struct GPhoneSrv *d) __asm__("FUN_0815b360");
unsigned int GPhoneSrv_GetMode(struct GPhoneSrv *d) __asm__("FUN_0815b300");
void Hfp10Clcc_CallReqDone(struct Hfp10Clcc *d, unsigned int status) __asm__("FUN_081970c4");
void FUN_081a1cac(void *c, struct GPhoneReq *req, int a, int b, void (*cb)(struct Hfp10Clcc *, unsigned int), struct Hfp10Clcc *d) __asm__("FUN_081a1cac");

void Hfp10Clcc_StartCallReq(struct Hfp10Clcc *d, struct GPhoneReq *req) __asm__("FUN_081972c0");

void Hfp10Clcc_StartCallReq(struct Hfp10Clcc *d, struct GPhoneReq *req)
{
    int timeout = 15000;
    union GPhoneMode mode;

    if (*GPhoneSrv_GetModel(d->srv) == 2 && req->code == 32) {
        mode.raw = GPhoneSrv_GetMode(d->srv);
        if (mode.b.f4 && mode.b.f8 && mode.b.f11)
            timeout = 3000;
    }
    FUN_081a1cac(d->call, req, 500, timeout, Hfp10Clcc_CallReqDone, d);
}
