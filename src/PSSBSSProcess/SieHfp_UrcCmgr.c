/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SieHfp {
    char pad0[0x9f8];
    char sms[4];
};

void FUN_081a6f0c(void *sms, char **line, int *status) __asm__("FUN_081a6f0c");

void SieHfp_UrcCmgr(struct SieHfp *d, char **line, int *status) __asm__("FUN_0818a218");

void SieHfp_UrcCmgr(struct SieHfp *d, char **line, int *status)
{
    FUN_081a6f0c(d->sms, line, status);
}
