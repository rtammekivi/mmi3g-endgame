/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern "C" {
void N0848e474(int, int) __asm__("FUN_0848e474");

void FUN_0848e530(int a, const int *v)
{
    int s = a + 64;
    if (*(int *)(s + 56) == 2 && *(int *)(s + 48) == *v)
        return;
    *(int *)(s + 48) = *v;
    N0848e474(a, 0xc0000001);
}

void FUN_0848e568(int a, const int *v)
{
    int s = a + 64;
    if (*(int *)(s + 52) == 2 && *(int *)(s + 44) == *v)
        return;
    *(int *)(s + 44) = *v;
    N0848e474(a, 0xc0000000);
}
}
