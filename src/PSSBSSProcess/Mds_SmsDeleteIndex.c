/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Mds {
    char pad0[0xd1c];
    char sms[4];
};

void FUN_081a83dc(void *s, struct GPhoneReq *req) __asm__("FUN_081a83dc");

void Mds_SmsDeleteIndex(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_08179df4");

void Mds_SmsDeleteIndex(struct Mds *d, struct GPhoneReq *req)
{
    FUN_081a83dc(d->sms, req);
}
