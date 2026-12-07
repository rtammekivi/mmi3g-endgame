/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct P2i { int a, b; };
void f084384ec(P2i *d, const P2i *s) __asm__("FUN_084384ec");
int f0843d3a0(char *self) __asm__("FUN_0843d3a0");
int f0843d9c0(char *self) __asm__("FUN_0843d9c0");
unsigned short f0843d9de(char *self) __asm__("FUN_0843d9de");
int f084334cc(int a, int b) __asm__("FUN_084334cc");

void f084384ec(P2i *d, const P2i *s)
{
    d->a = s->a;
    d->b = s->b;
}

int f0843d3a0(char *self)
{
    return *(int *)(self + 44) != 0;
}

int f0843d9c0(char *self)
{
    return *(short *)(*(char **)(self + 24) + 6) != 0x7fff;
}

unsigned short f0843d9de(char *self)
{
    return *(unsigned short *)(*(char **)(self + 24) + 66);
}

int f084334cc(int a, int b)
{
    int s = a + b;
    if (s > 127)
        return 127;
    if (s < -128)
        return -128;
    return (signed char)s;
}
