/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Ecall;
struct GPhoneReq;

extern char s_0835a128[] __asm__("s_0835a128");

void Ecall_SimCmd(struct Ecall *d, struct GPhoneReq *req, char *at) __asm__("FUN_0819fff8");

void Ecall_GetRevision(struct Ecall *d, struct GPhoneReq *req) __asm__("FUN_081a02a8");

void Ecall_GetRevision(struct Ecall *d, struct GPhoneReq *req)
{
    Ecall_SimCmd(d, req, s_0835a128);
}
