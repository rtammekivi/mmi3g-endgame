/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct N6310 {
    char pad0[0x30c];
    char call[4];
};

void N6310_CallReqDone(struct N6310 *d, unsigned int status) __asm__("FUN_08176bdc");
void FUN_081a1cac(void *c, struct GPhoneReq *req, int a, int b, void (*cb)(struct N6310 *, unsigned int), struct N6310 *d) __asm__("FUN_081a1cac");

void N6310_StartCallReq(struct N6310 *d, struct GPhoneReq *req) __asm__("FUN_08176d98");

void N6310_StartCallReq(struct N6310 *d, struct GPhoneReq *req)
{
    FUN_081a1cac(d->call, req, 500, 15000, N6310_CallReqDone, d);
}
