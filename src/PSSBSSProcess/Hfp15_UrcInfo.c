/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp15 {
    char pad0[0x848];
    char info[4];
};

int FUN_081a5e30(void *p, char **line, int *status) __asm__("FUN_081a5e30");

void Hfp15_UrcInfo(struct Hfp15 *d, char **line, int *status) __asm__("FUN_0818d52c");

void Hfp15_UrcInfo(struct Hfp15 *d, char **line, int *status)
{
    FUN_081a5e30(d->info, line, status);
}
