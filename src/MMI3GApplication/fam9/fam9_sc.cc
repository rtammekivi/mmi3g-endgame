/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
extern char x084e0124_09cdeb20[] __asm__("d_09cdeb20");
extern const char x084e0124_0954105c[] __asm__("s_0954105c");
extern char x084e0124_09cdeb14[] __asm__("d_09cdeb14");
extern const char x084e0124_09541088[] __asm__("s_09541088");
extern char x084e0124_09cdeb10[] __asm__("d_09cdeb10");
void c084e0124_080795a8(const void *, const void *) __asm__("FUN_080795a8");
void c084e0124_08079644(const void *) __asm__("FUN_08079644");
void c084e0124_0807970c(const void *) __asm__("FUN_0807970c");
void c084e0124_08079758(const void *, const void *) __asm__("FUN_08079758");
void staticInit084e0124(int initialize, int priority) __asm__("FUN_084e0124");

void staticInit084e0124(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        c084e0124_080795a8(x084e0124_09cdeb20, x084e0124_0954105c);
    if (int c = g)
        c084e0124_080795a8(x084e0124_09cdeb14, x084e0124_09541088);
    if (int c = g)
        c084e0124_08079758(x084e0124_09cdeb10, x084e0124_09cdeb20);
    g = priority == k && initialize == 0;
    if (int c = g)
        c084e0124_0807970c(x084e0124_09cdeb10);
    if (int c = g)
        c084e0124_08079644(x084e0124_09cdeb14);
    if (int c = g)
        c084e0124_08079644(x084e0124_09cdeb20);
}

extern char x084e04f4_09cdeb34[] __asm__("d_09cdeb34");
extern const char x084e04f4_09541664[] __asm__("s_09541664");
extern char x084e04f4_09cdeb30[] __asm__("d_09cdeb30");
extern char x084e04f4_09cdeb2c[] __asm__("d_09cdeb2c");
extern const char x084e04f4_09541690[] __asm__("s_09541690");
void c084e04f4_080795a8(const void *, const void *) __asm__("FUN_080795a8");
void c084e04f4_08079644(const void *) __asm__("FUN_08079644");
void c084e04f4_0807970c(const void *) __asm__("FUN_0807970c");
void c084e04f4_08079758(const void *, const void *) __asm__("FUN_08079758");
void c084e04f4_08084e20(const void *, const void *) __asm__("FUN_08084e20");
void c084e04f4_08084e30(const void *) __asm__("FUN_08084e30");
void staticInit084e04f4(int initialize, int priority) __asm__("FUN_084e04f4");

void staticInit084e04f4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        c084e04f4_080795a8(x084e04f4_09cdeb34, x084e04f4_09541664);
    if (int c = g)
        c084e04f4_08079758(x084e04f4_09cdeb30, x084e04f4_09cdeb34);
    if (int c = g)
        c084e04f4_08084e20(x084e04f4_09cdeb2c, x084e04f4_09541690);
    g = priority == k && initialize == 0;
    if (int c = g)
        c084e04f4_08084e30(x084e04f4_09cdeb2c);
    if (int c = g)
        c084e04f4_0807970c(x084e04f4_09cdeb30);
    if (int c = g)
        c084e04f4_08079644(x084e04f4_09cdeb34);
}

