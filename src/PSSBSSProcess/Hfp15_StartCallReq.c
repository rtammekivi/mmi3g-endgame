/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp15 {
    char pad0[0x514];
    char call[4];
};

void Hfp15_CallReqDone(struct Hfp15 *d, unsigned int status) __asm__("FUN_0818bb68");
void FUN_081a1cac(void *c, struct GPhoneReq *req, int a, int b, void (*cb)(struct Hfp15 *, unsigned int), struct Hfp15 *d) __asm__("FUN_081a1cac");

void Hfp15_StartCallReq(struct Hfp15 *d, struct GPhoneReq *req) __asm__("FUN_0818bd64");

void Hfp15_StartCallReq(struct Hfp15 *d, struct GPhoneReq *req)
{
    FUN_081a1cac(d->call, req, 500, 15000, Hfp15_CallReqDone, d);
}
