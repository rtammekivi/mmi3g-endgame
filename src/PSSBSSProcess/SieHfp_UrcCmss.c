/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SieHfp {
    char pad0[0x9f8];
    char sms[4];
};

void FUN_081a7128(void *sms, char **line, int *status) __asm__("FUN_081a7128");

void SieHfp_UrcCmss(struct SieHfp *d, char **line, int *status) __asm__("FUN_0818a26c");

void SieHfp_UrcCmss(struct SieHfp *d, char **line, int *status)
{
    FUN_081a7128(d->sms, line, status);
}
