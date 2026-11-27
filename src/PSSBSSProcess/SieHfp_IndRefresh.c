/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct GPhoneReq;

struct SieHfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x5c4 - 0x8];
    char clcc[4];
};

int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void SieHfp_IndRefresh(struct SieHfp *d, struct GPhoneReq *req) __asm__("FUN_08189360");

void SieHfp_IndRefresh(struct SieHfp *d, struct GPhoneReq *req)
{
    FUN_081a240c(d->clcc);
    GPhoneSrv_Complete(d->srv, req, 0);
}
