/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp {
    char pad0[0x244];
    char job[0x6a0 - 0x244];
    char info[4];
};

void GPhoneInfo_Get(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, int flags) __asm__("FUN_081a59d4");

void Hfp_GetDeviceInfo(struct Hfp *d, struct GPhoneReq *req) __asm__("FUN_08170574");

void Hfp_GetDeviceInfo(struct Hfp *d, struct GPhoneReq *req)
{
    GPhoneInfo_Get(d->info, req, d->job, 450, 3000, 0);
}
