/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Iphone {
    char pad0[0x9b0];
    char cnum[4];
};

void Iphone_AtDone(struct Iphone *d, unsigned int status) __asm__("FUN_08199f90");
void FUN_081a60b8(void *c, struct GPhoneReq *req, int a, int b, void (*cb)(struct Iphone *, unsigned int), struct Iphone *d) __asm__("FUN_081a60b8");

void Iphone_GetOwnNumber(struct Iphone *d, struct GPhoneReq *req) __asm__("FUN_0819a3f8");

void Iphone_GetOwnNumber(struct Iphone *d, struct GPhoneReq *req)
{
    FUN_081a60b8(d->cnum, req, 500, 15000, Iphone_AtDone, d);
}
