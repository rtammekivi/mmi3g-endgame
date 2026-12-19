/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
void *findItem(void *a) __asm__("FUN_09244a18");
int itemValue(void *p) __asm__("FUN_09243044");
int f09243188(void *a) __asm__("FUN_09243188");
int f09243188(void *a)
{
    int r = 0;
    void *p = findItem(a);
    if (p)
        r = itemValue(p);
    return r;
}
