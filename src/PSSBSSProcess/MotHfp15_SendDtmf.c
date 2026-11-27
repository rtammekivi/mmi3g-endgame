/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct MotHfp15 {
    char pad0[0xbd0];
    char dtmf[4];
};

void FUN_081a56c0(void *t, void *req) __asm__("FUN_081a56c0");

void MotHfp15_SendDtmf(struct MotHfp15 *d, struct GPhoneReq *req) __asm__("FUN_08194474");

void MotHfp15_SendDtmf(struct MotHfp15 *d, struct GPhoneReq *req)
{
    FUN_081a56c0(d->dtmf, req);
}
