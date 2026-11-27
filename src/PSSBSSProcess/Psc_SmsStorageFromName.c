/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern const char s_sm[] __asm__("d_083578e6+2");
extern const char s_me[] __asm__("d_083578e6+6");
extern const char s_mt[] __asm__("d_083578e6+26");
extern const char s_bm[] __asm__("d_083578e6+30");
extern const char s_ta[] __asm__("d_083578e6+34");
extern const char s_sr[] __asm__("d_083578e6+38");

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

int Psc_SmsStorageFromName(const char *name, unsigned int *storage) __asm__("FUN_08180894");

int Psc_SmsStorageFromName(const char *name, unsigned int *storage)
{
    int ret = 0;

    if (name == 0 || storage == 0)
        ret = -1;
    else if (StarRec_PAL_strcmp(s_sm, name) == 0)
        *storage = 0;
    else if (StarRec_PAL_strcmp(s_me, name) == 0)
        *storage = 1;
    else if (StarRec_PAL_strcmp(s_mt, name) == 0)
        *storage = 2;
    else if (StarRec_PAL_strcmp(s_bm, name) == 0)
        *storage = 3;
    else if (StarRec_PAL_strcmp(s_ta, name) == 0)
        *storage = 4;
    else if (StarRec_PAL_strcmp(s_sr, name) == 0)
        *storage = 5;
    else {
        *storage = 12;
        ret = -1;
    }
    return ret;
}
