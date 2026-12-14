/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBString;
void stringInit(CHBString *s, const char *text) __asm__("FUN_08078040");
void stringFini(CHBString *s) __asm__("FUN_08077774");

extern CHBString string0835e820 __asm__("d_09cd902c");
extern const char text0835e820[] __asm__("s_09493664");

void staticInit0835e820(int initialize, int priority) __asm__("FUN_0835e820");

void staticInit0835e820(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        stringInit(&string0835e820, text0835e820);
    g = priority == k && initialize == 0;
    if (int c = g)
        stringFini(&string0835e820);
}

extern CHBString string08fdaf78 __asm__("d_09d7cbf0");
extern const char text08fdaf78[] __asm__("s_09931fe8");

void staticInit08fdaf78(int initialize, int priority) __asm__("FUN_08fdaf78");

void staticInit08fdaf78(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        stringInit(&string08fdaf78, text08fdaf78);
    g = priority == k && initialize == 0;
    if (int c = g)
        stringFini(&string08fdaf78);
}

extern CHBString string08fdb0a0 __asm__("d_09d7cbf4");
extern const char text08fdb0a0[] __asm__("s_09931fe8");

void staticInit08fdb0a0(int initialize, int priority) __asm__("FUN_08fdb0a0");

void staticInit08fdb0a0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        stringInit(&string08fdb0a0, text08fdb0a0);
    g = priority == k && initialize == 0;
    if (int c = g)
        stringFini(&string08fdb0a0);
}
