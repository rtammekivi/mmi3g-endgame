/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhoneMobileStandard {
    char pad00[0x14];
    unsigned int standard;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendMobileStandard(void *gcf, struct sPhoneMobileStandard *ms) __asm__("FUN_0813c4d0");

extern const char id_mobileStandard[] __asm__("s_08323c2c");
extern const char ms_undefined[] __asm__("s_08324e04");
extern const char ms_gsm[] __asm__("s_08326c24");
extern const char ms_cdma[] __asm__("s_08326c40");

int sPhone_AppendMobileStandard(void *gcf, struct sPhoneMobileStandard *ms)
{
    int err = 0;
    const char *s = 0;

    if (gcf == 0)
        err = 2;
    else if (ms == 0)
        err = 2;
    else {
        switch (ms->standard) {
        case 0: s = ms_undefined; break;
        case 1: s = ms_gsm; break;
        case 2: s = ms_cdma; break;
        }
        if (GCFStruct_AppendIdentFV(gcf, id_mobileStandard, s) != 0)
            err = 1;
    }
    return err;
}
