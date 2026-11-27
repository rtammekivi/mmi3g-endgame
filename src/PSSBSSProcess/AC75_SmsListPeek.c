/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct AC75 {
    char pad0[0x1370];
    char sms[4];
};

void FUN_081a7b58(void *s, struct GPhoneReq *req, int arg) __asm__("FUN_081a7b58");

void AC75_SmsListPeek(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_0816adec");

void AC75_SmsListPeek(struct AC75 *d, struct GPhoneReq *req)
{
    FUN_081a7b58(d->sms, req, 0);
}
