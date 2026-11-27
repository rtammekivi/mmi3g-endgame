/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct AC75 {
    char pad0[0x66c];
    char job[0x1324 - 0x66c];
    char lock[4];
};

int FUN_081a62c4(void *l, struct GPhoneReq *req, void *job, unsigned int delay, unsigned int timeout) __asm__("FUN_081a62c4");

void AC75_FacilityLock(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_0816af14");

void AC75_FacilityLock(struct AC75 *d, struct GPhoneReq *req)
{
    FUN_081a62c4(d->lock, req, d->job, 10, 40000);
}
