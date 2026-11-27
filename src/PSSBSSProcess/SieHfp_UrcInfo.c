/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SieHfp {
    char pad0[0x7d8];
    char info[4];
};

int FUN_081a5e30(void *p, char **line, int *status) __asm__("FUN_081a5e30");

void SieHfp_UrcInfo(struct SieHfp *d, char **line, int *status) __asm__("FUN_0818a814");

void SieHfp_UrcInfo(struct SieHfp *d, char **line, int *status)
{
    FUN_081a5e30(d->info, line, status);
}
