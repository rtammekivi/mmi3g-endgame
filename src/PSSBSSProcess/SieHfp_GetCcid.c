/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct SieHfp {
    char pad0[0x2d0];
    char job[0x7d8 - 0x2d0];
    char info[4];
};

extern char s_AT_SCID[] __asm__("s_0835819c");

void FUN_081a5c30(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, const char *cmd) __asm__("FUN_081a5c30");

void SieHfp_GetCcid(struct SieHfp *d, struct GPhoneReq *req) __asm__("FUN_081895fc");

void SieHfp_GetCcid(struct SieHfp *d, struct GPhoneReq *req)
{
    FUN_081a5c30(d->info, req, d->job, 450, 3000, s_AT_SCID);
}
