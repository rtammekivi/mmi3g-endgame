/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Ecall {
    char pad0[0x6c8];
    char call[4];
};

void Ecall_CallReqDone(struct Ecall *d, unsigned int status) __asm__("FUN_0819f840");
void FUN_081a1cac(void *c, struct GPhoneReq *req, int a, int b, void (*cb)(struct Ecall *, unsigned int), struct Ecall *d) __asm__("FUN_081a1cac");

void Ecall_StartCallReq(struct Ecall *d, struct GPhoneReq *req) __asm__("FUN_0819f9fc");

void Ecall_StartCallReq(struct Ecall *d, struct GPhoneReq *req)
{
    FUN_081a1cac(d->call, req, 500, 15000, Ecall_CallReqDone, d);
}
