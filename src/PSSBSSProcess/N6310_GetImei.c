/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct N6310 {
    char pad0[0x248];
    char job[0x714 - 0x248];
    char info[4];
};

void GPhoneInfo_GetImei(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, int flags) __asm__("FUN_081a5d34");

void N6310_GetImei(struct N6310 *h, struct GPhoneReq *req) __asm__("FUN_08177578");

void N6310_GetImei(struct N6310 *h, struct GPhoneReq *req)
{
    GPhoneInfo_GetImei(h->info, req, h->job, 450, 3000, 0);
}
