/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct AC75 {
    char pad0[0x1370];
    char sms[4];
};

void FUN_081a7cbc(void *s, struct GPhoneReq *req) __asm__("FUN_081a7cbc");

void AC75_SmsList(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_0816ae24");

void AC75_SmsList(struct AC75 *d, struct GPhoneReq *req)
{
    FUN_081a7cbc(d->sms, req);
}
