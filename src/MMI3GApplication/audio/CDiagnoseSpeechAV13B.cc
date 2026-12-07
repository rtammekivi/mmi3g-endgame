/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct T08608520 {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    int m_14;
    const char *m_18;
    const char *m_1c;
};

extern int init08608520 __asm__("d_09a3840c");
extern const char *name08608520 __asm__("d_09a38410");
extern const char *name208608520 __asm__("d_09a38414");
extern const char str08608520[] __asm__("s_095a4f6c");
extern const char str208608520[] __asm__("s_095a4f84");
extern T08608520 tab08608520 __asm__("d_09ce30c4");
T08608520 *f08608520() __asm__("FUN_08608520");

T08608520 *f08608520()
{
    if (!init08608520) {
        name08608520 = str08608520;
        name208608520 = str208608520;
        tab08608520.m_0 = 5;
        tab08608520.m_8 = 3;
        tab08608520.m_4 = 1;
        tab08608520.m_c = 6;
        tab08608520.m_18 = str08608520;
        tab08608520.m_1c = str208608520;
        tab08608520.m_10 = 4;
        tab08608520.m_14 = 0;
        init08608520 = 1;
    }
    return &tab08608520;
}
