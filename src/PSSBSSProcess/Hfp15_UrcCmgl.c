/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp15 {
    char pad0[0xa68];
    char sms[4];
};

void FUN_081a6e04(void *sms, char **line, int *status) __asm__("FUN_081a6e04");

void Hfp15_UrcCmgl(struct Hfp15 *d, char **line, int *status) __asm__("FUN_0818d008");

void Hfp15_UrcCmgl(struct Hfp15 *d, char **line, int *status)
{
    FUN_081a6e04(d->sms, line, status);
}
