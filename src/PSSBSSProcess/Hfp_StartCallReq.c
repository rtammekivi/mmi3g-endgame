/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp {
    char pad0[0x308];
    char call[4];
};

void Hfp_CallReqDone(struct Hfp *d, unsigned int status) __asm__("FUN_0816fc50");
void FUN_081a1cac(void *c, struct GPhoneReq *req, int a, int b, void (*cb)(struct Hfp *, unsigned int), struct Hfp *d) __asm__("FUN_081a1cac");

void Hfp_StartCallReq(struct Hfp *d, struct GPhoneReq *req) __asm__("FUN_0816fe04");

void Hfp_StartCallReq(struct Hfp *d, struct GPhoneReq *req)
{
    FUN_081a1cac(d->call, req, 500, 15000, Hfp_CallReqDone, d);
}
