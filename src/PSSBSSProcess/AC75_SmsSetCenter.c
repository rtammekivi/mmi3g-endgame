/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct AC75 {
    char pad0[0x1370];
    char sms[4];
};

void FUN_081a6c08(void *s, struct GPhoneReq *req) __asm__("FUN_081a6c08");

void AC75_SmsSetCenter(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_0816aec0");

void AC75_SmsSetCenter(struct AC75 *d, struct GPhoneReq *req)
{
    FUN_081a6c08(d->sms, req);
}
