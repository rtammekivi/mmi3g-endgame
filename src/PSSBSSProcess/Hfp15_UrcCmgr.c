/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp15 {
    char pad0[0xa68];
    char sms[4];
};

void FUN_081a6f0c(void *sms, char **line, int *status) __asm__("FUN_081a6f0c");

void Hfp15_UrcCmgr(struct Hfp15 *d, char **line, int *status) __asm__("FUN_0818d024");

void Hfp15_UrcCmgr(struct Hfp15 *d, char **line, int *status)
{
    FUN_081a6f0c(d->sms, line, status);
}
