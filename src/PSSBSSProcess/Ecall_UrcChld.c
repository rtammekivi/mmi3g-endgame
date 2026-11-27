/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Ecall {
    char pad0[0x1b8];
    char flags[4];
};

int GPhoneFlags_ParseCHLD(void *s, char **p, int *status) __asm__("FUN_081675a4");

void Ecall_UrcChld(struct Ecall *d, char **p, int *status) __asm__("FUN_081a0560");

void Ecall_UrcChld(struct Ecall *d, char **p, int *status)
{
    GPhoneFlags_ParseCHLD(d->flags, p, status);
}
