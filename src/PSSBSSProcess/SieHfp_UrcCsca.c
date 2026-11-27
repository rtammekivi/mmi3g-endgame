/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SieHfp {
    char pad0[0x9f8];
    char sms[4];
};

void FUN_081a7220(void *sms, char **line, int *status) __asm__("FUN_081a7220");

void SieHfp_UrcCsca(struct SieHfp *d, char **line, int *status) __asm__("FUN_0818a2dc");

void SieHfp_UrcCsca(struct SieHfp *d, char **line, int *status)
{
    FUN_081a7220(d->sms, line, status);
}
