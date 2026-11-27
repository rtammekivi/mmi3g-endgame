/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct GsmSia {
    char pad0[0x248];
    char job[0x8c8 - 0x248];
    char pin[4];
};

void FUN_081a30a0(void *p, struct GPhoneReq *req, void *job, unsigned int delay, unsigned int timeout) __asm__("FUN_081a30a0");

void GsmSia_EnterPin(struct GsmSia *d, struct GPhoneReq *req) __asm__("FUN_0817e808");

void GsmSia_EnterPin(struct GsmSia *d, struct GPhoneReq *req)
{
    FUN_081a30a0(d->pin, req, d->job, 150, 45000);
}
