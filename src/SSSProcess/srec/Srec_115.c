/* asmtree-cflags: -gcc=3.4 -O0 -nopad */
struct o1164_l { char p[1164]; int f; };
struct o1176_l { char p[1176]; int f; };
struct o624_l { char p[624]; int f; };

void Srec_115(int v0, int v4) __asm__("FUN_080c10bc");

void Srec_115(int v0, int v4)
{
    ((struct o1164_l *)v0)->f = v4;
}

void Srec_116(int v0, int v4) __asm__("FUN_080c10e0");

void Srec_116(int v0, int v4)
{
    ((struct o1176_l *)v0)->f = v4;
}

void Srec_117(int v0, int v4) __asm__("FUN_080c1104");

void Srec_117(int v0, int v4)
{
    ((struct o624_l *)v0)->f = v4;
}

int Srec_118(int v0) __asm__("FUN_080c1128");

int Srec_118(int v0)
{
    return ((struct o624_l *)v0)->f;
}
