/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct AC75 {
    char pad0[0x66c];
    char job[0x10a0 - 0x66c];
    char pin[4];
};

void FUN_081a30a0(void *p, struct GPhoneReq *req, void *job, unsigned int delay, unsigned int timeout) __asm__("FUN_081a30a0");

void AC75_EnterPin(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_0816b270");

void AC75_EnterPin(struct AC75 *d, struct GPhoneReq *req)
{
    FUN_081a30a0(d->pin, req, d->job, 150, 45000);
}
