/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct N6310 {
    char pad0[0x248];
    char job[0x714 - 0x248];
    char info[4];
};

void GPhoneInfo_GetImsi(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, int flags) __asm__("FUN_081a5b2c");

void N6310_GetImsi(struct N6310 *h, struct GPhoneReq *req) __asm__("FUN_08177540");

void N6310_GetImsi(struct N6310 *h, struct GPhoneReq *req)
{
    GPhoneInfo_GetImsi(h->info, req, h->job, 450, 3000, 0);
}
