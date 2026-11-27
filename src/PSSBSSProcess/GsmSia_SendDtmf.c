/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct GsmSia {
    char pad0[0xc04];
    char dtmf[4];
};

void FUN_081a56c0(void *t, struct GPhoneReq *req) __asm__("FUN_081a56c0");

void GsmSia_SendDtmf(struct GsmSia *d, struct GPhoneReq *req) __asm__("FUN_0817e690");

void GsmSia_SendDtmf(struct GsmSia *d, struct GPhoneReq *req)
{
    FUN_081a56c0(d->dtmf, req);
}
