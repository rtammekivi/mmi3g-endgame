/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp10 {
    char pad0[0x250];
    char job[0x7a8 - 0x250];
    char info[4];
};

void GPhoneInfo_GetImsi(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, int flags) __asm__("FUN_081a5b2c");

void Hfp10_GetImsi(struct Hfp10 *h, struct GPhoneReq *req) __asm__("FUN_0817234c");

void Hfp10_GetImsi(struct Hfp10 *h, struct GPhoneReq *req)
{
    GPhoneInfo_GetImsi(h->info, req, h->job, 450, 3000, 0);
}
