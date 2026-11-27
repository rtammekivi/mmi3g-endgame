/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct AC75 {
    char pad0[0x280];
    unsigned int retry;
    char pad284[0x1370 - 0x284];
    char sms[4];
};

int FUN_081a8720(void *s, struct GPhoneReq *req, void (*cb)(struct AC75 *, unsigned int), struct AC75 *d) __asm__("FUN_081a8720");
void AC75_SmsSendDone(struct AC75 *d, unsigned int status) __asm__("FUN_08168af4");

void AC75_SmsSend(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_0816ae5c");

void AC75_SmsSend(struct AC75 *d, struct GPhoneReq *req)
{
    d->retry = 0;
    FUN_081a8720(d->sms, req, AC75_SmsSendDone, d);
}
