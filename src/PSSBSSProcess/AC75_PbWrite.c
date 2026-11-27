/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct AC75 {
    char pad0[0x118c];
    char pb[4];
};

void FUN_08048444(void) __asm__("FUN_08048444");
void GPhonePb_Write(void *pb, struct GPhoneReq *req, int a, int b, void (*f)(void), int c) __asm__("FUN_081a4704");

void AC75_PbWrite(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_08169e48");

void AC75_PbWrite(struct AC75 *d, struct GPhoneReq *req)
{
    GPhonePb_Write(d->pb, req, 0, 0, FUN_08048444, 0);
}
