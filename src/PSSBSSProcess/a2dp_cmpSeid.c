/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int a2dp_cmpSeid(const char *a, const char *b) __asm__("FUN_081d9348");

int a2dp_cmpSeid(const char *a, const char *b)
{
    if (*a != *b)
        return 1;
    return 0;
}
