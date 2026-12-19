int f(int v) __asm__("FUN_085ccd60");
int f(int v)
{
    int r;
    switch (v) {
    case 0: r = 0; break;
    case 1: r = 1; break;
    case 2: r = 2; break;
    default: r = -1; break;
    }
    return r;
}
int g(int v) __asm__("FUN_085ccd8e");
int g(int v)
{
    int r;
    switch (v) {
    case 0: r = 0; break;
    case 1: r = 1; break;
    case 2: r = 2; break;
    default: r = -1; break;
    }
    return r;
}
/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
