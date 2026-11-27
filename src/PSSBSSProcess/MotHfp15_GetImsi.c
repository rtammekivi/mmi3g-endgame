/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct MotHfp15 {
    char pad0[0x24c];
    char job[0x9e4 - 0x24c];
    char info[4];
};

void GPhoneInfo_GetImsi(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, int flags) __asm__("FUN_081a5b2c");

void MotHfp15_GetImsi(struct MotHfp15 *d, struct GPhoneReq *req) __asm__("FUN_0819457c");

void MotHfp15_GetImsi(struct MotHfp15 *d, struct GPhoneReq *req)
{
    GPhoneInfo_GetImsi(d->info, req, d->job, 450, 3000, 0);
}
