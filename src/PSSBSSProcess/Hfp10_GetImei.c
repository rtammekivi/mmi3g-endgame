/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp10 {
    char pad0[0x250];
    char job[0x7a8 - 0x250];
    char info[4];
};

void GPhoneInfo_GetImei(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, int flags) __asm__("FUN_081a5d34");

void Hfp10_GetImei(struct Hfp10 *h, struct GPhoneReq *req) __asm__("FUN_08172384");

void Hfp10_GetImei(struct Hfp10 *h, struct GPhoneReq *req)
{
    GPhoneInfo_GetImei(h->info, req, h->job, 450, 3000, 0);
}
