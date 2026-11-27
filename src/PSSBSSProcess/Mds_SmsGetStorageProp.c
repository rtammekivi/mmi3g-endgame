/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Mds {
    char pad0[0xd1c];
    char sms[4];
};

void FUN_081a6d44(void *s, struct GPhoneReq *req) __asm__("FUN_081a6d44");

void Mds_SmsGetStorageProp(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_08179e64");

void Mds_SmsGetStorageProp(struct Mds *d, struct GPhoneReq *req)
{
    FUN_081a6d44(d->sms, req);
}
