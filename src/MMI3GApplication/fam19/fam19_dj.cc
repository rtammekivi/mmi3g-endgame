/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int f0820815c(void *a, int (*fn)(void *, int)) __asm__("FUN_0820815c");
int f0820815c(void *a, int (*fn)(void *, int))
{
    if (!fn)
        return 0;
    return fn(a, 3) == 0;
}

int f0820817a(void *a, int (*fn)(void *, int)) __asm__("FUN_0820817a");
int f0820817a(void *a, int (*fn)(void *, int))
{
    if (!fn)
        return 0;
    return fn(a, 32) == 0;
}

int f0821e220(void *a, int (*fn)(void *, int)) __asm__("FUN_0821e220");
int f0821e220(void *a, int (*fn)(void *, int))
{
    if (!fn)
        return 0;
    return fn(a, 32) == 0;
}

int f08f09440(void *a, int (*fn)(void *, int)) __asm__("FUN_08f09440");
int f08f09440(void *a, int (*fn)(void *, int))
{
    if (!fn)
        return 0;
    return fn(a, 1) == 0;
}

int f08f0945e(void *a, int (*fn)(void *, int)) __asm__("FUN_08f0945e");
int f08f0945e(void *a, int (*fn)(void *, int))
{
    if (!fn)
        return 0;
    return fn(a, 4) == 0;
}
