/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct MotV3Hfp {
    char pad0[0x248];
    char job[0x63c - 0x248];
    char pin[4];
};

void FUN_081a30a0(void *p, struct GPhoneReq *req, void *job, unsigned int delay, unsigned int timeout) __asm__("FUN_081a30a0");

void MotV3Hfp_EnterPin(struct MotV3Hfp *d, struct GPhoneReq *req) __asm__("FUN_0818f2d0");

void MotV3Hfp_EnterPin(struct MotV3Hfp *d, struct GPhoneReq *req)
{
    FUN_081a30a0(d->pin, req, d->job, 150, 45000);
}
