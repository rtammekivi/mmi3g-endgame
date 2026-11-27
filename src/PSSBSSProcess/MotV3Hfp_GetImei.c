/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct MotV3Hfp {
    char pad0[0x248];
    char job[0x790 - 0x248];
    char info[4];
};

void GPhoneInfo_GetImei(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, int flags) __asm__("FUN_081a5d34");

void MotV3Hfp_GetImei(struct MotV3Hfp *d, struct GPhoneReq *req) __asm__("FUN_0818f298");

void MotV3Hfp_GetImei(struct MotV3Hfp *d, struct GPhoneReq *req)
{
    GPhoneInfo_GetImei(d->info, req, d->job, 450, 3000, 0);
}
