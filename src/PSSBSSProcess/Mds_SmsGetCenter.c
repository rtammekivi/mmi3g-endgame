/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Mds {
    char pad0[0xd1c];
    char sms[4];
};

void FUN_081a6b44(void *s, struct GPhoneReq *req) __asm__("FUN_081a6b44");

void Mds_SmsGetCenter(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_08179e9c");

void Mds_SmsGetCenter(struct Mds *d, struct GPhoneReq *req)
{
    FUN_081a6b44(d->sms, req);
}
