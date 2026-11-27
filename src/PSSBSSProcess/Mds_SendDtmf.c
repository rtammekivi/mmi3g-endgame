/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Mds {
    char pad0[0x1090];
    char dtmf[4];
};

void FUN_081a56c0(void *t, struct GPhoneReq *req) __asm__("FUN_081a56c0");

void Mds_SendDtmf(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_081799e4");

void Mds_SendDtmf(struct Mds *d, struct GPhoneReq *req)
{
    FUN_081a56c0(d->dtmf, req);
}
