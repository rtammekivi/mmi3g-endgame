/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp10Clcc {
    char pad0[0x24c];
    char job[0x9d8 - 0x24c];
    char info[4];
};

void GPhoneInfo_GetImei(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, int flags) __asm__("FUN_081a5d34");

void Hfp10Clcc_GetImei(struct Hfp10Clcc *d, struct GPhoneReq *req) __asm__("FUN_08197b2c");

void Hfp10Clcc_GetImei(struct Hfp10Clcc *d, struct GPhoneReq *req)
{
    GPhoneInfo_GetImei(d->info, req, d->job, 450, 3000, 0);
}
