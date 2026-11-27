/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneParam {
    unsigned int type;
    int val;
    char data[52];
};

struct GPhoneReq {
    int id;
    int code;
    unsigned int arg;
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
};

void AC75_GetParam(struct AC75 *d, unsigned int type, struct GPhoneParam *p) __asm__("FUN_0816813c");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void AC75_GetParamReq(struct AC75 *d, struct GPhoneReq *r) __asm__("FUN_08169988");

void AC75_GetParamReq(struct AC75 *d, struct GPhoneReq *r)
{
    struct GPhoneParam p;

    AC75_GetParam(d, r->arg, &p);
    if (p.type <= 32)
        GPhoneSrv_Complete(d->srv, r, &p);
    else
        GPhoneSrv_Dispatch(d->srv, r, 2, 0);
}
