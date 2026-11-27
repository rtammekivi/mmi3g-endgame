/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Iphone {
    char pad0[0x248];
    char job[0x79c - 0x248];
    char info[4];
};

void GPhoneInfo_Get(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, int flags) __asm__("FUN_081a59d4");

void Iphone_GetDeviceInfo(struct Iphone *d, struct GPhoneReq *req) __asm__("FUN_0819ab78");

void Iphone_GetDeviceInfo(struct Iphone *d, struct GPhoneReq *req)
{
    GPhoneInfo_Get(d->info, req, d->job, 450, 3000, 0);
}
