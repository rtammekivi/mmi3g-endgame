/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Mot {
    char pad0[0x9d8];
    char dtmf[4];
};

void FUN_081a56c0(void *t, void *req) __asm__("FUN_081a56c0");

void Mot_SendDtmf(struct Mot *d, struct GPhoneReq *req) __asm__("FUN_081916e4");

void Mot_SendDtmf(struct Mot *d, struct GPhoneReq *req)
{
    FUN_081a56c0(d->dtmf, req);
}
