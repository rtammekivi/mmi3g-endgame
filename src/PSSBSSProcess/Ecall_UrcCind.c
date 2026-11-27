/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Ecall {
    char pad0[0x740];
    char ind[4];
};

int GPhoneInd_ParseCIND(void *s, char **p, int *status) __asm__("FUN_0816798c");

void Ecall_UrcCind(struct Ecall *d, char **p, int *status) __asm__("FUN_081a0598");

void Ecall_UrcCind(struct Ecall *d, char **p, int *status)
{
    GPhoneInd_ParseCIND(d->ind, p, status);
}
