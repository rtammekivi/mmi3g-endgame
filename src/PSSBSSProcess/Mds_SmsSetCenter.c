/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Mds {
    char pad0[0xd1c];
    char sms[4];
};

void FUN_081a6c08(void *s, struct GPhoneReq *req) __asm__("FUN_081a6c08");

void Mds_SmsSetCenter(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_08179f10");

void Mds_SmsSetCenter(struct Mds *d, struct GPhoneReq *req)
{
    FUN_081a6c08(d->sms, req);
}
