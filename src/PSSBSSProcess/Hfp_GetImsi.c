/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp {
    char pad0[0x244];
    char job[0x6a0 - 0x244];
    char info[4];
};

void GPhoneInfo_GetImsi(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, int flags) __asm__("FUN_081a5b2c");

void Hfp_GetImsi(struct Hfp *d, struct GPhoneReq *req) __asm__("FUN_081705ac");

void Hfp_GetImsi(struct Hfp *d, struct GPhoneReq *req)
{
    GPhoneInfo_GetImsi(d->info, req, d->job, 450, 3000, 0);
}
