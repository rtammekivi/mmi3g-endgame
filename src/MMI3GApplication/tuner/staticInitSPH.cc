/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct SphGlobal;

void sphGlobalInit(SphGlobal *g) __asm__("FUN_0907d6c0");
void sphGlobalFini(SphGlobal *g) __asm__("FUN_0907e804");

extern SphGlobal global0907f7cc __asm__("d_09d7e3e8");
void staticInit0907f7cc(int initialize, int priority) __asm__("FUN_0907f7c8");

void staticInit0907f7cc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        sphGlobalInit(&global0907f7cc);
    g = priority == k && initialize == 0;
    if (int c = g)
        sphGlobalFini(&global0907f7cc);
}
