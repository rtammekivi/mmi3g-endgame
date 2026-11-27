/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct AppleIphone {
    char pad0[0x868];
    char cnum[4];
};

void AppleIphone_AtDone(struct AppleIphone *d, unsigned int status) __asm__("FUN_0819ca08");
void FUN_081a60b8(void *c, struct GPhoneReq *req, int a, int b, void (*cb)(struct AppleIphone *, unsigned int), struct AppleIphone *d) __asm__("FUN_081a60b8");

void AppleIphone_GetOwnNumber(struct AppleIphone *d, struct GPhoneReq *req) __asm__("FUN_0819cc48");

void AppleIphone_GetOwnNumber(struct AppleIphone *d, struct GPhoneReq *req)
{
    FUN_081a60b8(d->cnum, req, 500, 15000, AppleIphone_AtDone, d);
}
