/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Iphone {
    char pad0[0x35c];
    char call[4];
};

void Iphone_CallReqDone(struct Iphone *d, unsigned int status) __asm__("FUN_0819a244");
void FUN_081a1cac(void *c, struct GPhoneReq *req, int a, int b, void (*cb)(struct Iphone *, unsigned int), struct Iphone *d) __asm__("FUN_081a1cac");

void Iphone_StartCallReq(struct Iphone *d, struct GPhoneReq *req) __asm__("FUN_0819a42c");

void Iphone_StartCallReq(struct Iphone *d, struct GPhoneReq *req)
{
    FUN_081a1cac(d->call, req, 500, 15000, Iphone_CallReqDone, d);
}
