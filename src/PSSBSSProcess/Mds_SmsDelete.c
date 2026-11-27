/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Mds {
    char pad0[0xd1c];
    char sms[4];
};

void FUN_081a7910(void *s, struct GPhoneReq *req) __asm__("FUN_081a7910");

void Mds_SmsDelete(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_08179e80");

void Mds_SmsDelete(struct Mds *d, struct GPhoneReq *req)
{
    FUN_081a7910(d->sms, req);
}
