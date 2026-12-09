extern int hgTrigReduce(int x) __asm__("FUN_000429ec");
extern int hgSinCore(int x) __asm__("FUN_000427d0");
extern int hgCosCore(int x) __asm__("FUN_000428d4");
extern int hgTrigFinish(int x) __asm__("FUN_00042a8c");

int hgSin(int x)
{
    if ((unsigned)(x & 0x7fffffff) > 0x3a000000)
        return hgTrigFinish(hgSinCore(hgTrigReduce(x)));
    return x;
}

int hgCos(int x)
{
    return hgTrigFinish(hgCosCore(hgTrigReduce(x)));
}
