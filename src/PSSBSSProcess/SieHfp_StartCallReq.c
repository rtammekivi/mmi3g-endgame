/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct SieHfp {
    char pad0[0x428];
    char call[4];
};

void SieHfp_CallReqDone(struct SieHfp *d, unsigned int status) __asm__("FUN_08188944");
void FUN_081a1cac(void *c, struct GPhoneReq *req, int a, int b, void (*cb)(struct SieHfp *, unsigned int), struct SieHfp *d) __asm__("FUN_081a1cac");

void SieHfp_StartCallReq(struct SieHfp *d, struct GPhoneReq *req) __asm__("FUN_08188cb8");

void SieHfp_StartCallReq(struct SieHfp *d, struct GPhoneReq *req)
{
    FUN_081a1cac(d->call, req, 500, 15000, SieHfp_CallReqDone, d);
}
