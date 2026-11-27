/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct AC75 {
    char pad0[0x1370];
    char sms[4];
};

void FUN_081a7f6c(void *s, struct GPhoneReq *req) __asm__("FUN_081a7f6c");

void AC75_SmsRead(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_0816ae08");

void AC75_SmsRead(struct AC75 *d, struct GPhoneReq *req)
{
    FUN_081a7f6c(d->sms, req);
}
