/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Mds {
    char pad0[0x3d8];
    char job[0xb68 - 0x3d8];
    char info[4];
};

void GPhoneInfo_GetImei(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, int flags) __asm__("FUN_081a5d34");

void Mds_GetImei(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_08179b7c");

void Mds_GetImei(struct Mds *d, struct GPhoneReq *req)
{
    GPhoneInfo_GetImei(d->info, req, d->job, 450, 3000, 0);
}
