/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Mot {
    char pad0[0x248];
    char job[0x6d4 - 0x248];
    char pin[4];
};

void FUN_081a30a0(void *p, struct GPhoneReq *req, void *job, unsigned int delay, unsigned int timeout) __asm__("FUN_081a30a0");

void Mot_EnterPin(struct Mot *d, struct GPhoneReq *req) __asm__("FUN_0819185c");

void Mot_EnterPin(struct Mot *d, struct GPhoneReq *req)
{
    FUN_081a30a0(d->pin, req, d->job, 150, 45000);
}
