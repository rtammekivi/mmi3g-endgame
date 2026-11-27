/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Mds {
    char pad0[0xd1c];
    char sms[4];
};

void FUN_081a7cbc(void *s, struct GPhoneReq *req) __asm__("FUN_081a7cbc");

void Mds_SmsList(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_08179e48");

void Mds_SmsList(struct Mds *d, struct GPhoneReq *req)
{
    FUN_081a7cbc(d->sms, req);
}
