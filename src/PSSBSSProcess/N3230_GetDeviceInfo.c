/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct N3230 {
    char pad0[0x244];
    char job[0x904 - 0x244];
    char info[4];
};

void GPhoneInfo_Get(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, int flags) __asm__("FUN_081a59d4");

void N3230_GetDeviceInfo(struct N3230 *d, struct GPhoneReq *req) __asm__("FUN_08174fb8");

void N3230_GetDeviceInfo(struct N3230 *d, struct GPhoneReq *req)
{
    GPhoneInfo_Get(d->info, req, d->job, 450, 3000, 0);
}
