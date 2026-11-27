/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp15 {
    char pad0[0xa68];
    char sms[4];
};

void FUN_081a70c0(void *sms, char **line, int *status) __asm__("FUN_081a70c0");

void Hfp15_UrcCmgw(struct Hfp15 *d, char **line, int *status) __asm__("FUN_0818d05c");

void Hfp15_UrcCmgw(struct Hfp15 *d, char **line, int *status)
{
    FUN_081a70c0(d->sms, line, status);
}
