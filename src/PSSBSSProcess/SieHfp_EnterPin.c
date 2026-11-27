/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct SieHfp {
    char pad0[0x2d0];
    char job[0x688 - 0x2d0];
    char pin[4];
};

void FUN_081a30a0(void *p, struct GPhoneReq *req, void *job, unsigned int delay, unsigned int timeout) __asm__("FUN_081a30a0");

void SieHfp_EnterPin(struct SieHfp *d, struct GPhoneReq *req) __asm__("FUN_08189638");

void SieHfp_EnterPin(struct SieHfp *d, struct GPhoneReq *req)
{
    FUN_081a30a0(d->pin, req, d->job, 150, 45000);
}
