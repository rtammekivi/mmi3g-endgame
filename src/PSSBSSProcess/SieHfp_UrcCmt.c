/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SieHfp {
    char pad0[0x9f8];
    char sms[4];
};

void FUN_081a7190(void *sms, char **line, int *status) __asm__("FUN_081a7190");

void SieHfp_UrcCmt(struct SieHfp *d, char **line, int *status) __asm__("FUN_0818a288");

void SieHfp_UrcCmt(struct SieHfp *d, char **line, int *status)
{
    FUN_081a7190(d->sms, line, status);
}
