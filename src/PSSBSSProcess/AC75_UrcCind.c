/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75 {
    char pad0[0xd98];
    char ind[4];
};

int GPhoneInd_ParseCIND(void *s, char **p, int *status) __asm__("FUN_0816798c");

void AC75_UrcCind(struct AC75 *d, char **p, int *status) __asm__("FUN_0816bd8c");

void AC75_UrcCind(struct AC75 *d, char **p, int *status)
{
    GPhoneInd_ParseCIND(d->ind, p, status);
}
