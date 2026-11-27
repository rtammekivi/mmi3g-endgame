/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct MotV3Hfp {
    char pad0[0x308];
    char call[4];
};

void MotV3Hfp_CallReqDone(struct MotV3Hfp *d, unsigned int status) __asm__("FUN_0818e854");
void FUN_081a1cac(void *c, struct GPhoneReq *req, int a, int b, void (*cb)(struct MotV3Hfp *, unsigned int), struct MotV3Hfp *d) __asm__("FUN_081a1cac");

void MotV3Hfp_StartCallReq(struct MotV3Hfp *d, struct GPhoneReq *req) __asm__("FUN_0818eab8");

void MotV3Hfp_StartCallReq(struct MotV3Hfp *d, struct GPhoneReq *req)
{
    FUN_081a1cac(d->call, req, 500, 15000, MotV3Hfp_CallReqDone, d);
}
