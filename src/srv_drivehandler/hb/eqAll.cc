/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms:  */



int eq0806ca34(const char *a, const char *b) __asm__("FUN_0806ca34");

int eq0806ca34(const char *a, const char *b)
{
    if (a == b)
        return 1;
    int r = *(const int *)(a + 0) == *(const int *)(b + 0);
    if (r)
        r = *(const int *)(a + 4) == *(const int *)(b + 4);
    return r;
}
