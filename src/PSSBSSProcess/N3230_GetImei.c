/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct N3230 {
    char pad0[0x244];
    char job[0x904 - 0x244];
    char info[4];
};

void GPhoneInfo_GetImei(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, int flags) __asm__("FUN_081a5d34");

void N3230_GetImei(struct N3230 *d, struct GPhoneReq *req) __asm__("FUN_08175028");

void N3230_GetImei(struct N3230 *d, struct GPhoneReq *req)
{
    GPhoneInfo_GetImei(d->info, req, d->job, 450, 3000, 0);
}
