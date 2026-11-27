/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp10Clcc {
    char pad0[0x24c];
    char job[0x9d8 - 0x24c];
    char info[4];
};

void GPhoneInfo_Get(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, int flags) __asm__("FUN_081a59d4");

void Hfp10Clcc_GetDeviceInfo(struct Hfp10Clcc *d, struct GPhoneReq *req) __asm__("FUN_08197abc");

void Hfp10Clcc_GetDeviceInfo(struct Hfp10Clcc *d, struct GPhoneReq *req)
{
    GPhoneInfo_Get(d->info, req, d->job, 450, 3000, 0);
}
