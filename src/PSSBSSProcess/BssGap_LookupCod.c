/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GapCod {
    const char *name;
    const char *alias;
    int pad[2];
    unsigned short major;
    unsigned short minor;
};

extern struct GapCod bssgap_cods[24] __asm__("d_0836be10");

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

int BssGap_LookupCod(const char *name, unsigned short *major, unsigned short *minor) __asm__("FUN_081a998c");

int BssGap_LookupCod(const char *name, unsigned short *major, unsigned short *minor)
{
    int ret = 0;
    unsigned int i;
    if (name != 0) {
        for (i = 0; i < 24; i++) {
            if ((bssgap_cods[i].name != 0 && StarRec_PAL_strcmp(name, bssgap_cods[i].name) == 0) ||
                (bssgap_cods[i].alias != 0 && StarRec_PAL_strcmp(name, bssgap_cods[i].alias) == 0))
                break;
        }
        if (i < 24) {
            if (major != 0)
                *major = bssgap_cods[i].major;
            if (minor != 0)
                *minor = bssgap_cods[i].minor;
            ret = 1;
        }
    }
    return ret;
}
