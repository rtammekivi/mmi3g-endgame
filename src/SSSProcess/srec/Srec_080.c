/* asmtree-cflags: -gcc=3.4 -O0 -nopad */
struct o248_l { char p[248]; int f; };
struct o40_l { char p[40]; int f; };
int FUN_08104184();
struct o12_l { char p[12]; int f; };

void Srec_080(int v0, int v4) __asm__("FUN_080bf4ac");

void Srec_080(int v0, int v4)
{
    FUN_08104184(((struct o40_l *)((struct o248_l *)v0)->f)->f, v4);
}

int Srec_081(int v0) __asm__("FUN_080bf4e0");

int Srec_081(int v0)
{
    return ((struct o12_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f;
}
