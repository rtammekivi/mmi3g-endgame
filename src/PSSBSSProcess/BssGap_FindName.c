/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern const char *bssgap_names[] __asm__("d_083b5a18");

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int BssGap_FindName(const char *s) __asm__("FUN_081b1b78");

int BssGap_FindName(const char *s)
{
    unsigned int i;

    for (i = 0; i < 12; i++)
        if (StarRec_PAL_strcmp(s, bssgap_names[i]) == 0)
            return i;
    return -1;
}
