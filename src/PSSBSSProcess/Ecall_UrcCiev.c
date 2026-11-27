/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Ecall {
    char pad0[0x740];
    char ind[4];
};

int GPhoneInd_ParseCIEV(void *s, char **p, int *status) __asm__("FUN_08167898");

void Ecall_UrcCiev(struct Ecall *d, char **p, int *status) __asm__("FUN_081a057c");

void Ecall_UrcCiev(struct Ecall *d, char **p, int *status)
{
    GPhoneInd_ParseCIEV(d->ind, p, status);
}
