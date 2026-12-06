/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

extern const char hs_def[] __asm__("s_09550bbc");
extern const char hs_0[] __asm__("s_09550bd8");
extern const char hs_1[] __asm__("s_09550be4");
extern const char hs_2[] __asm__("s_09550bf0");
extern const char hs_3[] __asm__("s_09550bfc");
extern const char hs_4[] __asm__("s_09550c0c");
extern const char hs_m1[] __asm__("s_09550c20");

const char *hddStateName(int state) __asm__("FUN_0853059c");

const char *hddStateName(int state)
{
    switch (state) {
    case 0: return hs_0;
    case 1: return hs_1;
    case 2: return hs_2;
    case 3: return hs_3;
    case 4: return hs_4;
    case -1: return hs_m1;
    default: return hs_def;
    }
}
