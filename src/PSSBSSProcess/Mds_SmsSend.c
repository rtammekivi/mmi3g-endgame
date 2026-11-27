/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Mds {
    char pad0[0xd1c];
    char sms[4];
};

int FUN_081a8720(void *s, struct GPhoneReq *req, void *cb, void *arg) __asm__("FUN_081a8720");

void Mds_SmsSend(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_08179eb8");

void Mds_SmsSend(struct Mds *d, struct GPhoneReq *req)
{
    FUN_081a8720(d->sms, req, 0, 0);
}
