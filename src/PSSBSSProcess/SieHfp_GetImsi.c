/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct SieHfp {
    char pad0[0x2d0];
    char job[0x7d8 - 0x2d0];
    char info[4];
};

void GPhoneInfo_GetImsi(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, int flags) __asm__("FUN_081a5b2c");

void SieHfp_GetImsi(struct SieHfp *d, struct GPhoneReq *req) __asm__("FUN_0818958c");

void SieHfp_GetImsi(struct SieHfp *d, struct GPhoneReq *req)
{
    GPhoneInfo_GetImsi(d->info, req, d->job, 450, 3000, 0);
}
