/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern const char s_mem_none[] __asm__("d_0835ac44");
extern const char s_mem_sm[] __asm__("d_0835ac44+4");
extern const char s_mem_me[] __asm__("d_0835ac44+8");
extern const char s_mem_mt[] __asm__("d_0835ac44+12");
extern const char s_mem_bm[] __asm__("d_0835ac44+16");
extern const char s_mem_ta[] __asm__("d_0835ac44+20");
extern const char s_mem_sr[] __asm__("d_0835ac44+24");

const char *GPhoneSms_MemName(unsigned int mem) __asm__("FUN_081a76e4");

const char *GPhoneSms_MemName(unsigned int mem)
{
    const char *p = s_mem_none;
    switch (mem) {
    case 0:
        p = s_mem_sm;
        break;
    case 1:
        p = s_mem_me;
        break;
    case 2:
        p = s_mem_mt;
        break;
    case 3:
        p = s_mem_bm;
        break;
    case 4:
        p = s_mem_ta;
        break;
    case 5:
        p = s_mem_sr;
        break;
    }
    return p;
}
