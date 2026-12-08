/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
extern char x0878c264_0[] __asm__("d_09cf8ab8");
extern char x0878c264_1[] __asm__("s_095f4fbc");
extern char x0878c264_2[] __asm__("d_09cf8aac");
extern char x0878c264_3[] __asm__("s_095f5000");
extern char x0878c264_4[] __asm__("d_09cf8aa0");
extern char x0878c264_5[] __asm__("s_095f5044");
extern char x0878c264_6[] __asm__("d_09cf8a64");
extern char x0878c264_7[] __asm__("d_09cf8a84");
extern char x0878c264_8[] __asm__("FUN_0878bf20");
extern char x0878c264_9[] __asm__("s_095f5094");
extern char x0878c264_10[] __asm__("s_095f50bc");
extern char x0878c264_11[] __asm__("d_09cf8a74");
extern char x0878c264_12[] __asm__("s_095f50d4");
void cb080795a8(const void *, const void *) __asm__("FUN_080795a8");
void cb0807c028(const void *, const void *, const void *, const void *) __asm__("FUN_0807c028");
void cb0807b720(const void *, const void *, const void *, int) __asm__("FUN_0807b720");
void cb0807b794(const void *) __asm__("FUN_0807b794");
void cb0807c174(const void *) __asm__("FUN_0807c174");
void cb08079644(const void *) __asm__("FUN_08079644");
void cb0878bc60(const void *) __asm__("FUN_0878bc60");
void cb0878c23c(const void *) __asm__("FUN_0878c23c");
void staticInit0878c264(int initialize, int priority) __asm__("FUN_0878c264");

void staticInit0878c264(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        cb080795a8(x0878c264_0, x0878c264_1);
    if (int c = g)
        cb080795a8(x0878c264_2, x0878c264_3);
    if (int c = g)
        cb080795a8(x0878c264_4, x0878c264_5);
    if (int c = g)
        cb0878bc60(x0878c264_6);
    if (int c = g)
        cb0807c028(x0878c264_7, x0878c264_8, x0878c264_9, x0878c264_10);
    if (int c = g)
        cb0807b720(x0878c264_11, x0878c264_7, x0878c264_12, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        cb0807b794(x0878c264_11);
    if (int c = g)
        cb0807c174(x0878c264_7);
    if (int c = g)
        cb0878c23c(x0878c264_6);
    if (int c = g)
        cb08079644(x0878c264_4);
    g = priority == k && initialize == 0;
    if (int c = g)
        cb08079644(x0878c264_2);
    if (int c = g)
        cb08079644(x0878c264_0);
}
