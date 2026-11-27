/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

extern const char ps_def[] __asm__("s_09600298");
extern const char ps_0[] __asm__("s_096002a8");
extern const char ps_1[] __asm__("s_096002b0");
extern const char ps_2[] __asm__("s_096002c0");
extern const char ps_3[] __asm__("s_096002d4");
extern const char ps_4[] __asm__("s_096002dc");
extern const char ps_5[] __asm__("s_096002e4");
extern const char ps_6[] __asm__("s_096002ec");
extern const char ps_7[] __asm__("s_096002f8");
extern const char ps_8[] __asm__("s_09600304");
extern const char ps_9[] __asm__("s_09600310");
extern const char ps_10[] __asm__("s_0960031c");
extern const char ps_11[] __asm__("s_0960032c");
extern const char ps_12[] __asm__("s_09600340");

const char *playbackStateName(int state) __asm__("FUN_0879e3fc");

const char *playbackStateName(int state)
{
    switch (state) {
    case 0: return ps_0;
    case 1: return ps_1;
    case 2: return ps_2;
    case 3: return ps_3;
    case 4: return ps_4;
    case 5: return ps_5;
    case 6: return ps_6;
    case 7: return ps_7;
    case 8: return ps_8;
    case 9: return ps_9;
    case 10: return ps_10;
    case 11: return ps_11;
    case 12: return ps_12;
    default: return ps_def;
    }
}

extern const char sm_def[] __asm__("s_0960034c");
extern const char sm_0[] __asm__("s_0960035c");
extern const char sm_1[] __asm__("s_09600368");
extern const char sm_2[] __asm__("s_09600374");
extern const char sm_3[] __asm__("s_09600380");
extern const char sm_4[] __asm__("s_0960038c");

const char *skipModeName(const int &mode) __asm__("FUN_0879e4ac");

const char *skipModeName(const int &mode)
{
    switch (mode) {
    case 0: return sm_0;
    case 1: return sm_1;
    case 2: return sm_2;
    case 3: return sm_3;
    case 4: return sm_4;
    default: return sm_def;
    }
}
