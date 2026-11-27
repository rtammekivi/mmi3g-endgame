/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Iphone {
    char pad0[0x248];
    char job[0x79c - 0x248];
    char info[4];
};

void GPhoneInfo_GetImsi(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, int flags) __asm__("FUN_081a5b2c");

void Iphone_GetImsi(struct Iphone *d, struct GPhoneReq *req) __asm__("FUN_0819abb0");

void Iphone_GetImsi(struct Iphone *d, struct GPhoneReq *req)
{
    GPhoneInfo_GetImsi(d->info, req, d->job, 450, 3000, 0);
}
