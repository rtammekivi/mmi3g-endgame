/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
extern char G09210c3c_099e2630[] __asm__("d_099e2630");
extern char G09210c3c_09a6ba18[] __asm__("d_09a6ba18");
void V09210c3c_08098884(int) __asm__("FUN_08098884");
void V09210c3c_0809b69c(int, int, int) __asm__("FUN_0809b69c");
void V09210c3c_0809ca50(int, int, int) __asm__("FUN_0809ca50");
void V09210c3c_0809e120(int, int) __asm__("FUN_0809e120");
void V09210c3c_0809e178(int, int) __asm__("FUN_0809e178");
void F09210c3c(int a) __asm__("FUN_09210c3c");
void F09210c3c(int a)
{
    V09210c3c_08098884(a);
    *(int *)(a + 0) = (int)G09210c3c_099e2630;
    V09210c3c_0809ca50((332 + a), 0, (int)G09210c3c_09a6ba18);
    V09210c3c_0809ca50((356 + a), 0, (int)G09210c3c_09a6ba18);
    V09210c3c_0809ca50((380 + a), 0, (int)G09210c3c_09a6ba18);
    *(int *)(a + 4) = 1;
    *(int *)((188 + a) + 4) = 1;
    *(int *)(a + 8) = 0;
    *(int *)((188 + a) + 12) = 1;
    *(int *)(a + 12) = 1;
    *(short *)(a + 16) = 3327;
    *(int *)((188 + a) + 8) = 0;
    *(int *)((188 + a) + 16) = 0;
    *(int *)(a + 20) = 36866;
    V09210c3c_0809e120((140 + a), 3);
    V09210c3c_0809e178((140 + a), (332 + a));
    V09210c3c_0809e178((140 + a), (356 + a));
    V09210c3c_0809e178((140 + a), (380 + a));
    V09210c3c_0809e120((272 + a), 0);
    V09210c3c_0809e120((252 + a), 0);
    V09210c3c_0809e120((232 + a), 1);
    V09210c3c_0809b69c((180 + a), 3, 0);
}

