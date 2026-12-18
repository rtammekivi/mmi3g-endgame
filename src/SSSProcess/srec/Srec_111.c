/* asmtree-cflags: -gcc=3.4 -O0 -nopad */
struct o4_l { char p[4]; int f; };
struct o12_l { char p[12]; int f; };

int Srec_111(int v0) __asm__("FUN_080c0ef4");

int Srec_111(int v0)
{
    int v4;
    v4 = (v0 + 20);
    return ((struct o4_l *)v4)->f;
}

int Srec_112(int v0) __asm__("FUN_080c0f16");

int Srec_112(int v0)
{
    return ((struct o12_l *)v0)->f;
}
