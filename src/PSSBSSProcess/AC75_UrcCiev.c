/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75 {
    char pad0[0xd98];
    char ind[4];
};

int GPhoneInd_ParseCIEV(void *s, char **p, int *status) __asm__("FUN_08167898");

void AC75_UrcCiev(struct AC75 *d, char **p, int *status) __asm__("FUN_0816bd70");

void AC75_UrcCiev(struct AC75 *d, char **p, int *status)
{
    GPhoneInd_ParseCIEV(d->ind, p, status);
}
