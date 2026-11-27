/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct N6310 {
    char pad0[0x248];
    char job[0x714 - 0x248];
    char info[4];
};

void GPhoneInfo_Get(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, int flags) __asm__("FUN_081a59d4");

void N6310_GetDeviceInfo(struct N6310 *h, struct GPhoneReq *req) __asm__("FUN_08177508");

void N6310_GetDeviceInfo(struct N6310 *h, struct GPhoneReq *req)
{
    GPhoneInfo_Get(h->info, req, h->job, 450, 3000, 0);
}
