/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct AppleIphone {
    char pad0[0x3c8];
    char call[4];
};

void AppleIphone_CallReqDone(struct AppleIphone *d, unsigned int status) __asm__("FUN_0819ca4c");
void FUN_081a1cac(void *c, struct GPhoneReq *req, int a, int b, void (*cb)(struct AppleIphone *, unsigned int), struct AppleIphone *d) __asm__("FUN_081a1cac");

void AppleIphone_StartCallReq(struct AppleIphone *d, struct GPhoneReq *req) __asm__("FUN_0819cc7c");

void AppleIphone_StartCallReq(struct AppleIphone *d, struct GPhoneReq *req)
{
    FUN_081a1cac(d->call, req, 500, 15000, AppleIphone_CallReqDone, d);
}
