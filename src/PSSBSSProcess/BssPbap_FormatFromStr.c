/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

extern const char BSS_PBAP_FORMAT_V21[] __asm__("s_08373030");
extern const char BSS_PBAP_FORMAT_V30[] __asm__("s_08373044");

int BssPbap_FormatFromStr(const char *s, unsigned char *out) __asm__("FUN_081be210");

int BssPbap_FormatFromStr(const char *s, unsigned char *out)
{
    int ok = 1;
    unsigned char fmt = 0;
    int have;

    if (s == 0)
        ok = 0;
    else if (StarRec_PAL_strcmp(s, BSS_PBAP_FORMAT_V21) == 0)
        fmt = 0;
    else if (StarRec_PAL_strcmp(s, BSS_PBAP_FORMAT_V30) == 0)
        fmt = 1;
    else
        ok = 0;
    have = out != 0;
    if (have & ok)
        *out = fmt;
    return ok;
}
