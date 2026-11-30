/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern const char s_mem_sm[] __asm__("d_0835ac44+4");
extern const char s_mem_me[] __asm__("d_0835ac44+8");
extern const char s_mem_mt[] __asm__("d_0835ac44+12");
extern const char s_mem_bm[] __asm__("d_0835ac44+16");
extern const char s_mem_ta[] __asm__("d_0835ac44+20");
extern const char s_mem_sr[] __asm__("d_0835ac44+24");

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

int GPhoneSms_MemFromName(const char *name, unsigned int *mem) __asm__("FUN_081a87b4");

int GPhoneSms_MemFromName(const char *name, unsigned int *mem)
{
    int ret = 0;

    if (name == 0 || mem == 0)
        ret = -1;
    else if (StarRec_PAL_strcmp(s_mem_sm, name) == 0)
        *mem = 0;
    else if (StarRec_PAL_strcmp(s_mem_me, name) == 0)
        *mem = 1;
    else if (StarRec_PAL_strcmp(s_mem_mt, name) == 0)
        *mem = 2;
    else if (StarRec_PAL_strcmp(s_mem_bm, name) == 0)
        *mem = 3;
    else if (StarRec_PAL_strcmp(s_mem_ta, name) == 0)
        *mem = 4;
    else if (StarRec_PAL_strcmp(s_mem_sr, name) == 0)
        *mem = 5;
    else {
        *mem = 12;
        ret = -1;
    }
    return ret;
}
