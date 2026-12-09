extern int fn_30dc0(void *a, void *b, char *c, int d) __asm__("FUN_00030dc0");

int call_30dc0(void *a, void *b, char *c, int d, int e)
{
    return fn_30dc0(a, b, c + d * 8, e);
}
