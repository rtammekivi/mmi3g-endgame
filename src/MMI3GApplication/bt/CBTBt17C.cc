/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

typedef void (*VFn2)(int, int);

extern "C" {
void F8f7baec(int *) __asm__("FUN_08f7baec");
void F8f7bb00(int *, int) __asm__("FUN_08f7bb00");
void F8f7bb16(int *) __asm__("FUN_08f7bb16");
int F849f15c(int, int, int, int, int, int) __asm__("FUN_0849f15c");
int F849f04c(int, int, int, int, int, int) __asm__("FUN_0849f04c");
int F849ef90(int, int, int) __asm__("FUN_0849ef90");
}

void FUN_0849e4ec(int a, int b, int c, int d) __asm__("FUN_0849e4ec");
void FUN_0849e4ec(int a, int b, int c, int d)
{
    int L[2];
    F8f7baec(L);
    L[0] = 1;
    L[1] = 2;
    (*(VFn2 *)(*(char **)(a + 20) + 16))(a + 20, (int)L);
    F849f15c(a + 0x8c, a + 0x128, b, c, d, 0);
    F8f7bb16(L);
}

void FUN_0849e5f4(int a, int b, int c, int d) __asm__("FUN_0849e5f4");
void FUN_0849e5f4(int a, int b, int c, int d)
{
    int L[2];
    F8f7baec(L);
    L[0] = 2;
    L[1] = 2;
    (*(VFn2 *)(*(char **)(a + 20) + 16))(a + 20, (int)L);
    F849f04c(a + 0x8c, a + 0x128, b, c, d, 0);
    F8f7bb16(L);
}

void FUN_0849e6fc(int a) __asm__("FUN_0849e6fc");
void FUN_0849e6fc(int a)
{
    int L[2];
    int cb = a + 20;
    F8f7bb00(L, cb + 108);
    L[1] = 4;
    (*(VFn2 *)(*(char **)(a + 20) + 16))(cb, (int)L);
    F849ef90(a + 0x8c, a + 0x128, 0);
    F8f7bb16(L);
}
