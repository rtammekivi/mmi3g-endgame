/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct N3230 {
    char pad0[0xaf0];
    char dtmf[4];
};

void FUN_081a56c0(void *t, void *req) __asm__("FUN_081a56c0");

void N3230_SendDtmf(struct N3230 *d, struct GPhoneReq *req) __asm__("FUN_08174ee8");

void N3230_SendDtmf(struct N3230 *d, struct GPhoneReq *req)
{
    FUN_081a56c0(d->dtmf, req);
}
