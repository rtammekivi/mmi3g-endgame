/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Ecall;
struct GPhoneReq;

extern char s_0835a118[] __asm__("s_0835a118");

void Ecall_SimCmd(struct Ecall *d, struct GPhoneReq *req, char *at) __asm__("FUN_0819fff8");

void Ecall_GetManufacturer(struct Ecall *d, struct GPhoneReq *req) __asm__("FUN_081a0270");

void Ecall_GetManufacturer(struct Ecall *d, struct GPhoneReq *req)
{
    Ecall_SimCmd(d, req, s_0835a118);
}
