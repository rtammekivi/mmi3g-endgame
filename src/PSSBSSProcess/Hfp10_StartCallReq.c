/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp10 {
    char pad0[0x3a0];
    char call[4];
};

void Hfp10_CallReqDone(struct Hfp10 *d, unsigned int status) __asm__("FUN_08171fe0");
void FUN_081a1cac(void *c, struct GPhoneReq *req, int a, int b, void (*cb)(struct Hfp10 *, unsigned int), struct Hfp10 *d) __asm__("FUN_081a1cac");

void Hfp10_StartCallReq(struct Hfp10 *d, struct GPhoneReq *req) __asm__("FUN_08172194");

void Hfp10_StartCallReq(struct Hfp10 *d, struct GPhoneReq *req)
{
    FUN_081a1cac(d->call, req, 500, 15000, Hfp10_CallReqDone, d);
}
