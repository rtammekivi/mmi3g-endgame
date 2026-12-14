/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
extern char x0905f9f0_0[] __asm__("d_09d7dff8");
extern char x0905f9f0_1[] __asm__("d_0998b304");
extern char x0905f9f0_2[] __asm__("d_09d7dfec");
extern char x0905f9f0_3[] __asm__("FUN_0905f978");
void cb08084e20(const void *, const void *) __asm__("FUN_08084e20");
void cb0807c900(const void *, const void *, const void *) __asm__("FUN_0807c900");
void cb0807c94c(const void *) __asm__("FUN_0807c94c");
void cb08084e30(const void *) __asm__("FUN_08084e30");
void staticInit0905f9f0(int initialize, int priority) __asm__("FUN_0905f9f0");

void staticInit0905f9f0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        cb08084e20(x0905f9f0_0, x0905f9f0_1);
    if (int c = g)
        cb0807c900(x0905f9f0_2, x0905f9f0_1, x0905f9f0_3);
    g = priority == k && initialize == 0;
    if (int c = g)
        cb0807c94c(x0905f9f0_2);
    if (int c = g)
        cb08084e30(x0905f9f0_0);
}

extern char x0905fd00_0[] __asm__("d_09d7e008");
extern char x0905fd00_1[] __asm__("d_0998b350");
extern char x0905fd00_2[] __asm__("d_09d7dffc");
extern char x0905fd00_3[] __asm__("FUN_0905fcc8");
void cb08084e20(const void *, const void *) __asm__("FUN_08084e20");
void cb0807c900(const void *, const void *, const void *) __asm__("FUN_0807c900");
void cb0807c94c(const void *) __asm__("FUN_0807c94c");
void cb08084e30(const void *) __asm__("FUN_08084e30");
void staticInit0905fd00(int initialize, int priority) __asm__("FUN_0905fd00");

void staticInit0905fd00(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        cb08084e20(x0905fd00_0, x0905fd00_1);
    if (int c = g)
        cb0807c900(x0905fd00_2, x0905fd00_1, x0905fd00_3);
    g = priority == k && initialize == 0;
    if (int c = g)
        cb0807c94c(x0905fd00_2);
    if (int c = g)
        cb08084e30(x0905fd00_0);
}
