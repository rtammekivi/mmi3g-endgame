/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CEvTime;

void evTimeInit(CEvTime *t, int a, int b) __asm__("FUN_08084d62");
void evTimeFini(CEvTime *t) __asm__("FUN_08084da2");

extern CEvTime time080ec30c __asm__("d_09a6ca34");
void staticInit080ec30c(int initialize, int priority) __asm__("FUN_080ec308");

void staticInit080ec30c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time080ec30c, 4, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time080ec30c);
}

extern CEvTime time080ee420 __asm__("d_09a6ca80");
void staticInit080ee420(int initialize, int priority) __asm__("FUN_080ee41c");

void staticInit080ee420(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time080ee420, 3, 6);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time080ee420);
}

extern CEvTime time080efe28 __asm__("d_09a6caa8");
void staticInit080efe28(int initialize, int priority) __asm__("FUN_080efe24");

void staticInit080efe28(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time080efe28, 6, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time080efe28);
}

extern CEvTime time080f0728 __asm__("d_09a6caae");
void staticInit080f0728(int initialize, int priority) __asm__("FUN_080f0724");

void staticInit080f0728(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time080f0728, 6, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time080f0728);
}

extern CEvTime time080f2a10 __asm__("d_09a6caf8");
void staticInit080f2a10(int initialize, int priority) __asm__("FUN_080f2a0c");

void staticInit080f2a10(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time080f2a10, 2, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time080f2a10);
}

extern CEvTime time080f323c __asm__("d_09a6cafe");
void staticInit080f323c(int initialize, int priority) __asm__("FUN_080f3238");

void staticInit080f323c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time080f323c, 2, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time080f323c);
}

extern CEvTime time0810e4e8 __asm__("d_09a6cbcc");
void staticInit0810e4e8(int initialize, int priority) __asm__("FUN_0810e4e4");

void staticInit0810e4e8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0810e4e8, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0810e4e8);
}

extern CEvTime time08168cbc __asm__("d_09a6dcc8");
void staticInit08168cbc(int initialize, int priority) __asm__("FUN_08168cb8");

void staticInit08168cbc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08168cbc, 18, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08168cbc);
}

extern CEvTime time081b31a0 __asm__("d_09a75dc0");
void staticInit081b31a0(int initialize, int priority) __asm__("FUN_081b319c");

void staticInit081b31a0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time081b31a0, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time081b31a0);
}

extern CEvTime time081cd130 __asm__("d_09a760b0");
void staticInit081cd130(int initialize, int priority) __asm__("FUN_081cd12c");

void staticInit081cd130(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time081cd130, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time081cd130);
}

extern CEvTime time081ced4c __asm__("d_09a760fc");
void staticInit081ced4c(int initialize, int priority) __asm__("FUN_081ced48");

void staticInit081ced4c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time081ced4c, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time081ced4c);
}

extern CEvTime time081d16e0 __asm__("d_09a76148");
void staticInit081d16e0(int initialize, int priority) __asm__("FUN_081d16dc");

void staticInit081d16e0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time081d16e0, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time081d16e0);
}

extern CEvTime time081d4264 __asm__("d_09a76194");
void staticInit081d4264(int initialize, int priority) __asm__("FUN_081d4260");

void staticInit081d4264(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time081d4264, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time081d4264);
}

extern CEvTime time081d6be8 __asm__("d_09a761e0");
void staticInit081d6be8(int initialize, int priority) __asm__("FUN_081d6be4");

void staticInit081d6be8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time081d6be8, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time081d6be8);
}

extern CEvTime time081d8f14 __asm__("d_09a7622c");
void staticInit081d8f14(int initialize, int priority) __asm__("FUN_081d8f10");

void staticInit081d8f14(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time081d8f14, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time081d8f14);
}

extern CEvTime time081dac34 __asm__("d_09a76278");
void staticInit081dac34(int initialize, int priority) __asm__("FUN_081dac30");

void staticInit081dac34(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time081dac34, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time081dac34);
}

extern CEvTime time081dc2bc __asm__("d_09a762c4");
void staticInit081dc2bc(int initialize, int priority) __asm__("FUN_081dc2b8");

void staticInit081dc2bc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time081dc2bc, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time081dc2bc);
}

extern CEvTime time081dd728 __asm__("d_09a76310");
void staticInit081dd728(int initialize, int priority) __asm__("FUN_081dd724");

void staticInit081dd728(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time081dd728, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time081dd728);
}

extern CEvTime time081dfeb0 __asm__("d_09a7635c");
void staticInit081dfeb0(int initialize, int priority) __asm__("FUN_081dfeac");

void staticInit081dfeb0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time081dfeb0, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time081dfeb0);
}

extern CEvTime time0839526c __asm__("d_09cd9734");
void staticInit0839526c(int initialize, int priority) __asm__("FUN_08395268");

void staticInit0839526c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0839526c, 2, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0839526c);
}

extern CEvTime time08396624 __asm__("d_09cd973a");
void staticInit08396624(int initialize, int priority) __asm__("FUN_08396620");

void staticInit08396624(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08396624, 2, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08396624);
}

extern CEvTime time08449fe4 __asm__("d_09cdc378");
void staticInit08449fe4(int initialize, int priority) __asm__("FUN_08449fe0");

void staticInit08449fe4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08449fe4, 2, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08449fe4);
}

extern CEvTime time0844a854 __asm__("d_09cdc37e");
void staticInit0844a854(int initialize, int priority) __asm__("FUN_0844a850");

void staticInit0844a854(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0844a854, 2, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0844a854);
}

extern CEvTime time0844cb30 __asm__("d_09cdc3c8");
void staticInit0844cb30(int initialize, int priority) __asm__("FUN_0844cb2c");

void staticInit0844cb30(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0844cb30, 2, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0844cb30);
}

extern CEvTime time0844d408 __asm__("d_09cdc3ce");
void staticInit0844d408(int initialize, int priority) __asm__("FUN_0844d404");

void staticInit0844d408(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0844d408, 2, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0844d408);
}

extern CEvTime time084510d8 __asm__("d_09cdc468");
void staticInit084510d8(int initialize, int priority) __asm__("FUN_084510d4");

void staticInit084510d8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time084510d8, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time084510d8);
}

extern CEvTime time08451998 __asm__("d_09cdc46e");
void staticInit08451998(int initialize, int priority) __asm__("FUN_08451994");

void staticInit08451998(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08451998, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08451998);
}

extern CEvTime time08452bd4 __asm__("d_09cdc4b8");
void staticInit08452bd4(int initialize, int priority) __asm__("FUN_08452bd0");

void staticInit08452bd4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08452bd4, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08452bd4);
}

extern CEvTime time08452f84 __asm__("d_09cdc4be");
void staticInit08452f84(int initialize, int priority) __asm__("FUN_08452f80");

void staticInit08452f84(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08452f84, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08452f84);
}

extern CEvTime time08468714 __asm__("d_09cdc748");
void staticInit08468714(int initialize, int priority) __asm__("FUN_08468710");

void staticInit08468714(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08468714, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08468714);
}

extern CEvTime time08468cd8 __asm__("d_09cdc74e");
void staticInit08468cd8(int initialize, int priority) __asm__("FUN_08468cd4");

void staticInit08468cd8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08468cd8, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08468cd8);
}

extern CEvTime time0847c33c __asm__("d_09cdc8fc");
void staticInit0847c33c(int initialize, int priority) __asm__("FUN_0847c338");

void staticInit0847c33c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0847c33c, 2, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0847c33c);
}

extern CEvTime time0847db68 __asm__("d_09cdc948");
void staticInit0847db68(int initialize, int priority) __asm__("FUN_0847db64");

void staticInit0847db68(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0847db68, 3, 6);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0847db68);
}

extern CEvTime time0847e79c __asm__("d_09cdc94e");
void staticInit0847e79c(int initialize, int priority) __asm__("FUN_0847e798");

void staticInit0847e79c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0847e79c, 3, 6);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0847e79c);
}

extern CEvTime time0848cf14 __asm__("d_09cdcff4");
void staticInit0848cf14(int initialize, int priority) __asm__("FUN_0848cf10");

void staticInit0848cf14(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0848cf14, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0848cf14);
}

extern CEvTime time084c86cc __asm__("d_09cde97c");
void staticInit084c86cc(int initialize, int priority) __asm__("FUN_084c86c8");

void staticInit084c86cc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time084c86cc, 2, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time084c86cc);
}

extern CEvTime time084c97f8 __asm__("d_09cde982");
void staticInit084c97f8(int initialize, int priority) __asm__("FUN_084c97f4");

void staticInit084c97f8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time084c97f8, 2, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time084c97f8);
}

extern CEvTime time084cca74 __asm__("d_09cde9f4");
void staticInit084cca74(int initialize, int priority) __asm__("FUN_084cca70");

void staticInit084cca74(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time084cca74, 2, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time084cca74);
}

extern CEvTime time084cea48 __asm__("d_09cdea1c");
void staticInit084cea48(int initialize, int priority) __asm__("FUN_084cea44");

void staticInit084cea48(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time084cea48, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time084cea48);
}

extern CEvTime time084cf61c __asm__("d_09cdea22");
void staticInit084cf61c(int initialize, int priority) __asm__("FUN_084cf618");

void staticInit084cf61c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time084cf61c, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time084cf61c);
}

extern CEvTime time084d228c __asm__("d_09cdea6c");
void staticInit084d228c(int initialize, int priority) __asm__("FUN_084d2288");

void staticInit084d228c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time084d228c, 2, 5);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time084d228c);
}

extern CEvTime time084d77d0 __asm__("d_09cdea94");
void staticInit084d77d0(int initialize, int priority) __asm__("FUN_084d77cc");

void staticInit084d77d0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time084d77d0, 2, 9);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time084d77d0);
}

extern CEvTime time084d919c __asm__("d_09cdea9a");
void staticInit084d919c(int initialize, int priority) __asm__("FUN_084d9198");

void staticInit084d919c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time084d919c, 2, 9);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time084d919c);
}

extern CEvTime time085247c8 __asm__("d_09cdf5fc");
void staticInit085247c8(int initialize, int priority) __asm__("FUN_085247c4");

void staticInit085247c8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time085247c8, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time085247c8);
}

extern CEvTime time08524ce0 __asm__("d_09cdf602");
void staticInit08524ce0(int initialize, int priority) __asm__("FUN_08524cdc");

void staticInit08524ce0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08524ce0, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08524ce0);
}

extern CEvTime time08526680 __asm__("d_09cdf64c");
void staticInit08526680(int initialize, int priority) __asm__("FUN_0852667c");

void staticInit08526680(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08526680, 3, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08526680);
}

extern CEvTime time0852773c __asm__("d_09cdf674");
void staticInit0852773c(int initialize, int priority) __asm__("FUN_08527738");

void staticInit0852773c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0852773c, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0852773c);
}

extern CEvTime time08527d74 __asm__("d_09cdf67a");
void staticInit08527d74(int initialize, int priority) __asm__("FUN_08527d70");

void staticInit08527d74(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08527d74, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08527d74);
}

extern CEvTime time08529494 __asm__("d_09cdf6c4");
void staticInit08529494(int initialize, int priority) __asm__("FUN_08529490");

void staticInit08529494(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08529494, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08529494);
}

extern CEvTime time08529c34 __asm__("d_09cdf6ca");
void staticInit08529c34(int initialize, int priority) __asm__("FUN_08529c30");

void staticInit08529c34(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08529c34, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08529c34);
}

extern CEvTime time085f2994 __asm__("d_09ce2800");
void staticInit085f2994(int initialize, int priority) __asm__("FUN_085f2990");

void staticInit085f2994(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time085f2994, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time085f2994);
}

extern CEvTime time085f34d0 __asm__("d_09ce2828");
void staticInit085f34d0(int initialize, int priority) __asm__("FUN_085f34cc");

void staticInit085f34d0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time085f34d0, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time085f34d0);
}

extern CEvTime time085f3b00 __asm__("d_09ce282e");
void staticInit085f3b00(int initialize, int priority) __asm__("FUN_085f3afc");

void staticInit085f3b00(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time085f3b00, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time085f3b00);
}

extern CEvTime time085f5358 __asm__("d_09ce2878");
void staticInit085f5358(int initialize, int priority) __asm__("FUN_085f5354");

void staticInit085f5358(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time085f5358, 7, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time085f5358);
}

extern CEvTime time085f608c __asm__("d_09ce287e");
void staticInit085f608c(int initialize, int priority) __asm__("FUN_085f6088");

void staticInit085f608c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time085f608c, 7, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time085f608c);
}

extern CEvTime time085fa1a8 __asm__("d_09ce28f0");
void staticInit085fa1a8(int initialize, int priority) __asm__("FUN_085fa1a4");

void staticInit085fa1a8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time085fa1a8, 2, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time085fa1a8);
}

extern CEvTime time08608b68 __asm__("d_09ce30bc");
void staticInit08608b68(int initialize, int priority) __asm__("FUN_08608b64");

void staticInit08608b68(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08608b68, 0, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08608b68);
}

extern CEvTime time086bf444 __asm__("d_09ce515c");
void staticInit086bf444(int initialize, int priority) __asm__("FUN_086bf440");

void staticInit086bf444(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time086bf444, 0, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time086bf444);
}

extern CEvTime time086bfad4 __asm__("d_09ce5162");
void staticInit086bfad4(int initialize, int priority) __asm__("FUN_086bfad0");

void staticInit086bfad4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time086bfad4, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time086bfad4);
}

extern CEvTime time086bfe94 __asm__("d_09ce5168");
void staticInit086bfe94(int initialize, int priority) __asm__("FUN_086bfe90");

void staticInit086bfe94(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time086bfe94, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time086bfe94);
}

extern CEvTime time086c2ba0 __asm__("d_09ce51b4");
void staticInit086c2ba0(int initialize, int priority) __asm__("FUN_086c2b9c");

void staticInit086c2ba0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time086c2ba0, 0, 10);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time086c2ba0);
}

extern CEvTime time086c3b74 __asm__("d_09ce51ba");
void staticInit086c3b74(int initialize, int priority) __asm__("FUN_086c3b70");

void staticInit086c3b74(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time086c3b74, 0, 10);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time086c3b74);
}

extern CEvTime time0870380c __asm__("d_09cf620c");
void staticInit0870380c(int initialize, int priority) __asm__("FUN_08703808");

void staticInit0870380c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0870380c, 2, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0870380c);
}

extern CEvTime time087058b0 __asm__("d_09cf62d4");
void staticInit087058b0(int initialize, int priority) __asm__("FUN_087058ac");

void staticInit087058b0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time087058b0, 3, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time087058b0);
}

extern CEvTime time08705dd8 __asm__("d_09cf62da");
void staticInit08705dd8(int initialize, int priority) __asm__("FUN_08705dd4");

void staticInit08705dd8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08705dd8, 3, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08705dd8);
}

extern CEvTime time08706d1c __asm__("d_09cf6324");
void staticInit08706d1c(int initialize, int priority) __asm__("FUN_08706d18");

void staticInit08706d1c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08706d1c, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08706d1c);
}

extern CEvTime time08708078 __asm__("d_09cf6370");
void staticInit08708078(int initialize, int priority) __asm__("FUN_08708074");

void staticInit08708078(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08708078, 2, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08708078);
}

extern CEvTime time08708630 __asm__("d_09cf6376");
void staticInit08708630(int initialize, int priority) __asm__("FUN_0870862c");

void staticInit08708630(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08708630, 2, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08708630);
}

extern CEvTime time08710f94 __asm__("d_09cf63c0");
void staticInit08710f94(int initialize, int priority) __asm__("FUN_08710f90");

void staticInit08710f94(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08710f94, 72, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08710f94);
}

extern CEvTime time0871449c __asm__("d_09cf63c6");
void staticInit0871449c(int initialize, int priority) __asm__("FUN_08714498");

void staticInit0871449c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0871449c, 72, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0871449c);
}

extern CEvTime time0871a1c4 __asm__("d_09cf6410");
void staticInit0871a1c4(int initialize, int priority) __asm__("FUN_0871a1c0");

void staticInit0871a1c4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0871a1c4, 10, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0871a1c4);
}

extern CEvTime time0871c3ec __asm__("d_09cf645c");
void staticInit0871c3ec(int initialize, int priority) __asm__("FUN_0871c3e8");

void staticInit0871c3ec(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0871c3ec, 2, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0871c3ec);
}

extern CEvTime time0872b9b4 __asm__("d_09cf65e4");
void staticInit0872b9b4(int initialize, int priority) __asm__("FUN_0872b9b0");

void staticInit0872b9b4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0872b9b4, 2, 7);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0872b9b4);
}

extern CEvTime time0872ce4c __asm__("d_09cf65ea");
void staticInit0872ce4c(int initialize, int priority) __asm__("FUN_0872ce48");

void staticInit0872ce4c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0872ce4c, 2, 7);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0872ce4c);
}

extern CEvTime time0872f3f0 __asm__("d_09cf6634");
void staticInit0872f3f0(int initialize, int priority) __asm__("FUN_0872f3ec");

void staticInit0872f3f0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0872f3f0, 3, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0872f3f0);
}

extern CEvTime time08733bf0 __asm__("d_09cf665c");
void staticInit08733bf0(int initialize, int priority) __asm__("FUN_08733bec");

void staticInit08733bf0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08733bf0, 10, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08733bf0);
}

extern CEvTime time087384fc __asm__("d_09cf66a8");
void staticInit087384fc(int initialize, int priority) __asm__("FUN_087384f8");

void staticInit087384fc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time087384fc, 4, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time087384fc);
}

extern CEvTime time08768e64 __asm__("d_09cf76a0");
void staticInit08768e64(int initialize, int priority) __asm__("FUN_08768e60");

void staticInit08768e64(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08768e64, 3, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08768e64);
}

extern CEvTime time0876b59c __asm__("d_09cf76ec");
void staticInit0876b59c(int initialize, int priority) __asm__("FUN_0876b598");

void staticInit0876b59c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0876b59c, 4, 10);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0876b59c);
}

extern CEvTime time0876c0d4 __asm__("d_09cf76f2");
void staticInit0876c0d4(int initialize, int priority) __asm__("FUN_0876c0d0");

void staticInit0876c0d4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0876c0d4, 4, 10);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0876c0d4);
}

extern CEvTime time08d231f4 __asm__("d_09d0d04c");
void staticInit08d231f4(int initialize, int priority) __asm__("FUN_08d231f0");

void staticInit08d231f4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08d231f4, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08d231f4);
}

extern CEvTime time08d24544 __asm__("d_09d0d098");
void staticInit08d24544(int initialize, int priority) __asm__("FUN_08d24540");

void staticInit08d24544(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08d24544, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08d24544);
}

extern CEvTime time08d24d5c __asm__("d_09d0d09e");
void staticInit08d24d5c(int initialize, int priority) __asm__("FUN_08d24d58");

void staticInit08d24d5c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08d24d5c, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08d24d5c);
}

extern CEvTime time08d261e8 __asm__("d_09d0d0e8");
void staticInit08d261e8(int initialize, int priority) __asm__("FUN_08d261e4");

void staticInit08d261e8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08d261e8, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08d261e8);
}

extern CEvTime time08d274bc __asm__("d_09d0d134");
void staticInit08d274bc(int initialize, int priority) __asm__("FUN_08d274b8");

void staticInit08d274bc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08d274bc, 0, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08d274bc);
}

extern CEvTime time08d5ea3c __asm__("d_09d0f474");
void staticInit08d5ea3c(int initialize, int priority) __asm__("FUN_08d5ea38");

void staticInit08d5ea3c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08d5ea3c, 4, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08d5ea3c);
}

extern CEvTime time08d5f84c __asm__("d_09d0f47a");
void staticInit08d5f84c(int initialize, int priority) __asm__("FUN_08d5f848");

void staticInit08d5f84c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08d5f84c, 3, 6);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08d5f84c);
}

extern CEvTime time08da4f50 __asm__("d_09d0f908");
void staticInit08da4f50(int initialize, int priority) __asm__("FUN_08da4f4c");

void staticInit08da4f50(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08da4f50, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08da4f50);
}

extern CEvTime time08dcc1a4 __asm__("d_09d0fa78");
void staticInit08dcc1a4(int initialize, int priority) __asm__("FUN_08dcc1a0");

void staticInit08dcc1a4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08dcc1a4, 18, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08dcc1a4);
}

extern CEvTime time08dcfa8c __asm__("d_09d0faf8");
void staticInit08dcfa8c(int initialize, int priority) __asm__("FUN_08dcfa88");

void staticInit08dcfa8c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08dcfa8c, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08dcfa8c);
}

extern CEvTime time08dd0808 __asm__("d_09d0fafe");
void staticInit08dd0808(int initialize, int priority) __asm__("FUN_08dd0804");

void staticInit08dd0808(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08dd0808, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08dd0808);
}

extern CEvTime time08df2640 __asm__("d_09d102f0");
void staticInit08df2640(int initialize, int priority) __asm__("FUN_08df263c");

void staticInit08df2640(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08df2640, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08df2640);
}

extern CEvTime time08e45090 __asm__("d_09d111cc");
void staticInit08e45090(int initialize, int priority) __asm__("FUN_08e4508c");

void staticInit08e45090(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08e45090, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08e45090);
}

extern CEvTime time08e45590 __asm__("d_09d111d2");
void staticInit08e45590(int initialize, int priority) __asm__("FUN_08e4558c");

void staticInit08e45590(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08e45590, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08e45590);
}

extern CEvTime time08e4ab8c __asm__("d_09d11280");
void staticInit08e4ab8c(int initialize, int priority) __asm__("FUN_08e4ab88");

void staticInit08e4ab8c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08e4ab8c, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08e4ab8c);
}

extern CEvTime time08e4bab8 __asm__("d_09d112ac");
void staticInit08e4bab8(int initialize, int priority) __asm__("FUN_08e4bab4");

void staticInit08e4bab8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08e4bab8, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08e4bab8);
}

extern CEvTime time08e4c218 __asm__("d_09d112b2");
void staticInit08e4c218(int initialize, int priority) __asm__("FUN_08e4c214");

void staticInit08e4c218(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08e4c218, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08e4c218);
}

extern CEvTime time08e4d510 __asm__("d_09d112fc");
void staticInit08e4d510(int initialize, int priority) __asm__("FUN_08e4d50c");

void staticInit08e4d510(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08e4d510, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08e4d510);
}

extern CEvTime time08e4da4c __asm__("d_09d11302");
void staticInit08e4da4c(int initialize, int priority) __asm__("FUN_08e4da48");

void staticInit08e4da4c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08e4da4c, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08e4da4c);
}

extern CEvTime time08e4fac0 __asm__("d_09d1134c");
void staticInit08e4fac0(int initialize, int priority) __asm__("FUN_08e4fabc");

void staticInit08e4fac0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08e4fac0, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08e4fac0);
}

extern CEvTime time08e5087c __asm__("d_09d11352");
void staticInit08e5087c(int initialize, int priority) __asm__("FUN_08e50878");

void staticInit08e5087c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08e5087c, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08e5087c);
}

extern CEvTime time08e524e0 __asm__("d_09d11358");
void staticInit08e524e0(int initialize, int priority) __asm__("FUN_08e524dc");

void staticInit08e524e0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08e524e0, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08e524e0);
}

extern CEvTime time08e53ce8 __asm__("d_09d1135e");
void staticInit08e53ce8(int initialize, int priority) __asm__("FUN_08e53ce4");

void staticInit08e53ce8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08e53ce8, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08e53ce8);
}

extern CEvTime time08e54d84 __asm__("d_09d11364");
void staticInit08e54d84(int initialize, int priority) __asm__("FUN_08e54d80");

void staticInit08e54d84(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08e54d84, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08e54d84);
}

extern CEvTime time08e55ff4 __asm__("d_09d1136a");
void staticInit08e55ff4(int initialize, int priority) __asm__("FUN_08e55ff0");

void staticInit08e55ff4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08e55ff4, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08e55ff4);
}

extern CEvTime time08e566f0 __asm__("d_09d11370");
void staticInit08e566f0(int initialize, int priority) __asm__("FUN_08e566ec");

void staticInit08e566f0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08e566f0, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08e566f0);
}

extern CEvTime time08e57014 __asm__("d_09d11376");
void staticInit08e57014(int initialize, int priority) __asm__("FUN_08e57010");

void staticInit08e57014(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08e57014, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08e57014);
}

extern CEvTime time08e57908 __asm__("d_09d1137c");
void staticInit08e57908(int initialize, int priority) __asm__("FUN_08e57904");

void staticInit08e57908(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08e57908, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08e57908);
}

extern CEvTime time08e59460 __asm__("d_09d11382");
void staticInit08e59460(int initialize, int priority) __asm__("FUN_08e5945c");

void staticInit08e59460(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08e59460, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08e59460);
}

extern CEvTime time08f63efc __asm__("d_09d76970");
void staticInit08f63efc(int initialize, int priority) __asm__("FUN_08f63ef8");

void staticInit08f63efc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08f63efc, 4, 9);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08f63efc);
}

extern CEvTime time08f64df4 __asm__("d_09d76976");
void staticInit08f64df4(int initialize, int priority) __asm__("FUN_08f64df0");

void staticInit08f64df4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08f64df4, 4, 9);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08f64df4);
}

extern CEvTime time08f6a0ec __asm__("d_09d769c0");
void staticInit08f6a0ec(int initialize, int priority) __asm__("FUN_08f6a0e8");

void staticInit08f6a0ec(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08f6a0ec, 12, 8);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08f6a0ec);
}

extern CEvTime time08f6ad28 __asm__("d_09d769c6");
void staticInit08f6ad28(int initialize, int priority) __asm__("FUN_08f6ad24");

void staticInit08f6ad28(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08f6ad28, 12, 8);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08f6ad28);
}

extern CEvTime time08fbb43c __asm__("d_09d78300");
void staticInit08fbb43c(int initialize, int priority) __asm__("FUN_08fbb438");

void staticInit08fbb43c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08fbb43c, 2, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08fbb43c);
}

extern CEvTime time08fd2634 __asm__("d_09d78e58");
void staticInit08fd2634(int initialize, int priority) __asm__("FUN_08fd2630");

void staticInit08fd2634(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08fd2634, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08fd2634);
}

extern CEvTime time08fde574 __asm__("d_09d7cc24");
void staticInit08fde574(int initialize, int priority) __asm__("FUN_08fde570");

void staticInit08fde574(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08fde574, 2, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08fde574);
}

extern CEvTime time08fe088c __asm__("d_09d7cc50");
void staticInit08fe088c(int initialize, int priority) __asm__("FUN_08fe0888");

void staticInit08fe088c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time08fe088c, 2, 5);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time08fe088c);
}

extern CEvTime time0902a35c __asm__("d_09d7d6e8");
void staticInit0902a35c(int initialize, int priority) __asm__("FUN_0902a358");

void staticInit0902a35c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0902a35c, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0902a35c);
}

extern CEvTime time0902a92c __asm__("d_09d7d6ee");
void staticInit0902a92c(int initialize, int priority) __asm__("FUN_0902a928");

void staticInit0902a92c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0902a92c, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0902a92c);
}

extern CEvTime time0902c4d4 __asm__("d_09d7d738");
void staticInit0902c4d4(int initialize, int priority) __asm__("FUN_0902c4d0");

void staticInit0902c4d4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0902c4d4, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0902c4d4);
}

extern CEvTime time0902cca4 __asm__("d_09d7d73e");
void staticInit0902cca4(int initialize, int priority) __asm__("FUN_0902cca0");

void staticInit0902cca4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0902cca4, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0902cca4);
}

extern CEvTime time0902ddd0 __asm__("d_09d7d788");
void staticInit0902ddd0(int initialize, int priority) __asm__("FUN_0902ddcc");

void staticInit0902ddd0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0902ddd0, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0902ddd0);
}

extern CEvTime time0902e1cc __asm__("d_09d7d78e");
void staticInit0902e1cc(int initialize, int priority) __asm__("FUN_0902e1c8");

void staticInit0902e1cc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0902e1cc, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0902e1cc);
}

extern CEvTime time0902ee9c __asm__("d_09d7d7d8");
void staticInit0902ee9c(int initialize, int priority) __asm__("FUN_0902ee98");

void staticInit0902ee9c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0902ee9c, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0902ee9c);
}

extern CEvTime time0902f294 __asm__("d_09d7d7de");
void staticInit0902f294(int initialize, int priority) __asm__("FUN_0902f290");

void staticInit0902f294(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0902f294, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0902f294);
}

extern CEvTime time09030ca0 __asm__("d_09d7d828");
void staticInit09030ca0(int initialize, int priority) __asm__("FUN_09030c9c");

void staticInit09030ca0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09030ca0, 3, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09030ca0);
}

extern CEvTime time09064f28 __asm__("d_09d7e05c");
void staticInit09064f28(int initialize, int priority) __asm__("FUN_09064f24");

void staticInit09064f28(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09064f28, 18, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09064f28);
}

extern CEvTime time09066788 __asm__("d_09d7e062");
void staticInit09066788(int initialize, int priority) __asm__("FUN_09066784");

void staticInit09066788(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09066788, 18, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09066788);
}

extern CEvTime time09069228 __asm__("d_09d7e0ac");
void staticInit09069228(int initialize, int priority) __asm__("FUN_09069224");

void staticInit09069228(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09069228, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09069228);
}

extern CEvTime time090697bc __asm__("d_09d7e0b2");
void staticInit090697bc(int initialize, int priority) __asm__("FUN_090697b8");

void staticInit090697bc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time090697bc, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time090697bc);
}

extern CEvTime time0906b3f0 __asm__("d_09d7e0fc");
void staticInit0906b3f0(int initialize, int priority) __asm__("FUN_0906b3ec");

void staticInit0906b3f0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0906b3f0, 9, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0906b3f0);
}

extern CEvTime time0906bd70 __asm__("d_09d7e102");
void staticInit0906bd70(int initialize, int priority) __asm__("FUN_0906bd6c");

void staticInit0906bd70(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0906bd70, 9, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0906bd70);
}

extern CEvTime time0906ed64 __asm__("d_09d7e19c");
void staticInit0906ed64(int initialize, int priority) __asm__("FUN_0906ed60");

void staticInit0906ed64(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0906ed64, 6, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0906ed64);
}

extern CEvTime time0906f384 __asm__("d_09d7e1a2");
void staticInit0906f384(int initialize, int priority) __asm__("FUN_0906f380");

void staticInit0906f384(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0906f384, 6, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0906f384);
}

extern CEvTime time0907fc70 __asm__("d_09d7e3ec");
void staticInit0907fc70(int initialize, int priority) __asm__("FUN_0907fc6c");

void staticInit0907fc70(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0907fc70, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0907fc70);
}

extern CEvTime time09080ee0 __asm__("d_09d7e440");
void staticInit09080ee0(int initialize, int priority) __asm__("FUN_09080edc");

void staticInit09080ee0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09080ee0, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09080ee0);
}

extern CEvTime time09082ba0 __asm__("d_09d7e498");
void staticInit09082ba0(int initialize, int priority) __asm__("FUN_09082b9c");

void staticInit09082ba0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09082ba0, 2, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09082ba0);
}

extern CEvTime time09084e94 __asm__("d_09d7e4c4");
void staticInit09084e94(int initialize, int priority) __asm__("FUN_09084e90");

void staticInit09084e94(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09084e94, 0, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09084e94);
}

extern CEvTime time0908583c __asm__("d_09d7e4ca");
void staticInit0908583c(int initialize, int priority) __asm__("FUN_09085838");

void staticInit0908583c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0908583c, 0, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0908583c);
}

extern CEvTime time09087818 __asm__("d_09d7e514");
void staticInit09087818(int initialize, int priority) __asm__("FUN_09087814");

void staticInit09087818(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09087818, 0, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09087818);
}

extern CEvTime time09087e00 __asm__("d_09d7e51a");
void staticInit09087e00(int initialize, int priority) __asm__("FUN_09087dfc");

void staticInit09087e00(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09087e00, 0, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09087e00);
}

extern CEvTime time09089de8 __asm__("d_09d7e5b0");
void staticInit09089de8(int initialize, int priority) __asm__("FUN_09089de4");

void staticInit09089de8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09089de8, 2, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09089de8);
}

extern CEvTime time091227f4 __asm__("d_09d80224");
void staticInit091227f4(int initialize, int priority) __asm__("FUN_091227f0");

void staticInit091227f4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091227f4, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091227f4);
}

extern CEvTime time091256fc __asm__("d_09d8022a");
void staticInit091256fc(int initialize, int priority) __asm__("FUN_091256f8");

void staticInit091256fc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091256fc, 10, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091256fc);
}

extern CEvTime time09126bcc __asm__("d_09d80230");
void staticInit09126bcc(int initialize, int priority) __asm__("FUN_09126bc8");

void staticInit09126bcc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09126bcc, 10, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09126bcc);
}

extern CEvTime time0912bb3c __asm__("d_09d802cc");
void staticInit0912bb3c(int initialize, int priority) __asm__("FUN_0912bb38");

void staticInit0912bb3c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0912bb3c, 8, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0912bb3c);
}

extern CEvTime time0912c62c __asm__("d_09d802d2");
void staticInit0912c62c(int initialize, int priority) __asm__("FUN_0912c628");

void staticInit0912c62c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0912c62c, 8, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0912c62c);
}

extern CEvTime time0912f2e0 __asm__("d_09d8031c");
void staticInit0912f2e0(int initialize, int priority) __asm__("FUN_0912f2dc");

void staticInit0912f2e0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0912f2e0, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0912f2e0);
}

extern CEvTime time0912fe48 __asm__("d_09d80322");
void staticInit0912fe48(int initialize, int priority) __asm__("FUN_0912fe44");

void staticInit0912fe48(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0912fe48, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0912fe48);
}

extern CEvTime time09131c68 __asm__("d_09d8036c");
void staticInit09131c68(int initialize, int priority) __asm__("FUN_09131c64");

void staticInit09131c68(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09131c68, 8, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09131c68);
}

extern CEvTime time09132324 __asm__("d_09d80372");
void staticInit09132324(int initialize, int priority) __asm__("FUN_09132320");

void staticInit09132324(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09132324, 8, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09132324);
}

extern CEvTime time09135c8c __asm__("d_09d803bc");
void staticInit09135c8c(int initialize, int priority) __asm__("FUN_09135c88");

void staticInit09135c8c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09135c8c, 4, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09135c8c);
}

extern CEvTime time09136ce0 __asm__("d_09d803c2");
void staticInit09136ce0(int initialize, int priority) __asm__("FUN_09136cdc");

void staticInit09136ce0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09136ce0, 4, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09136ce0);
}

extern CEvTime time0913deb4 __asm__("d_09d804ac");
void staticInit0913deb4(int initialize, int priority) __asm__("FUN_0913deb0");

void staticInit0913deb4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0913deb4, 4, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0913deb4);
}

extern CEvTime time0913e95c __asm__("d_09d804b2");
void staticInit0913e95c(int initialize, int priority) __asm__("FUN_0913e958");

void staticInit0913e95c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0913e95c, 4, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0913e95c);
}

extern CEvTime time09142abc __asm__("d_09d8054c");
void staticInit09142abc(int initialize, int priority) __asm__("FUN_09142ab8");

void staticInit09142abc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09142abc, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09142abc);
}

extern CEvTime time09143244 __asm__("d_09d80552");
void staticInit09143244(int initialize, int priority) __asm__("FUN_09143240");

void staticInit09143244(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09143244, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09143244);
}

extern CEvTime time09148088 __asm__("d_09d8059c");
void staticInit09148088(int initialize, int priority) __asm__("FUN_09148084");

void staticInit09148088(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09148088, 4, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09148088);
}

extern CEvTime time09149770 __asm__("d_09d805a2");
void staticInit09149770(int initialize, int priority) __asm__("FUN_0914976c");

void staticInit09149770(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09149770, 4, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09149770);
}

extern CEvTime time0914e984 __asm__("d_09d805ec");
void staticInit0914e984(int initialize, int priority) __asm__("FUN_0914e980");

void staticInit0914e984(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0914e984, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0914e984);
}

extern CEvTime time0914f9f8 __asm__("d_09d805f2");
void staticInit0914f9f8(int initialize, int priority) __asm__("FUN_0914f9f4");

void staticInit0914f9f8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0914f9f8, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0914f9f8);
}

extern CEvTime time0915254c __asm__("d_09d8063c");
void staticInit0915254c(int initialize, int priority) __asm__("FUN_09152548");

void staticInit0915254c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0915254c, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0915254c);
}

extern CEvTime time0915303c __asm__("d_09d80642");
void staticInit0915303c(int initialize, int priority) __asm__("FUN_09153038");

void staticInit0915303c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0915303c, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0915303c);
}

extern CEvTime time09157844 __asm__("d_09d8068c");
void staticInit09157844(int initialize, int priority) __asm__("FUN_09157840");

void staticInit09157844(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09157844, 4, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09157844);
}

extern CEvTime time091586a0 __asm__("d_09d80692");
void staticInit091586a0(int initialize, int priority) __asm__("FUN_0915869c");

void staticInit091586a0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091586a0, 4, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091586a0);
}

extern CEvTime time0915b184 __asm__("d_09d806dc");
void staticInit0915b184(int initialize, int priority) __asm__("FUN_0915b180");

void staticInit0915b184(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0915b184, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0915b184);
}

extern CEvTime time0915badc __asm__("d_09d806e2");
void staticInit0915badc(int initialize, int priority) __asm__("FUN_0915bad8");

void staticInit0915badc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0915badc, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0915badc);
}

extern CEvTime time0915e18c __asm__("d_09d8072c");
void staticInit0915e18c(int initialize, int priority) __asm__("FUN_0915e188");

void staticInit0915e18c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0915e18c, 2, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0915e18c);
}

extern CEvTime time0915ebfc __asm__("d_09d80732");
void staticInit0915ebfc(int initialize, int priority) __asm__("FUN_0915ebf8");

void staticInit0915ebfc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0915ebfc, 2, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0915ebfc);
}

extern CEvTime time091621b8 __asm__("d_09d8077c");
void staticInit091621b8(int initialize, int priority) __asm__("FUN_091621b4");

void staticInit091621b8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091621b8, 3, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091621b8);
}

extern CEvTime time09162a8c __asm__("d_09d80782");
void staticInit09162a8c(int initialize, int priority) __asm__("FUN_09162a88");

void staticInit09162a8c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09162a8c, 3, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09162a8c);
}

extern CEvTime time09164f38 __asm__("d_09d807cc");
void staticInit09164f38(int initialize, int priority) __asm__("FUN_09164f34");

void staticInit09164f38(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09164f38, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09164f38);
}

extern CEvTime time0916596c __asm__("d_09d807d2");
void staticInit0916596c(int initialize, int priority) __asm__("FUN_09165968");

void staticInit0916596c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0916596c, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0916596c);
}

extern CEvTime time0916a358 __asm__("d_09d8086c");
void staticInit0916a358(int initialize, int priority) __asm__("FUN_0916a354");

void staticInit0916a358(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0916a358, 5, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0916a358);
}

extern CEvTime time0916b0c4 __asm__("d_09d80872");
void staticInit0916b0c4(int initialize, int priority) __asm__("FUN_0916b0c0");

void staticInit0916b0c4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0916b0c4, 5, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0916b0c4);
}

extern CEvTime time0916eae8 __asm__("d_09d808bc");
void staticInit0916eae8(int initialize, int priority) __asm__("FUN_0916eae4");

void staticInit0916eae8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0916eae8, 5, 6);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0916eae8);
}

extern CEvTime time0916f6c4 __asm__("d_09d808c2");
void staticInit0916f6c4(int initialize, int priority) __asm__("FUN_0916f6c0");

void staticInit0916f6c4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0916f6c4, 5, 6);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0916f6c4);
}

extern CEvTime time09171f70 __asm__("d_09d8090c");
void staticInit09171f70(int initialize, int priority) __asm__("FUN_09171f6c");

void staticInit09171f70(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09171f70, 5, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09171f70);
}

extern CEvTime time0917299c __asm__("d_09d80912");
void staticInit0917299c(int initialize, int priority) __asm__("FUN_09172998");

void staticInit0917299c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0917299c, 5, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0917299c);
}

extern CEvTime time091754d0 __asm__("d_09d809ac");
void staticInit091754d0(int initialize, int priority) __asm__("FUN_091754cc");

void staticInit091754d0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091754d0, 4, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091754d0);
}

extern CEvTime time09175aa8 __asm__("d_09d809b2");
void staticInit09175aa8(int initialize, int priority) __asm__("FUN_09175aa4");

void staticInit09175aa8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09175aa8, 4, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09175aa8);
}

extern CEvTime time09177874 __asm__("d_09d809fc");
void staticInit09177874(int initialize, int priority) __asm__("FUN_09177870");

void staticInit09177874(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09177874, 4, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09177874);
}

extern CEvTime time091782d8 __asm__("d_09d80a02");
void staticInit091782d8(int initialize, int priority) __asm__("FUN_091782d4");

void staticInit091782d8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091782d8, 4, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091782d8);
}

extern CEvTime time0917b2dc __asm__("d_09d80a74");
void staticInit0917b2dc(int initialize, int priority) __asm__("FUN_0917b2d8");

void staticInit0917b2dc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0917b2dc, 9, 6);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0917b2dc);
}

extern CEvTime time0917be5c __asm__("d_09d80a7a");
void staticInit0917be5c(int initialize, int priority) __asm__("FUN_0917be58");

void staticInit0917be5c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0917be5c, 9, 6);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0917be5c);
}

extern CEvTime time0917e244 __asm__("d_09d80b14");
void staticInit0917e244(int initialize, int priority) __asm__("FUN_0917e240");

void staticInit0917e244(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0917e244, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0917e244);
}

extern CEvTime time0917ec08 __asm__("d_09d80b1a");
void staticInit0917ec08(int initialize, int priority) __asm__("FUN_0917ec04");

void staticInit0917ec08(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0917ec08, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0917ec08);
}

extern CEvTime time091853a8 __asm__("d_09d80c04");
void staticInit091853a8(int initialize, int priority) __asm__("FUN_091853a4");

void staticInit091853a8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091853a8, 4, 6);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091853a8);
}

extern CEvTime time09186778 __asm__("d_09d80c0a");
void staticInit09186778(int initialize, int priority) __asm__("FUN_09186774");

void staticInit09186778(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09186778, 4, 6);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09186778);
}

extern CEvTime time0918a09c __asm__("d_09d80ca4");
void staticInit0918a09c(int initialize, int priority) __asm__("FUN_0918a098");

void staticInit0918a09c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0918a09c, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0918a09c);
}

extern CEvTime time0918a56c __asm__("d_09d80caa");
void staticInit0918a56c(int initialize, int priority) __asm__("FUN_0918a568");

void staticInit0918a56c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0918a56c, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0918a56c);
}

extern CEvTime time0918b51c __asm__("d_09d80cf4");
void staticInit0918b51c(int initialize, int priority) __asm__("FUN_0918b518");

void staticInit0918b51c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0918b51c, 0, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0918b51c);
}

extern CEvTime time0918ba34 __asm__("d_09d80cfa");
void staticInit0918ba34(int initialize, int priority) __asm__("FUN_0918ba30");

void staticInit0918ba34(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0918ba34, 0, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0918ba34);
}

extern CEvTime time0918d59c __asm__("d_09d80d44");
void staticInit0918d59c(int initialize, int priority) __asm__("FUN_0918d598");

void staticInit0918d59c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0918d59c, 0, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0918d59c);
}

extern CEvTime time0918dc68 __asm__("d_09d80d4a");
void staticInit0918dc68(int initialize, int priority) __asm__("FUN_0918dc64");

void staticInit0918dc68(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0918dc68, 0, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0918dc68);
}

extern CEvTime time09193628 __asm__("d_09d80de4");
void staticInit09193628(int initialize, int priority) __asm__("FUN_09193624");

void staticInit09193628(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09193628, 0, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09193628);
}

extern CEvTime time09193b44 __asm__("d_09d80dea");
void staticInit09193b44(int initialize, int priority) __asm__("FUN_09193b40");

void staticInit09193b44(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09193b44, 0, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09193b44);
}

extern CEvTime time09194f70 __asm__("d_09d80e34");
void staticInit09194f70(int initialize, int priority) __asm__("FUN_09194f6c");

void staticInit09194f70(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09194f70, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09194f70);
}

extern CEvTime time09195684 __asm__("d_09d80e3a");
void staticInit09195684(int initialize, int priority) __asm__("FUN_09195680");

void staticInit09195684(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09195684, 3, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09195684);
}

extern CEvTime time0919a510 __asm__("d_09d80f4c");
void staticInit0919a510(int initialize, int priority) __asm__("FUN_0919a50c");

void staticInit0919a510(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0919a510, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0919a510);
}

extern CEvTime time0919ab58 __asm__("d_09d80f52");
void staticInit0919ab58(int initialize, int priority) __asm__("FUN_0919ab54");

void staticInit0919ab58(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0919ab58, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0919ab58);
}

extern CEvTime time0919c8f0 __asm__("d_09d80f9c");
void staticInit0919c8f0(int initialize, int priority) __asm__("FUN_0919c8ec");

void staticInit0919c8f0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0919c8f0, 10, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0919c8f0);
}

extern CEvTime time0919d19c __asm__("d_09d80fa2");
void staticInit0919d19c(int initialize, int priority) __asm__("FUN_0919d198");

void staticInit0919d19c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0919d19c, 3, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0919d19c);
}

extern CEvTime time0919d754 __asm__("d_09d80fa8");
void staticInit0919d754(int initialize, int priority) __asm__("FUN_0919d750");

void staticInit0919d754(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time0919d754, 3, 4);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time0919d754);
}

extern CEvTime time091a00cc __asm__("d_09d80ff4");
void staticInit091a00cc(int initialize, int priority) __asm__("FUN_091a00c8");

void staticInit091a00cc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091a00cc, 6, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091a00cc);
}

extern CEvTime time091a0c08 __asm__("d_09d80ffa");
void staticInit091a0c08(int initialize, int priority) __asm__("FUN_091a0c04");

void staticInit091a0c08(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091a0c08, 6, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091a0c08);
}

extern CEvTime time091a2b34 __asm__("d_09d81044");
void staticInit091a2b34(int initialize, int priority) __asm__("FUN_091a2b30");

void staticInit091a2b34(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091a2b34, 2, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091a2b34);
}

extern CEvTime time091a4d7c __asm__("d_09d8109c");
void staticInit091a4d7c(int initialize, int priority) __asm__("FUN_091a4d78");

void staticInit091a4d7c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091a4d7c, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091a4d7c);
}

extern CEvTime time091a52b0 __asm__("d_09d810a2");
void staticInit091a52b0(int initialize, int priority) __asm__("FUN_091a52ac");

void staticInit091a52b0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091a52b0, 2, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091a52b0);
}

extern CEvTime time091a7ffc __asm__("d_09d810ec");
void staticInit091a7ffc(int initialize, int priority) __asm__("FUN_091a7ff8");

void staticInit091a7ffc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091a7ffc, 4, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091a7ffc);
}

extern CEvTime time091a8c08 __asm__("d_09d810f2");
void staticInit091a8c08(int initialize, int priority) __asm__("FUN_091a8c04");

void staticInit091a8c08(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091a8c08, 4, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091a8c08);
}

extern CEvTime time091acd64 __asm__("d_09d8113c");
void staticInit091acd64(int initialize, int priority) __asm__("FUN_091acd60");

void staticInit091acd64(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091acd64, 8, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091acd64);
}

extern CEvTime time091ae468 __asm__("d_09d81142");
void staticInit091ae468(int initialize, int priority) __asm__("FUN_091ae464");

void staticInit091ae468(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091ae468, 8, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091ae468);
}

extern CEvTime time091b0168 __asm__("d_09d8118c");
void staticInit091b0168(int initialize, int priority) __asm__("FUN_091b0164");

void staticInit091b0168(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091b0168, 6, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091b0168);
}

extern CEvTime time091b07b8 __asm__("d_09d81192");
void staticInit091b07b8(int initialize, int priority) __asm__("FUN_091b07b4");

void staticInit091b07b8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091b07b8, 6, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091b07b8);
}

extern CEvTime time091b506c __asm__("d_09d811e2");
void staticInit091b506c(int initialize, int priority) __asm__("FUN_091b5068");

void staticInit091b506c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091b506c, 10, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091b506c);
}

extern CEvTime time091b5ae0 __asm__("d_09d811e8");
void staticInit091b5ae0(int initialize, int priority) __asm__("FUN_091b5adc");

void staticInit091b5ae0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091b5ae0, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091b5ae0);
}

extern CEvTime time091b5fa4 __asm__("d_09d811ee");
void staticInit091b5fa4(int initialize, int priority) __asm__("FUN_091b5fa0");

void staticInit091b5fa4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091b5fa4, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091b5fa4);
}

extern CEvTime time091b8c8c __asm__("d_09d81288");
void staticInit091b8c8c(int initialize, int priority) __asm__("FUN_091b8c88");

void staticInit091b8c8c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091b8c8c, 2, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091b8c8c);
}

extern CEvTime time091b93d0 __asm__("d_09d8128e");
void staticInit091b93d0(int initialize, int priority) __asm__("FUN_091b93cc");

void staticInit091b93d0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091b93d0, 2, 3);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091b93d0);
}

extern CEvTime time091bd264 __asm__("d_09d81328");
void staticInit091bd264(int initialize, int priority) __asm__("FUN_091bd260");

void staticInit091bd264(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091bd264, 4, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091bd264);
}

extern CEvTime time091c0e34 __asm__("d_09d81380");
void staticInit091c0e34(int initialize, int priority) __asm__("FUN_091c0e30");

void staticInit091c0e34(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091c0e34, 5, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091c0e34);
}

extern CEvTime time091c1bf8 __asm__("d_09d81386");
void staticInit091c1bf8(int initialize, int priority) __asm__("FUN_091c1bf4");

void staticInit091c1bf8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091c1bf8, 5, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091c1bf8);
}

extern CEvTime time091c46c0 __asm__("d_09d813d0");
void staticInit091c46c0(int initialize, int priority) __asm__("FUN_091c46bc");

void staticInit091c46c0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091c46c0, 5, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091c46c0);
}

extern CEvTime time091c5168 __asm__("d_09d813d6");
void staticInit091c5168(int initialize, int priority) __asm__("FUN_091c5164");

void staticInit091c5168(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091c5168, 5, 0);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091c5168);
}

extern CEvTime time091c675c __asm__("d_09d81420");
void staticInit091c675c(int initialize, int priority) __asm__("FUN_091c6758");

void staticInit091c675c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091c675c, 5, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091c675c);
}

extern CEvTime time091c6d4c __asm__("d_09d81426");
void staticInit091c6d4c(int initialize, int priority) __asm__("FUN_091c6d48");

void staticInit091c6d4c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091c6d4c, 5, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091c6d4c);
}

extern CEvTime time091cb538 __asm__("d_09d81510");
void staticInit091cb538(int initialize, int priority) __asm__("FUN_091cb534");

void staticInit091cb538(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091cb538, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091cb538);
}

extern CEvTime time091cbb7c __asm__("d_09d81516");
void staticInit091cbb7c(int initialize, int priority) __asm__("FUN_091cbb78");

void staticInit091cbb7c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091cbb7c, 0, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091cbb7c);
}

extern CEvTime time091cd52c __asm__("d_09d81560");
void staticInit091cd52c(int initialize, int priority) __asm__("FUN_091cd528");

void staticInit091cd52c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091cd52c, 2, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091cd52c);
}

extern CEvTime time091cdc58 __asm__("d_09d81566");
void staticInit091cdc58(int initialize, int priority) __asm__("FUN_091cdc54");

void staticInit091cdc58(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time091cdc58, 2, 1);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time091cdc58);
}

extern CEvTime time09218210 __asm__("d_09d834a4");
void staticInit09218210(int initialize, int priority) __asm__("FUN_0921820c");

void staticInit09218210(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evTimeInit(&time09218210, 3, 2);
    g = priority == k && initialize == 0;
    if (int c = g)
        evTimeFini(&time09218210);
}

