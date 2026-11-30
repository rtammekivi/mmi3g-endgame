/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GapCod {
    const char *name;
    const char *alias;
    const char *major_name;
    const char *minor_name;
    unsigned short major;
    unsigned short minor;
};

extern struct GapCod bssgap_cods[24] __asm__("d_0836be10");
extern const char s_hex04[] __asm__("s_083650e0");

char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int StarRec_PAL_sprintf(char *d, const char *fmt, ...) __asm__("FUN_08049298");

void BssGap_CodNames(unsigned short major, char *major_name, char *minor_name) __asm__("FUN_081af1d0");

void BssGap_CodNames(unsigned short major, char *major_name, char *minor_name)
{
    unsigned int i;

    for (i = 0; i < 24; i++)
        if (bssgap_cods[i].major == major)
            break;
    if (i < 24) {
        if (major_name != 0)
            StarRec_PAL_strcpy(major_name, bssgap_cods[i].major_name);
        if (minor_name != 0)
            StarRec_PAL_strcpy(minor_name, bssgap_cods[i].minor_name);
    } else {
        if (major_name != 0)
            StarRec_PAL_sprintf(major_name, s_hex04, major);
        if (minor_name != 0)
            StarRec_PAL_sprintf(minor_name, s_hex04, major);
    }
}
