/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Mds {
    char pad0[0xd1c];
    char sms[4];
};

void FUN_081a7a18(void *s, struct GPhoneReq *req) __asm__("FUN_081a7a18");

void Mds_SmsSendStored(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_08179ed8");

void Mds_SmsSendStored(struct Mds *d, struct GPhoneReq *req)
{
    FUN_081a7a18(d->sms, req);
}
