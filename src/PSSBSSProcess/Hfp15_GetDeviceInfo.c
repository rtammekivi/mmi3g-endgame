/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp15 {
    char pad0[0x248];
    char job[0x848 - 0x248];
    char info[4];
};

void GPhoneInfo_Get(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, int flags) __asm__("FUN_081a59d4");

void Hfp15_GetDeviceInfo(struct Hfp15 *d, struct GPhoneReq *req) __asm__("FUN_0818c4d4");

void Hfp15_GetDeviceInfo(struct Hfp15 *d, struct GPhoneReq *req)
{
    GPhoneInfo_Get(d->info, req, d->job, 450, 3000, 0);
}
