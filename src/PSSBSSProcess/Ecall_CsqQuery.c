/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Ecall {
    char pad0[0x8e8];
    char csq[4];
};

int GPhoneCsq_Query(void *c) __asm__("FUN_081a3788");

void Ecall_CsqQuery(struct Ecall *d) __asm__("FUN_0819f2cc");

void Ecall_CsqQuery(struct Ecall *d)
{
    GPhoneCsq_Query(d->csq);
}
