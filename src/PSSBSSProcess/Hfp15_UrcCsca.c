/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp15 {
    char pad0[0xa68];
    char sms[4];
};

void FUN_081a7220(void *sms, char **line, int *status) __asm__("FUN_081a7220");

void Hfp15_UrcCsca(struct Hfp15 *d, char **line, int *status) __asm__("FUN_0818d0e8");

void Hfp15_UrcCsca(struct Hfp15 *d, char **line, int *status)
{
    FUN_081a7220(d->sms, line, status);
}
