/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SieHfp {
    char pad0[0x9f8];
    char sms[4];
};

void FUN_081a885c(void *sms, char **line, int *status) __asm__("FUN_081a885c");

void SieHfp_UrcCpms(struct SieHfp *d, char **line, int *status) __asm__("FUN_0818a2c0");

void SieHfp_UrcCpms(struct SieHfp *d, char **line, int *status)
{
    FUN_081a885c(d->sms, line, status);
}
