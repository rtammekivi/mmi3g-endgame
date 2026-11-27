/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Mds {
    char pad0[0x3d8];
    char job[0xb68 - 0x3d8];
    char info[4];
};

void GPhoneInfo_Get(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, int flags) __asm__("FUN_081a59d4");

void Mds_GetDeviceInfo(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_08179b0c");

void Mds_GetDeviceInfo(struct Mds *d, struct GPhoneReq *req)
{
    GPhoneInfo_Get(d->info, req, d->job, 450, 3000, 0);
}
