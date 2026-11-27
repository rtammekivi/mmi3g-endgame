/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern const char s_sm[] __asm__("d_083578e6+2");
extern const char s_me[] __asm__("d_083578e6+6");
extern const char s_ld[] __asm__("d_083578e6+10");
extern const char s_dc[] __asm__("d_083578e6+14");
extern const char s_mc[] __asm__("d_083578e6+18");
extern const char s_rc[] __asm__("d_083578e6+22");

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

int Psc_StorageFromName(const char *name, unsigned int *storage) __asm__("FUN_081807f8");

int Psc_StorageFromName(const char *name, unsigned int *storage)
{
    int ret = 0;

    if (StarRec_PAL_strcmp(s_sm, name) == 0)
        *storage = 0;
    else if (StarRec_PAL_strcmp(s_me, name) == 0)
        *storage = 1;
    else if (StarRec_PAL_strcmp(s_ld, name) == 0)
        *storage = 2;
    else if (StarRec_PAL_strcmp(s_dc, name) == 0)
        *storage = 3;
    else if (StarRec_PAL_strcmp(s_mc, name) == 0)
        *storage = 4;
    else if (StarRec_PAL_strcmp(s_rc, name) == 0)
        *storage = 5;
    else {
        *storage = 12;
        ret = -1;
    }
    return ret;
}
