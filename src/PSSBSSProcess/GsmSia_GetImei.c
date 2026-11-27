/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct GsmSia {
    char pad0[0x248];
    char job[0xa18 - 0x248];
    char info[4];
};

void GPhoneInfo_GetImei(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, int flags) __asm__("FUN_081a5d34");

void GsmSia_GetImei(struct GsmSia *d, struct GPhoneReq *req) __asm__("FUN_0817e7d0");

void GsmSia_GetImei(struct GsmSia *d, struct GPhoneReq *req)
{
    GPhoneInfo_GetImei(d->info, req, d->job, 450, 3000, 0);
}
